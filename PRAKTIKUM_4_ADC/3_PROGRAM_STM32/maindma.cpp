#include <Arduino.h>

#define VREF 3.3
#define ADC_MAX 4095.0

// Array memori untuk menampung hasil pemindahan DMA
volatile uint16_t adcBuffer[2];
volatile bool dmaComplete = false;

extern ADC_HandleTypeDef hadc1; // Mengambil objek silikon bawaan

// Callback otomatis saat mesin DMA selesai memindahkan blok data
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc) {
    dmaComplete = true;
}

void setup() {
    Serial1.begin(115200);
    analogReadResolution(12);

    // Instruksi DMA untuk membaca 2 pin secara terus-menerus
    HAL_ADC_Start_DMA(&hadc1, (uint32_t*)adcBuffer, 2);
}

void loop() {
    if (dmaComplete) {
        dmaComplete = false;
        
        // Membaca data yang disalin DMA tanpa prosesor melakukan intervensi
        uint16_t valPot = adcBuffer[0];
        uint16_t valLdr = adcBuffer[1];

        float voltPot = (valPot / ADC_MAX) * VREF;
        float voltLdr = (valLdr / ADC_MAX) * VREF;

        Serial1.printf("VOLT:%.2f,%.2f\n", voltPot, voltLdr);
        delay(100); 
    }
}