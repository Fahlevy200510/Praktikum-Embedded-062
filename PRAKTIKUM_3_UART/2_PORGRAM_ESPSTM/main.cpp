#include <Arduino.h>

const int MAX_BUFFER = 64;
char pcBuffer[MAX_BUFFER];
char stmBuffer[MAX_BUFFER];
int pcIndex = 0;
int stmIndex = 0;

void setup() {
    Serial.begin(115200);   // UART0: Terhubung ke Komputer
    Serial2.begin(115200);  // UART2: Terhubung ke STM32 (Pin RX=16, TX=17)
}

void loop() {
    // Rute Komputer -> STM32
    while (Serial.available() > 0) {
        char inChar = Serial.read();
        if (inChar == '\n') {
            pcBuffer[pcIndex] = '\0';
            Serial2.println(pcBuffer);
            pcIndex = 0;
        } else if (pcIndex < MAX_BUFFER - 1) {
            pcBuffer[pcIndex++] = inChar;
        }
    }

    // Rute STM32 -> Komputer
    while (Serial2.available() > 0) {
        char inChar = Serial2.read();
        if (inChar == '\n') {
            stmBuffer[stmIndex] = '\0';
            Serial.println(stmBuffer);
            stmIndex = 0;
        } else if (stmIndex < MAX_BUFFER - 1) {
            stmBuffer[stmIndex++] = inChar;
        }
    }
}