#include <Arduino.h>

#define LED1 2
#define LED2 4

const int MAX_BUFFER = 64;
char rxBuffer[MAX_BUFFER];
int rxIndex = 0;
bool newDataReady = false;

void setup() {
    Serial.begin(115200);
    
    pinMode(LED1, OUTPUT);
    pinMode(LED2, OUTPUT);
    digitalWrite(LED1, LOW);
    digitalWrite(LED2, LOW);
}

void loop() {
    while (Serial.available() > 0 && !newDataReady) {
        char inChar = Serial.read();
        
        if (inChar == '\n') {
            rxBuffer[rxIndex] = '\0';
            newDataReady = true;
        } else {
            if (rxIndex < MAX_BUFFER - 1) {
                rxBuffer[rxIndex++] = inChar;
            }
        }
    }

    if (newDataReady) {
        String cmd = String(rxBuffer);
        cmd.trim();
        
        if (cmd == "LED1_ON") digitalWrite(LED1, HIGH);
        else if (cmd == "LED1_OFF") digitalWrite(LED1, LOW);
        else if (cmd == "LED2_ON") digitalWrite(LED2, HIGH);
        else if (cmd == "LED2_OFF") digitalWrite(LED2, LOW);

        int s1 = digitalRead(LED1);
        int s2 = digitalRead(LED2);
        Serial.printf("STATUS:%d,%d\n", s1, s2);

        rxIndex = 0;
        newDataReady = false;
    }
}