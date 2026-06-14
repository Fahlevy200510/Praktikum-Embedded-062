#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

// Definisi Jalur Utama SPI (Bus)
#define SPI_SCK  18
#define SPI_MISO 19
#define SPI_MOSI 23

// Definisi Pin Penanda (Chip Select / CS)
#define SD_CS    5
#define TFT_CS   15

// Definisi Pin Kontrol Tambahan TFT
#define TFT_DC   2
#define TFT_RST  4

// Inisiasi Objek Perangkat
Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);
File dataFile;

void setup() {
    Serial.begin(115200);

    // Proteksi Bus Mutlak: Menonaktifkan semua perangkat sebelum SPI dimulai
    pinMode(SD_CS, OUTPUT);
    pinMode(TFT_CS, OUTPUT);
    digitalWrite(SD_CS, HIGH);
    digitalWrite(TFT_CS, HIGH);

    // Membuka jalur komunikasi SPI pada pin spesifik ESP32
    SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI);

    // Inisiasi Modul SD Card
    if (!SD.begin(SD_CS)) {
        Serial.println("Gagal menemukan SD Card");
    } else {
        Serial.println("SD Card terdeteksi");
    }

    // Inisiasi Modul Layar TFT
    tft.begin();
    tft.setRotation(1);
    tft.fillScreen(ILI9341_BLACK);
    tft.setTextColor(ILI9341_WHITE);
    tft.setTextSize(2);
}

void loop() {
    // Operasi 1: Penulisan Memori (Akses SD Card)
    dataFile = SD.open("/log.txt", FILE_APPEND);
    if (dataFile) {
        dataFile.printf("Waktu sistem: %lu ms\n", millis());
        dataFile.close();
        Serial.println("Penulisan SD Card selesai");
    }

    // Operasi 2: Pembaruan Visual (Akses Layar TFT)
    tft.fillScreen(ILI9341_BLACK);
    tft.setCursor(10, 10);
    tft.println("Status SPI: Normal");
    tft.setCursor(10, 40);
    tft.printf("Waktu: %lu ms", millis());

    delay(1000);
}