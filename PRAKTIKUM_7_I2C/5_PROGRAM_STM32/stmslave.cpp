#include <Wire.h>

#define SLAVE_ADDR 0x45

void onReceiveData(int numBytes) {
    String data = "";
    while (Wire.available()) {
        data += (char)Wire.read();
    }
    Serial.print("Diterima dari Master: ");
    Serial.println(data);
}

void setup() {
    Serial.begin(115200);
    Wire.begin(SLAVE_ADDR);
    Wire.onReceive(onReceiveData);
}

void loop() {
    // Kosong. Slave dipicu oleh interupsi hardware SCL.
}