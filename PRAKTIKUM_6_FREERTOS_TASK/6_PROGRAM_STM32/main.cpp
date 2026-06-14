#include <Arduino.h>
#include <STM32FreeRTOS.h>

#define LED1_PIN PC13
#define LED2_PIN PB0
#define BTN_PIN  PA0

TaskHandle_t Task_LED1_Handle;
TaskHandle_t Task_LED2_Handle;
TaskHandle_t Task_Monitor_Handle;

volatile uint32_t toggleLED1 = 0;
volatile uint32_t toggleLED2 = 0;

// Fungsi pembantu untuk menerjemahkan status Task RTOS menjadi teks
const char* getStateString(eTaskState state) {
    switch(state) {
        case eRunning:   return "RUNNING";
        case eReady:     return "READY";
        case eBlocked:   return "BLOCKED";
        case eSuspended: return "SUSPENDED";
        case eDeleted:   return "DELETED";
        default:         return "UNKNOWN";
    }
}

void vTask_LED1(void *pvParameters) {
    pinMode(LED1_PIN, OUTPUT);
    for (;;) {
        digitalWrite(LED1_PIN, !digitalRead(LED1_PIN));
        toggleLED1++;
        vTaskDelay(pdMS_TO_TICKS(500)); // Delay non-blocking 500ms
    }
}

void vTask_LED2(void *pvParameters) {
    pinMode(LED2_PIN, OUTPUT);
    for (;;) {
        digitalWrite(LED2_PIN, !digitalRead(LED2_PIN));
        toggleLED2++;
        vTaskDelay(pdMS_TO_TICKS(200)); // Delay non-blocking 200ms
    }
}

void vTask_Monitor(void *pvParameters) {
    pinMode(BTN_PIN, INPUT_PULLUP);
    
    // Asumsi ukuran Heap yang dialokasikan pada FreeRTOSConfig.h
    const uint32_t TOTAL_HEAP = configTOTAL_HEAP_SIZE; 

    for (;;) {
        uint32_t freeHeap = xPortGetFreeHeapSize();
        uint32_t minFreeHeap = xPortGetMinimumEverFreeHeapSize();
        uint32_t usedHeap = TOTAL_HEAP - freeHeap;
        uint32_t heapPercentage = (usedHeap * 100) / TOTAL_HEAP;
        
        bool btnState = digitalRead(BTN_PIN) == LOW; // Active Low
        TickType_t currentTick = xTaskGetTickCount();

        Serial.println("\n--- Status Task ---");
        
        // Membaca status dan sisa stack Task LED1
        eTaskState state1 = eTaskGetState(Task_LED1_Handle);
        UBaseType_t stack1 = uxTaskGetStackHighWaterMark(Task_LED1_Handle);
        UBaseType_t prio1 = uxTaskPriorityGet(Task_LED1_Handle);
        Serial.printf("  Task_LED1    | Prio: %d | State: %s   | Stack Free: %lu words\n", prio1, getStateString(state1), stack1);
        Serial.printf("[DATA]TASK,Task_LED1,%d,%lu,%lu,%lu\n", prio1, stack1, toggleLED1, currentTick);

        // Membaca status dan sisa stack Task LED2
        eTaskState state2 = eTaskGetState(Task_LED2_Handle);
        UBaseType_t stack2 = uxTaskGetStackHighWaterMark(Task_LED2_Handle);
        UBaseType_t prio2 = uxTaskPriorityGet(Task_LED2_Handle);
        Serial.printf("  Task_LED2    | Prio: %d | State: %s   | Stack Free: %lu words\n", prio2, getStateString(state2), stack2);
        Serial.printf("[DATA]TASK,Task_LED2,%d,%lu,%lu,%lu\n", prio2, stack2, toggleLED2, currentTick);

        // Membaca status Monitor
        UBaseType_t stackM = uxTaskGetStackHighWaterMark(NULL);
        UBaseType_t prioM = uxTaskPriorityGet(NULL);
        Serial.printf("  Task_Monitor | Prio: %d | State: RUNNING | Stack Free: %lu words\n", prioM, stackM);
        Serial.printf("[DATA]TASK,Task_Monitor,%d,%lu,0,%lu\n", prioM, stackM, currentTick);

        Serial.println("\n--- Counter Toggle LED ---");
        Serial.printf("Task LED1 (PC13): %lu toggle\n", toggleLED1);
        Serial.printf("Task LED2 (PB0) : %lu toggle\n", toggleLED2);

        Serial.println("\n=== Informasi Heap FreeRTOS ===");
        Serial.printf("Total Heap  : %lu bytes\n", TOTAL_HEAP);
        Serial.printf("Digunakan   : %lu bytes (%lu%%)\n", usedHeap, heapPercentage);
        Serial.printf("Tersisa     : %lu bytes\n", freeHeap);
        Serial.printf("Minimum     : %lu bytes (pernah tercatat)\n", minFreeHeap);
        Serial.printf("[DATA]HEAP,%lu,%lu,%lu\n", freeHeap, minFreeHeap, currentTick);
        
        Serial.printf("\nTombol PA0: %s\n", btnState ? "DITEKAN" : "DILEPAS");
        Serial.printf("[Task_LED1] Toggle #%lu | Stack free: %lu words | Tick: %lu\n", toggleLED1, stack1, currentTick);
        Serial.printf("[Task_LED2] Toggle #%lu | Stack free: %lu words | Tick: %lu\n", toggleLED2, stack2, currentTick);
        Serial.println("==================================================");

        vTaskDelay(pdMS_TO_TICKS(2000)); // Pembaruan layar setiap 2 detik
    }
}

void setup() {
    Serial.begin(115200);
    delay(1000);

    // Pembuatan Task RTOS
    xTaskCreate(vTask_LED1, "Task_LED1", 128, NULL, 2, &Task_LED1_Handle);
    xTaskCreate(vTask_LED2, "Task_LED2", 128, NULL, 1, &Task_LED2_Handle);
    xTaskCreate(vTask_Monitor, "Task_Monitor", 256, NULL, 3, &Task_Monitor_Handle);

    // Memulai sistem penjadwalan
    vTaskStartScheduler();
}

void loop() {
    // Kosong. Kendali prosesor sepenuhnya diambil alih oleh FreeRTOS.
}