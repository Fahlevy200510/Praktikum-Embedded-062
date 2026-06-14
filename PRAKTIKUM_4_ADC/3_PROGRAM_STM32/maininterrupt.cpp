#include <Arduino.h>

#define PIN_POT PA0
#define PIN_LDR PA1
#define VREF 3.3
#define ADC_MAX 4095.0

HardwareTimer *adcTimer;
volatile uint16_t rawPot = 0;
volatile uint16_t rawLdr = 0;
volatile bool dataReady = false;

void onTimerInterrupt() {
    rawPot = analogRead(PIN_POT);
    rawLdr = analogRead(PIN_LDR);
    dataReady = true;
}

void setup() {
    Serial1.begin(115200);
    analogReadResolution(12);

    adcTimer = new HardwareTimer(TIM2);
    adcTimer->setOverflow(10, HERTZ_FORMAT); // Picu 10 kali per detik
    adcTimer->attachInterrupt(onTimerInterrupt);
    adcTimer->resume();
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

        Serial1.printf("VOLT:%.2f,%.2f\n", voltPot, voltLdr);
    }
}