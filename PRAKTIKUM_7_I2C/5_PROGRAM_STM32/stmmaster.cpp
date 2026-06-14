#include <Wire.h>

#define SLAVE_ADDR 0x32

void setup() {
    Serial.begin(115200);
    Wire.begin(); 
}

void loop() {
    Wire.beginTransmission(SLAVE_ADDR);
    Wire.write("DATA DARI STM32");
    Wire.endTransmission();
    
    delay(1000);
}