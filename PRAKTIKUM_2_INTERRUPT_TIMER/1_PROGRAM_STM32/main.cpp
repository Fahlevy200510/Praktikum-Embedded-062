#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define BUTTON_PIN  PB0
#define START_BUTTON_PIN PB15
#define LED_PIN     PC13
#define LED_STOP_PIN PB4
#define LED_RUN_PIN PB3
#define OLED_SCL_PIN PB6
#define OLED_SDA_PIN PB7

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

volatile uint32_t count = 0;
volatile bool flag = false;

enum Mode {
    MODE_ACTIVE,
    MODE_IDLE+-+
};

Mode currentMode = MODE_ACTIVE;
uint32_t modeStartMs = 0;

const uint32_t ACTIVE_DURATION_MS = 10000;
const uint32_t IDLE_DURATION_MS = 15000;

const bool LED_ACTIVE_LOW = true;
const uint8_t LED_ON_LEVEL = LED_ACTIVE_LOW ? LOW : HIGH;
const uint8_t LED_OFF_LEVEL = LED_ACTIVE_LOW ? HIGH : LOW;

bool ledState = false;
int32_t lastDisplayedSec = -1;
Mode lastDisplayedMode = MODE_IDLE;
bool programRunning = false;
bool lastDisplayedRunning = true;
bool lastStartButtonState = HIGH;

uint32_t getModeDurationMs() {
    return (currentMode == MODE_ACTIVE) ? ACTIVE_DURATION_MS : IDLE_DURATION_MS;
}

void setProgramIndicator(bool running) {
    digitalWrite(LED_RUN_PIN, running ? HIGH : LOW);
    digitalWrite(LED_STOP_PIN, running ? LOW : HIGH);
}

void updateModeDisplay(uint32_t remainingSec) {
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);

    display.setTextSize(1);
    display.setCursor(0, 0);
    display.printf("STATUS: %s", programRunning ? "RUNNING" : "STOP");

    display.setTextSize(2);
    display.setCursor(0, 20);
    if (!programRunning) {
        display.println("STOP");
    } else if (currentMode == MODE_ACTIVE) {
        display.println("ACTIVE");
    } else {
        display.println("IDLE");
    }

    display.setTextSize(1);
    display.setCursor(0, 56);
    if (programRunning) {
        display.printf("Sisa: %lus", remainingSec);
    } else {
        display.print("Tekan B15 untuk mulai");
    }
    display.display();
}

void setLed(bool isOn) {
    ledState = isOn;
    digitalWrite(LED_PIN, ledState ? LED_ON_LEVEL : LED_OFF_LEVEL);
}

void buttonISR() {
    count++;
    flag = true;
}

void setup() {
    Serial.begin(115200);
    delay(2000);
    Serial.println("Program 01: EXTI Interrupt - STM32\n");

    Wire.setSCL(OLED_SCL_PIN);
    Wire.setSDA(OLED_SDA_PIN);
    Wire.begin();

    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("OLED SSD1306 gagal init");
        while (true) {
            delay(1000);
        }
    }
    
    pinMode(START_BUTTON_PIN, INPUT_PULLUP);
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    pinMode(LED_PIN, OUTPUT);
    pinMode(LED_STOP_PIN, OUTPUT);
    pinMode(LED_RUN_PIN, OUTPUT);

    setLed(false);
    setProgramIndicator(false);
    
    attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), buttonISR, FALLING);
    Serial.println("EXTI configured on PB0 (FALLING edge)");

    currentMode = MODE_ACTIVE;
    modeStartMs = 0;
    Serial.println("Status STOP: tekan B15 untuk memulai program");
    updateModeDisplay(0);
    lastDisplayedRunning = programRunning;
}

void loop() {
    bool startButtonState = digitalRead(START_BUTTON_PIN);

    if (lastStartButtonState == HIGH && startButtonState == LOW) {
        delay(20);
        if (digitalRead(START_BUTTON_PIN) == LOW) {
            if (!programRunning) {
                programRunning = true;
                setProgramIndicator(true);
                currentMode = MODE_ACTIVE;
                modeStartMs = millis();
                setLed(false);
                lastDisplayedSec = -1;
                Serial.println("Status RUNNING: mode ACTIVE dimulai");
            } else {
                programRunning = false;
                setProgramIndicator(false);
                setLed(false);
                currentMode = MODE_ACTIVE;
                modeStartMs = 0;
                lastDisplayedSec = -1;
                Serial.println("Status STOP: program dihentikan, tekan B15 untuk mulai");
            }
        }
    }

    lastStartButtonState = startButtonState;

    if (!programRunning) {
        if (flag) {
            noInterrupts();
            flag = false;
            uint32_t localCount = count;
            interrupts();
            Serial.printf("Interrupt #%lu diabaikan (STOP)\n", localCount);
        }

        if (lastDisplayedRunning != programRunning) {
            updateModeDisplay(0);
            lastDisplayedRunning = programRunning;
            lastDisplayedMode = currentMode;
        }
        return;
    }

    uint32_t now = millis();
    uint32_t durationMs = getModeDurationMs();
    uint32_t elapsedMs = now - modeStartMs;
    uint32_t remainingMs = (elapsedMs >= durationMs) ? 0 : (durationMs - elapsedMs);
    uint32_t remainingSec = (remainingMs + 999) / 1000;

    if (lastDisplayedRunning != programRunning || lastDisplayedMode != currentMode || lastDisplayedSec != static_cast<int32_t>(remainingSec)) {
        updateModeDisplay(remainingSec);
        lastDisplayedRunning = programRunning;
        lastDisplayedMode = currentMode;
        lastDisplayedSec = remainingSec;
    }

    if (currentMode == MODE_ACTIVE && (now - modeStartMs >= ACTIVE_DURATION_MS)) {
        currentMode = MODE_IDLE;
        modeStartMs = now;
        setLed(true);
        Serial.println("Mode IDLE (15s): LED selalu ON, tombol diabaikan");
        lastDisplayedSec = -1;
    } else if (currentMode == MODE_IDLE && (now - modeStartMs >= IDLE_DURATION_MS)) {
        currentMode = MODE_ACTIVE;
        modeStartMs = now;
        Serial.println("Mode ACTIVE (10s): tombol dapat ON/OFF LED");
        lastDisplayedSec = -1;
    }

    if (flag) {
        noInterrupts();
        flag = false;
        uint32_t localCount = count;
        interrupts();

        if (currentMode == MODE_ACTIVE) {
            setLed(!ledState);
            Serial.printf("Interrupt #%lu -> LED %s (ACTIVE)\n", localCount, ledState ? "ON" : "OFF");
        } else {
            Serial.printf("Interrupt #%lu diabaikan (IDLE)\n", localCount);
        }
    }
}