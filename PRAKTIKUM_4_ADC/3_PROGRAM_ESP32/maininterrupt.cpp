#include <Arduino.h>

#define PIN_POT 34
#define PIN_LDR 35
#define VREF 3.3
#define ADC_MAX 4095.0

hw_timer_t *adcTimer = NULL;
volatile uint16_t rawPot = 0;
volatile uint16_t rawLdr = 0;
volatile bool dataReady = false;

void IRAM_ATTR onTimerInterrupt() {
    rawPot = analogRead(PIN_POT);
    rawLdr = analogRead(PIN_LDR);
    dataReady = true;
}

void setup() {
    Serial.begin(115200);
    analogReadResolution(12);

    adcTimer = timerBegin(0, 80, true);
    timerAttachInterrupt(adcTimer, &onTimerInterrupt, true);
    timerAlarmWrite(adcTimer, 100000, true);
    timerAlarmEnable(adcTimer);
}

void loop() {
    if (dataReady) {
        noInterrupts();
        dataReady = false;
        uint16_t valPot = rawPot;
        uint16_t valLdr = rawLdr;
        interrupts();

        float voltPot = (valPot / ADC_MAX) * VREF;
        float voltLdr = (valLdr / ADC_MAX) * VREF;

        Serial.printf("VOLT:%.2f,%.2f\n", voltPot, voltLdr);
    }
}