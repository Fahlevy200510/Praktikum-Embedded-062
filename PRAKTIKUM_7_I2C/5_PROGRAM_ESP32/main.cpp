#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

#define I2C_SDA 21
#define I2C_SCL 22
#define DHT_PIN 4      
#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);           
Adafruit_MPU6050 mpu;                         
Adafruit_SSD1306 display(128, 64, &Wire, -1); 

void setup() {
    Serial.begin(115200);

    Wire.begin(I2C_SDA, I2C_SCL);
    dht.begin();

    lcd.init();
    lcd.backlight();

    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("Gagal menemukan OLED");
    }

    if (!mpu.begin()) {
        Serial.println("Gagal menemukan MPU6050");
    }
}

void loop() {
    float temp = dht.readTemperature();
    sensors_event_t a, g, temp_mpu;
    mpu.getEvent(&a, &g, &temp_mpu);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Suhu: "); lcd.print(temp); lcd.print(" C");

    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.printf("Accel X: %.2f\n", a.acceleration.x);
    display.display();

    delay(1000);
}