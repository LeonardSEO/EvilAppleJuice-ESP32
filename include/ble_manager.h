#pragma once
#include <Arduino.h>
#include "devices.hpp"

class BleManager {
public:
    BleManager();
    ~BleManager();

    void init(const char* name);
    void setAdvertisingData(const AppleDevice& device, uint8_t mac[6]);
    void startAdvertising();
    void stopAdvertising();
    void generateRandomMac(uint8_t mac[6]);

private:
    bool isAdvertising;
    bool initialized;
};