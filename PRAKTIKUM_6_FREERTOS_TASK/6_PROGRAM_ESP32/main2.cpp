#include <Arduino.h>
#include "DHT.h"

#define LED_PIN 2
#define DHT_PIN 4
#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);

// Variabel memori bersama (Shared Resource)
volatile float currentTemperature = 0.0;

void vTask_Sensor(void *pvParameters) {
    dht.begin();
    for (;;) {
        float temp = dht.readTemperature();
        
        if (!isnan(temp)) {
            currentTemperature = temp; // Memperbarui variabel global
            Serial.printf("[Task_Sensor] Suhu tercatat: %.1f °C\n", currentTemperature);
        }
        
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void vTask_SmartBlink(void *pvParameters) {
    pinMode(LED_PIN, OUTPUT);
    for (;;) {
        digitalWrite(LED_PIN, !digitalRead(LED_PIN));
        
        // Mengevaluasi nilai suhu untuk menentukan interval delay
        uint32_t delayTime;
        if (currentTemperature > 42.0) {
            delayTime = 100;  // Blinking sangat cepat (Bahaya/Kritis)
        } else {
            delayTime = 1000; // Blinking normal (Aman)
        }
        
        vTaskDelay(pdMS_TO_TICKS(delayTime));
    }
}

void setup() {
    Serial.begin(115200);
    delay(1000);

    xTaskCreatePinnedToCore(vTask_Sensor,     "Task_Sensor",     2048, NULL, 2, NULL, 1);
    xTaskCreatePinnedToCore(vTask_SmartBlink, "Task_SmartBlink", 1024, NULL, 1, NULL, 1);
}

void loop() {
    vTaskDelete(NULL);
}