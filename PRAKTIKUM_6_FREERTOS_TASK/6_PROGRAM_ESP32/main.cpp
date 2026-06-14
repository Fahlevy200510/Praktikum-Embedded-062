#include <Arduino.h>
#include "DHT.h"

#define LED_PIN 2
#define DHT_PIN 4
#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);

void vTask_Blink(void *pvParameters) {
    pinMode(LED_PIN, OUTPUT);
    for (;;) {
        digitalWrite(LED_PIN, !digitalRead(LED_PIN));
        vTaskDelay(pdMS_TO_TICKS(500)); // Toggle setiap 500ms
    }
}

void vTask_DHT(void *pvParameters) {
    dht.begin();
    for (;;) {
        float temp = dht.readTemperature();
        float hum = dht.readHumidity();

        if (isnan(temp) || isnan(hum)) {
            Serial.println("[Task_DHT] Gagal membaca sensor DHT22!");
        } else {
            Serial.printf("[Task_DHT] Suhu: %.1f °C | Kelembaban: %.1f %%\n", temp, hum);
        }
        
        // Sensor DHT22 mewajibkan interval pembacaan minimal 2000ms
        vTaskDelay(pdMS_TO_TICKS(2000)); 
    }
}

void setup() {
    Serial.begin(115200);
    delay(1000);

    // Pada arsitektur ESP32, FreeRTOS sudah berjalan di latar belakang secara default
    // Menggunakan xTaskCreatePinnedToCore untuk menugaskan Task ke inti prosesor spesifik
    xTaskCreatePinnedToCore(vTask_Blink, "Task_Blink", 1024, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(vTask_DHT,   "Task_DHT",   2048, NULL, 1, NULL, 1);
}

void loop() {
    vTaskDelete(NULL); // Menghapus Task default Arduino agar memori lebih lega
}