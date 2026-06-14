#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "MPU9250.h" // Menggunakan Library MPU9250 yang baru
#include <max6675.h>

// ===================================================================
// KONFIGURASI PIN & SENSOR
// ===================================================================
int thermoCLK = 18;
int thermoSO = 19;
int thermoCS = 5;
MAX6675 thermocouple(thermoCLK, thermoCS, thermoSO);

#define POT_ADC_PIN 34 
#define LM35_ADC_PIN 35 
#define LED_DAC_PIN 25  

LiquidCrystal_I2C lcd(0x27, 16, 2); 
Adafruit_SSD1306 display(128, 64, &Wire, -1);
MPU9250 mpu; // Objek MPU9250

// ===================================================================
// RTOS MUTEX & VARIABEL GLOBAL
// ===================================================================
SemaphoreHandle_t i2c_mutex; 

float global_tempLM35 = 0.0; 
float global_tempMAX = 0.0;
float global_accX = 0.0, global_accY = 0.0;
int global_adcValue = 0; 

bool oled_ok = false;
bool mpu_ok = false;

// ===================================================================
// TASK 1: MPU9250 & OLED (Update Cepat 100ms)
// ===================================================================
void Task_MPU_OLED(void *pvParameters) {
  for (;;) {
    if (xSemaphoreTake(i2c_mutex, pdMS_TO_TICKS(200)) == pdTRUE) {
      
      // Cara membaca MPU9250 sedikit berbeda dari MPU6050
      if (mpu_ok) {
        if (mpu.update()) { // Update data dari sensor
          global_accX = mpu.getAccX();
          global_accY = mpu.getAccY();
        }
      }

      if (oled_ok) {
        display.clearDisplay();
        display.setTextSize(1);
        display.setTextColor(WHITE);
        display.setCursor(0, 0);
        display.print("RTOS: LM35 + MPU9250");
        
        display.setCursor(0, 15);
        display.printf("AccX: %.2f", global_accX);
        display.setCursor(0, 25);
        display.printf("AccY: %.2f", global_accY);
        
        display.setCursor(0, 42);
        display.printf("LM35: %.1f C", global_tempLM35);
        
        display.setCursor(0, 52);
        display.printf("MAX : %.1f C", global_tempMAX);
        
        display.setCursor(80, 42);
        display.printf("POT:%d", global_adcValue);
        display.display();
      }
      xSemaphoreGive(i2c_mutex); 
    }
    vTaskDelay(pdMS_TO_TICKS(100)); 
  }
}

// ===================================================================
// TASK 2: SENSOR SUHU ANALOG & SPI (Update Lambat 1 Detik)
// ===================================================================
void Task_Sensor_Suhu(void *pvParameters) {
  for (;;) {
    uint32_t milliVolts = analogReadMilliVolts(LM35_ADC_PIN);
    global_tempLM35 = milliVolts / 10.0;
    global_tempMAX = thermocouple.readCelsius();
    
    vTaskDelay(pdMS_TO_TICKS(1000)); 
  }
}

// ===================================================================
// TASK 3: LCD 16x2 (Update Medium 1000ms)
// ===================================================================
void Task_LCD(void *pvParameters) {
  for (;;) {
    if (xSemaphoreTake(i2c_mutex, pdMS_TO_TICKS(200)) == pdTRUE) {
      lcd.setCursor(0, 0);
      lcd.printf("LM35 T: %.1fC   ", global_tempLM35);
      
      lcd.setCursor(0, 1);
      lcd.printf("MAX  T: %.1fC   ", global_tempMAX);
      
      xSemaphoreGive(i2c_mutex); 
    }
    vTaskDelay(pdMS_TO_TICKS(1000)); 
  }
}

// ===================================================================
// TASK 4: ADC POTENSIOMETER & DAC LED (Update Sangat Cepat 50ms)
// ===================================================================
void Task_Analog(void *pvParameters) {
  for (;;) {
    global_adcValue = analogRead(POT_ADC_PIN);
    int dacValue = map(global_adcValue, 0, 4095, 0, 255);
    dacWrite(LED_DAC_PIN, dacValue);
    vTaskDelay(pdMS_TO_TICKS(50)); 
  }
}

// ===================================================================
// SETUP
// ===================================================================
void setup() {
  Serial.begin(115200);
  delay(1000); 

  Serial.println("\n=================================");
  Serial.println("SISTEM RTOS ESP32 STARTED...");
  Serial.println("=================================\n");
  
  Wire.begin(21, 22); 
  Wire.setClock(100000); 
  
  i2c_mutex = xSemaphoreCreateMutex();
  
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Init MPU9250...");

  if (display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    oled_ok = true;
  }
  
  // Inisialisasi MPU9250 menggunakan alamat default 0x68
  if (mpu.setup(0x68)) {
    mpu_ok = true;
    Serial.println("MPU9250 Berhasil Terhubung!");
  } else {
    Serial.println("MPU9250 Gagal Terhubung! Cek Kabel AD0 ke GND");
  }
  
  delay(1000);
  lcd.clear();

  xTaskCreatePinnedToCore(Task_MPU_OLED, "TaskMPU", 8192, NULL, 2, NULL, 1);
  xTaskCreatePinnedToCore(Task_Sensor_Suhu, "TaskSuhu", 4096, NULL, 1, NULL, 1);
  xTaskCreatePinnedToCore(Task_LCD, "TaskLCD", 4096, NULL, 1, NULL, 1);
  xTaskCreatePinnedToCore(Task_Analog, "TaskADC_DAC", 2048, NULL, 3, NULL, 1);
}

void loop() {
  vTaskDelay(portMAX_DELAY); 
}