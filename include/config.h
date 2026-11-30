#pragma once

// BLE advertising configuration
constexpr int BLE_TX_POWER_MAX = 9;  // dBm, max for ESP32-C3
constexpr int ADVERTISING_INTERVAL_MS = 100;
constexpr uint8_t BLE_NAME[] = "Apple Device";

// Button debounce
constexpr unsigned long BUTTON_DEBOUNCE_MS = 50;
constexpr unsigned long BUTTON_LONG_PRESS_MS = 1000;

// State management
constexpr unsigned long LED_BLINK_INTERVAL_MS = 500;
constexpr unsigned long DIAGNOSTICS_INTERVAL_MS = 60000;  // Every minute
