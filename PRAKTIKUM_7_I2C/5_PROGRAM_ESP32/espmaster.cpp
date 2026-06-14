#include <Wire.h>

#define SLAVE_ADDR 0x45

void setup() {
    Serial.begin(115200);
    Wire.begin(21, 22);
}

void loop() {
    Wire.beginTransmission(SLAVE_ADDR);
    Wire.write("DATA DARI ESP32");
    Wire.endTransmission();
    
    delay(1000);
}