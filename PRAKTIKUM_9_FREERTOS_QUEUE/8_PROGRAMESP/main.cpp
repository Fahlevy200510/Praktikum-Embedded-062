#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define PIN_PB  33
#define PIN_LED 2
#define PIN_DHT 4
#define DHT_TYPE DHT22

DHT dht(PIN_DHT, DHT_TYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Definisi struktur paket data sensor untuk digabungkan dalam satu antrean
typedef struct {
    float temperature;
    float humidity;
} SensorData;

// Deklarasi memori antrean (Queue) global
QueueHandle_t Queue_State;
QueueHandle_t Queue_DHT;

void vTask_Button(void *pvParameters) {
    pinMode(PIN_PB, INPUT_PULLUP);
    bool isPaused = false;
    bool lastButtonState = HIGH;

    for (;;) {
        bool currentButtonState = digitalRead(PIN_PB);
        
        // Deteksi penekanan tombol dengan logika sinyal jatuh (Falling Edge)
        if (lastButtonState == HIGH && currentButtonState == LOW) {
            vTaskDelay(pdMS_TO_TICKS(50)); // Mekanisme anti-getar (Debounce) perangkat lunak
            if (digitalRead(PIN_PB) == LOW) {
                isPaused = !isPaused; // Membalikkan logika status
                
                // Mendorong paket status baru masuk ke dalam jalur antrean
                xQueueSend(Queue_State, &isPaused, portMAX_DELAY);
            }
        }
        lastButtonState = currentButtonState;
        vTaskDelay(pdMS_TO_TICKS(10)); // Mencegah CPU monopoli
    }
}

void vTask_DHT(void *pvParameters) {
    dht.begin();
    SensorData dataToSend;

    for (;;) {
        dataToSend.temperature = dht.readTemperature();
        dataToSend.humidity = dht.readHumidity();

        // Validasi data silikon sebelum dimasukkan ke memori antrean
        if (!isnan(dataToSend.temperature) && !isnan(dataToSend.humidity)) {
            // Mendorong struktur paket data lengkap masuk ke dalam jalur antrean
            xQueueSend(Queue_DHT, &dataToSend, portMAX_DELAY);
        }
        
        // Sensor DHT22 mewajibkan interval jeda pembacaan perangkat keras 2 detik
        vTaskDelay(pdMS_TO_TICKS(2000)); 
    }
}

void vTask_Display(void *pvParameters) {
    pinMode(PIN_LED, OUTPUT);
    digitalWrite(PIN_LED, LOW);
    
    lcd.init();
    lcd.backlight();
    lcd.print("Sistem Memulai");

    bool systemPaused = false;
    SensorData receivedData;

    for (;;) {
        // 1. Eksekusi Antrean Status Tombol (Waktu tunggu 0 ms / Non-Blocking)
        bool newState;
        if (xQueueReceive(Queue_State, &newState, 0) == pdPASS) {
            systemPaused = newState;
            digitalWrite(PIN_LED, systemPaused ? HIGH : LOW);
            
            if (systemPaused) {
                lcd.clear();
                lcd.setCursor(0, 0);
                lcd.print("Sistem Berhenti");
                lcd.setCursor(0, 1);
                lcd.print("LED ON-DHT PAUSE");
            } else {
                lcd.clear();
                lcd.setCursor(0, 0);
                lcd.print("Sistem Lanjut");
            }
        }

        // 2. Eksekusi Antrean Data Sensor (Waktu tunggu maksimal 100 ms)
        if (xQueueReceive(Queue_DHT, &receivedData, pdMS_TO_TICKS(100)) == pdPASS) {
            // Evaluasi logika: Hanya cetak data ke LCD jika status sistem aktif
            if (!systemPaused) {
                lcd.clear();
                lcd.setCursor(0, 0);
                lcd.printf("Suhu: %.1f C", receivedData.temperature);
                lcd.setCursor(0, 1);
                lcd.printf("Lembab: %.1f %%", receivedData.humidity);
            }
        }
    }
}

void setup() {
    Serial.begin(115200);

    // Alokasi memori RAM fisik untuk arsitektur Queue
    Queue_State = xQueueCreate(5, sizeof(bool));
    Queue_DHT = xQueueCreate(5, sizeof(SensorData));

    // Verifikasi keberhasilan pembuatan memori sebelum sistem penjadwalan berjalan
    if (Queue_State != NULL && Queue_DHT != NULL) {
        xTaskCreatePinnedToCore(vTask_Button,  "Task_Button",  2048, NULL, 2, NULL, 1);
        xTaskCreatePinnedToCore(vTask_DHT,     "Task_DHT",     2048, NULL, 1, NULL, 1);
        xTaskCreatePinnedToCore(vTask_Display, "Task_Display", 2048, NULL, 3, NULL, 1); // Prioritas tertinggi
    } else {
        Serial.println("Gagal mengalokasikan memori Queue RTOS!");
    }
}

void loop() {
    vTaskDelete(NULL);
}