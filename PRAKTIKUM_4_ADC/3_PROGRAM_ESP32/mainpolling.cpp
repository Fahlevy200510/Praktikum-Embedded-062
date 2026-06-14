#include <Arduino.h>

#define PIN_POT 34
#define PIN_LDR 35
#define VREF 3.3
#define ADC_MAX 4095.0

void setup() {
    Serial.begin(115200);
    analogReadResolution(12);
}

void loop() {
    uint16_t adcPot = analogRead(PIN_POT);
    uint16_t adcLdr = analogRead(PIN_LDR);

    float voltPot = (adcPot / ADC_MAX) * VREF;
    float voltLdr = (adcLdr / ADC_MAX) * VREF;

    Serial.printf("VOLT:%.2f,%.2f\n", voltPot, voltLdr);
    delay(100);
}