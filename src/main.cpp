#include <Arduino.h>
#include "board_config.h"
#include "config.h"
#include "led.hpp"
#include "led_manager.h"
#include "button_manager.h"
#include "storage_manager.h"
#include "ble_manager.h"
#include "diagnostics.h"
#include "devices.hpp"

BleManager* bleManager = nullptr;
LedManager* ledManager = nullptr;
ButtonManager* buttonManager = nullptr;
StorageManager* storageManager = nullptr;

int currentMode = 0;
unsigned long lastDiagnostics = 0;

void setup() {
    recordStartupTime();
    trackHeapBaseline();
    
    Serial.begin(115200);
    Serial.println("ESP32-C3 BLE Broadcaster Initializing...");
    
    ledManager = new LedManager();
    buttonManager = new ButtonManager();
    storageManager = new StorageManager("ble-broadcaster");
    bleManager = new BleManager();
    
    storageManager->loadMode(currentMode);
    
    bleManager->init("Apple Device");
    
    Serial.printf("Loaded mode: %d\n", currentMode);
}

void loop() {
    unsigned long currentTime = millis();
    
    ButtonEvent event = buttonManager->poll(currentTime);
    
    switch (event) {
        case ButtonEvent::SHORT_PRESS:
            currentMode = (currentMode + 1) % (sizeof(stateTable) / sizeof(stateTable[0]));
            storageManager->saveMode(currentMode);
            Serial.printf("Mode changed: %d\n", currentMode);
            break;
            
        case ButtonEvent::LONG_PRESS:
            currentMode = 0;
            storageManager->saveMode(currentMode);
            Serial.printf("Mode reset to: %d\n", currentMode);
            break;
            
        case ButtonEvent::NONE:
            break;
    }
    
    ledManager->setAll(stateTable[currentMode][0], stateTable[currentMode][1]);
    ledManager->update(currentTime);
    
    uint8_t mac[6];
    bleManager->generateRandomMac(mac);
    
    switch (currentMode) {
        case 0: bleManager->setAdvertisingData(ALL_DEVICES[AIRPODS], mac); break;
        case 1: bleManager->setAdvertisingData(ALL_DEVICES[POWER_BEATS], mac); break;
        case 2: bleManager->setAdvertisingData(ALL_DEVICES[BEATS_X], mac); break;
        case 3: bleManager->setAdvertisingData(ALL_DEVICES[BEATS_SOLO_3], mac); break;
        case 4: bleManager->setAdvertisingData(ALL_DEVICES[BEATS_STUDIO_3], mac); break;
        case 5: bleManager->setAdvertisingData(ALL_DEVICES[AIRPODS_MAX], mac); break;
        case 6: bleManager->setAdvertisingData(ALL_DEVICES[POWER_BEATS_PRO], mac); break;
        case 7: bleManager->setAdvertisingData(ALL_DEVICES[BEATS_SOLO_PRO], mac); break;
        case 8: bleManager->setAdvertisingData(ALL_DEVICES[AIRPODS_PRO], mac); break;
    }
    
    bleManager->startAdvertising();
    
    if (currentTime - lastDiagnostics >= DIAGNOSTICS_INTERVAL_MS) {
        printMemoryDiagnostics();
        lastDiagnostics = currentTime;
    }
    
    delay(1);
}
