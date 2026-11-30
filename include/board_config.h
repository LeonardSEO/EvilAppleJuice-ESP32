#pragma once
#include <Arduino.h>

// Board identification - exactly one must be defined via build_flags
#if (defined(BOARD_LUATOS) + defined(BOARD_SUPERMINI) + defined(BOARD_PRO_MINI) + \
     defined(BOARD_SUPERMINI_PLUS) + defined(BOARD_SUPERMINI_OLED) + \
     defined(BOARD_XIAO_ESP32C3) + defined(BOARD_LOLIN_C3_MINI_V1) + \
     defined(BOARD_LOLIN_C3_MINI_V2) + defined(BOARD_LOLIN_C3_PICO) + \
     defined(BOARD_ESP32C3_DEVKITM) + defined(BOARD_ESP32C3_DEVKITC) + \
     defined(BOARD_ADAFRUIT_QTPY) + defined(BOARD_ELECROW_C3_MINI) + \
     defined(BOARD_WAVESHARE_C3_ZERO)) != 1
#error "Define exactly one supported board"
#endif

// LED types
enum LedType { LED_NONE, LED_GPIO, LED_WS2812 };

// Board profiles
#if defined(BOARD_LUATOS)
// AirM2M CORE ESP32C3 - dual GPIO LEDs (external flash)
constexpr LedType LED_TYPE = LED_GPIO;
constexpr int LED_LEFT_PIN = 12;
constexpr int LED_RIGHT_PIN = 13;
constexpr bool LED_ACTIVE_LOW = false;
constexpr bool HAS_BUTTON = true;
constexpr int BUTTON_PIN = 9;
constexpr bool BUTTON_ACTIVE_LOW = true;
#elif defined(BOARD_SUPERMINI)
// ESP32-C3 SuperMini - single GPIO LED
constexpr LedType LED_TYPE = LED_GPIO;
constexpr int LED_LEFT_PIN = 8;
constexpr int LED_RIGHT_PIN = -1;
constexpr bool LED_ACTIVE_LOW = true;
constexpr bool HAS_BUTTON = true;
constexpr int BUTTON_PIN = 9;
constexpr bool BUTTON_ACTIVE_LOW = true;
#elif defined(BOARD_PRO_MINI)
// ESP32-C3FH4 Pro Mini
constexpr LedType LED_TYPE = LED_GPIO;
constexpr int LED_LEFT_PIN = 2;
constexpr int LED_RIGHT_PIN = -1;
constexpr bool LED_ACTIVE_LOW = true;
constexpr bool HAS_BUTTON = true;
constexpr int BUTTON_PIN = 9;
constexpr bool BUTTON_ACTIVE_LOW = true;
#elif defined(BOARD_SUPERMINI_PLUS)
// ESP32-C3 SuperMini Plus V2 - shared GPIO/WS2812 on GPIO8
constexpr LedType LED_TYPE = LED_GPIO;
constexpr int LED_LEFT_PIN = 8;
constexpr int LED_RIGHT_PIN = -1;
constexpr bool LED_ACTIVE_LOW = true;
constexpr bool HAS_BUTTON = true;
constexpr int BUTTON_PIN = 9;
constexpr bool BUTTON_ACTIVE_LOW = true;
#elif defined(BOARD_SUPERMINI_OLED)
// ESP32-C3 SuperMini OLED
constexpr LedType LED_TYPE = LED_GPIO;
constexpr int LED_LEFT_PIN = 8;
constexpr int LED_RIGHT_PIN = -1;
constexpr bool LED_ACTIVE_LOW = true;
constexpr bool HAS_BUTTON = true;
constexpr int BUTTON_PIN = 9;
constexpr bool BUTTON_ACTIVE_LOW = true;
#elif defined(BOARD_XIAO_ESP32C3)
// Seeed XIAO ESP32C3 - no programmable LED
constexpr LedType LED_TYPE = LED_NONE;
constexpr int LED_LEFT_PIN = -1;
constexpr int LED_RIGHT_PIN = -1;
constexpr bool LED_ACTIVE_LOW = false;
constexpr bool HAS_BUTTON = true;
constexpr int BUTTON_PIN = 9;
constexpr bool BUTTON_ACTIVE_LOW = true;
#elif defined(BOARD_LOLIN_C3_MINI_V1)
// LOLIN C3 Mini V1.0 - GPIO LED
constexpr LedType LED_TYPE = LED_GPIO;
constexpr int LED_LEFT_PIN = 7;
constexpr int LED_RIGHT_PIN = -1;
constexpr bool LED_ACTIVE_LOW = true;
constexpr bool HAS_BUTTON = true;
constexpr int BUTTON_PIN = 9;
constexpr bool BUTTON_ACTIVE_LOW = true;
#elif defined(BOARD_LOLIN_C3_MINI_V2)
// LOLIN C3 Mini V2.1 - WS2812B RGB LED
constexpr LedType LED_TYPE = LED_WS2812;
constexpr int LED_LEFT_PIN = 7;
constexpr int LED_RIGHT_PIN = -1;
constexpr bool LED_ACTIVE_LOW = false;
constexpr bool HAS_BUTTON = true;
constexpr int BUTTON_PIN = 9;
constexpr bool BUTTON_ACTIVE_LOW = true;
#elif defined(BOARD_LOLIN_C3_PICO)
// LOLIN C3 Pico - WS2812 RGB LED
constexpr LedType LED_TYPE = LED_WS2812;
constexpr int LED_LEFT_PIN = 7;
constexpr int LED_RIGHT_PIN = -1;
constexpr bool LED_ACTIVE_LOW = false;
constexpr bool HAS_BUTTON = true;
constexpr int BUTTON_PIN = 9;
constexpr bool BUTTON_ACTIVE_LOW = true;
#elif defined(BOARD_ESP32C3_DEVKITM)
// ESP32-C3-DevKitM-1 - RGB LED
constexpr LedType LED_TYPE = LED_GPIO;
constexpr int LED_LEFT_PIN = 8;
constexpr int LED_RIGHT_PIN = -1;
constexpr bool LED_ACTIVE_LOW = true;
constexpr bool HAS_BUTTON = true;
constexpr int BUTTON_PIN = 9;
constexpr bool BUTTON_ACTIVE_LOW = true;
#elif defined(BOARD_ESP32C3_DEVKITC)
// ESP32-C3-DevKitC-02 - RGB LED
constexpr LedType LED_TYPE = LED_GPIO;
constexpr int LED_LEFT_PIN = 8;
constexpr int LED_RIGHT_PIN = -1;
constexpr bool LED_ACTIVE_LOW = true;
constexpr bool HAS_BUTTON = true;
constexpr int BUTTON_PIN = 9;
constexpr bool BUTTON_ACTIVE_LOW = true;
#elif defined(BOARD_ADAFRUIT_QTPY)
// Adafruit QT Py ESP32-C3 - NeoPixel on GPIO2
constexpr LedType LED_TYPE = LED_WS2812;
constexpr int LED_LEFT_PIN = 2;
constexpr int LED_RIGHT_PIN = -1;
constexpr bool LED_ACTIVE_LOW = false;
constexpr bool HAS_BUTTON = true;
constexpr int BUTTON_PIN = 9;
constexpr bool BUTTON_ACTIVE_LOW = true;
#elif defined(BOARD_ELECROW_C3_MINI)
// Elecrow ESP32-C3 Mini - WS2812 on GPIO8
constexpr LedType LED_TYPE = LED_WS2812;
constexpr int LED_LEFT_PIN = 8;
constexpr int LED_RIGHT_PIN = -1;
constexpr bool LED_ACTIVE_LOW = false;
constexpr bool HAS_BUTTON = true;
constexpr int BUTTON_PIN = 9;
constexpr bool BUTTON_ACTIVE_LOW = true;
#elif defined(BOARD_WAVESHARE_C3_ZERO)
// Waveshare ESP32-C3-Zero - WS2812 on GPIO10
constexpr LedType LED_TYPE = LED_WS2812;
constexpr int LED_LEFT_PIN = 10;
constexpr int LED_RIGHT_PIN = -1;
constexpr bool LED_ACTIVE_LOW = false;
constexpr bool HAS_BUTTON = true;
constexpr int BUTTON_PIN = 9;
constexpr bool BUTTON_ACTIVE_LOW = true;
#endif

// Initialize LEDs for this board
inline void initLeds() {
    if (LED_TYPE == LED_GPIO) {
        pinMode(LED_LEFT_PIN, OUTPUT);
        if (LED_RIGHT_PIN >= 0) {
            pinMode(LED_RIGHT_PIN, OUTPUT);
        }
        digitalWrite(LED_LEFT_PIN, LED_ACTIVE_LOW ? HIGH : LOW);
        if (LED_RIGHT_PIN >= 0) {
            digitalWrite(LED_RIGHT_PIN, LED_ACTIVE_LOW ? HIGH : LOW);
        }
    }
    // WS2812 LEDs are initialized by their driver library
}

// Initialize button
inline void initButton() {
    if (HAS_BUTTON) {
        pinMode(BUTTON_PIN, INPUT_PULLUP);
    }
}

// Check if button is pressed
inline bool buttonPressed() {
    if (!HAS_BUTTON) return false;
    return digitalRead(BUTTON_PIN) == (BUTTON_ACTIVE_LOW ? LOW : HIGH);
}
