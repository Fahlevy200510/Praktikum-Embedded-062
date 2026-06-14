#include <Arduino.h>

#define PIN_POT 34
#define PIN_LDR 35
#define VREF 3.3
#define ADC_MAX 4095.0

const int NUM_PINS = 2;
uint8_t pins[NUM_PINS] = {PIN_POT, PIN_LDR};

uint16_t adcBuffer[NUM_PINS]; 

void setup() {
    Serial.begin(115200);
    
    analogContinuousSetWidth(12);
    analogContinuousSetup(pins, NUM_PINS, 10);
    analogContinuousStart();
}

void loop() {
    if (analogContinuousRead(&adcBuffer, 0)) {
        
        uint16_t valPot = adcBuffer[0];
        uint16_t valLdr = adcBuffer[1];

        float voltPot = (valPot / ADC_MAX) * VREF;
        float voltLdr = (valLdr / ADC_MAX) * VREF;

        Serial.printf("VOLT:%.2f,%.2f\n", voltPot, voltLdr);
        delay(100);
    }
}