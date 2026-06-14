#include <Arduino.h>
#include <ESP32Servo.h>

#define PIN_POT 34
#define PIN_SERVO 26

Servo myServo;

const float VREF = 3.3;
const float ADC_MAX = 4095.0;

int lastAngle = -1;
String fasa = "Tetap";

void setup() {
    Serial.begin(115200);
    analogReadResolution(12);

    // Mengalokasikan timer perangkat keras untuk servo
    ESP32PWM::allocateTimer(0);
    myServo.setPeriodHertz(50); // Standar frekuensi servo: 50 Hz
    myServo.attach(PIN_SERVO, 500, 2400); // Batas lebar pulsa mikrosekon
}

void loop() {
    uint16_t adcValue = analogRead(PIN_POT);
    
    // Konversi linier resolusi ADC ke rentang sudut mekanis mekanis (0-180)
    int angle = map(adcValue, 0, 4095, 0, 180);
    
    // Eksekusi pergerakan motor
    myServo.write(angle);

    float voltage = (adcValue / ADC_MAX) * VREF;
    
    if (angle > lastAngle) {
        fasa = "Naik";
    } else if (angle < lastAngle) {
        fasa = "Turun";
    } else {
        fasa = "Tetap";
    }
    lastAngle = angle;

    Serial.printf("Sudut: %d° | Tegangan: %.2f V | Fasa: %s\n", angle, voltage, fasa.c_str());
    delay(100);
}