#include <Arduino.h>

#define PIN_POT 34
#define PIN_LED 27

// Menggunakan resolusi tinggi penuh (12-bit) agar pergerakan redup-terang lebih halus
const int pwmChannel = 1;
const int pwmFreq = 1000;     // Frekuensi 1 kHz
const int pwmResolution = 12; // Resolusi 12-bit (0-4095)

const float VREF = 3.3;
const float ADC_MAX = 4095.0;

int lastPwmValue = -1;
String fasa = "Tetap";

void setup() {
    Serial.begin(115200);
    analogReadResolution(12);

    ledcSetup(pwmChannel, pwmFreq, pwmResolution);
    ledcAttachPin(PIN_LED, pwmChannel);
}

void loop() {
    uint16_t adcValue = analogRead(PIN_POT);
    
    // Nilai ADC (0-4095) langsung diumpankan ke register PWM (0-4095)
    int pwmValue = adcValue;
    
    ledcWrite(pwmChannel, pwmValue);

    float voltage = (adcValue / ADC_MAX) * VREF;
    
    if (pwmValue > lastPwmValue) {
        fasa = "Naik";
    } else if (pwmValue < lastPwmValue) {
        fasa = "Turun";
    } else {
        fasa = "Tetap";
    }
    lastPwmValue = pwmValue;

    Serial.printf("Intensitas (PWM): %d | Tegangan: %.2f V | Fasa: %s\n", pwmValue, voltage, fasa.c_str());
    delay(50);
}