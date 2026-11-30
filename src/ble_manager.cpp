#include <Arduino.h>
#include <NimBLEDevice.h>
#include <NimBLEAdvertising.h>
#include "ble_manager.h"
#include "devices.hpp"
#include "board_config.h"
#include "config.h"

BleManager::BleManager()
    : isAdvertising(false), initialized(false)
{
}

BleManager::~BleManager() {
}

void BleManager::init(const char* name) {
    if (initialized) {
        return;
    }
    
    NimBLEDevice::init(name);
    initialized = true;
    isAdvertising = false;
    
    // Default: non-connectable broadcaster
    NimBLEAdvertising* pAdvertising = NimBLEDevice::getAdvertising();
    pAdvertising->setConnectableMode(BLE_GAP_CONN_MODE_NON);
    pAdvertising->setDiscoverableMode(BLE_GAP_DISC_MODE_GEN);
}

void BleManager::setAdvertisingData(const AppleDevice& device, uint8_t mac[6]) {
    uint8_t packet[31];
    size_t packetLen;
    generatePacket(device, packet, packetLen);
    
    // Set random MAC address
    NimBLEAddress addr(mac, BLE_OWN_ADDR_RANDOM);
    NimBLEDevice::setOwnAddrType(BLE_OWN_ADDR_RANDOM);
    NimBLEDevice::setOwnAddr(addr);
    
    // Build raw advertisement packet using NimBLEAdvertisementData
    NimBLEAdvertisementData advData;
    // Packet already contains proper BLE headers (0x1e/0x16 + 0xff + 0x4c00)
    // Use addData to append raw bytes to advertisement
    advData.addData(packet, packetLen);
    
    NimBLEAdvertising* pAdvertising = NimBLEDevice::getAdvertising();
    pAdvertising->setAdvertisementData(advData);
    pAdvertising->enableScanResponse(false);
    
    // 20ms advertising interval
    pAdvertising->setMinInterval(0x20);
    pAdvertising->setMaxInterval(0x20);
}

void BleManager::startAdvertising() {
    if (!isAdvertising) {
        NimBLEAdvertising* pAdvertising = NimBLEDevice::getAdvertising();
        pAdvertising->start();
        isAdvertising = true;
    }
}

void BleManager::stopAdvertising() {
    if (isAdvertising) {
        NimBLEAdvertising* pAdvertising = NimBLEDevice::getAdvertising();
        pAdvertising->stop();
        isAdvertising = false;
    }
}

void BleManager::generateRandomMac(uint8_t mac[6]) {
    for (int i = 0; i < 6; i++) {
        mac[i] = random(256);
    }
    // Set high bit of first byte for locally administered address
    mac[0] |= 0x80;
    // Clear second highest bit (not multicast)
    mac[0] &= ~0x02;
}