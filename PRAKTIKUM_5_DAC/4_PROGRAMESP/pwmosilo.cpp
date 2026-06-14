#include <Arduino.h>

#define PIN_POT 34
#define PIN_PWM 25

// Konfigurasi Perangkat Keras PWM (LEDC)
const int pwmChannel = 0;
const int pwmFreq = 5000;    // Frekuensi 5 kHz
const int pwmResolution = 8; // Resolusi 8-bit (0-255)

const float VREF = 3.3;
const float ADC_MAX = 4095.0;

int lastPwmValue = -1;
String fasa = "Tetap";

void setup() {
    Serial.begin(115200);
    analogReadResolution(12);

    // Inisiasi modul PWM perangkat keras internal ESP32
    ledcSetup(pwmChannel, pwmFreq, pwmResolution);
    ledcAttachPin(PIN_PWM, pwmChannel);
}

void loop() {
    uint16_t adcValue = analogRead(PIN_POT);
    
    // Konversi linier dari resolusi ADC (12-bit) ke resolusi PWM (8-bit)
    int pwmValue = map(adcValue, 0, 4095, 0, 255);
    
    // Mengubah siklus kerja (duty cycle) PWM
    ledcWrite(pwmChannel, pwmValue);

    // Kalkulasi tegangan dan penentuan fasa arah sinyal
    float voltage = (adcValue / ADC_MAX) * VREF;
    
    if (pwmValue > lastPwmValue) {
        fasa = "Naik";
    } else if (pwmValue < lastPwmValue) {
        fasa = "Turun";
    } else {
        fasa = "Tetap";
    }
    lastPwmValue = pwmValue;

    Serial.printf("PWM: %d | Tegangan: %.2f V | Fasa: %s\n", pwmValue, voltage, fasa.c_str());
    delay(100);
}  