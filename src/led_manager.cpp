#include "led_manager.h"
#include "board_config.h"
#include "config.h"
#include "led.hpp"

LedManager::LedManager()
    : leftState(0)
    , rightState(0)
    , lastBlink(0)
{
    initLeds();
}

void LedManager::update(unsigned long currentTime) {
    updateLed(LED_LEFT_PIN, leftState, currentTime);
    if (LED_RIGHT_PIN >= 0) {
        updateLed(LED_RIGHT_PIN, rightState, currentTime);
    }
}

void LedManager::setLeft(uint8_t state) {
    leftState = state;
}

void LedManager::setRight(uint8_t state) {
    rightState = state;
}

void LedManager::setAll(uint8_t left, uint8_t right) {
    leftState = left;
    rightState = right;
}

void LedManager::updateLed(int pin, uint8_t state, unsigned long currentTime) {
    if (pin < 0) return;
    
    if (LED_TYPE == LED_GPIO) {
        switch (state) {
            case OFF:
                digitalWrite(pin, LED_ACTIVE_LOW ? HIGH : LOW);
                break;
            case ON:
                digitalWrite(pin, LED_ACTIVE_LOW ? LOW : HIGH);
                break;
            case FLASH:
                if (currentTime - lastBlink >= LED_BLINK_INTERVAL_MS) {
                    lastBlink = currentTime;
                    digitalWrite(pin, LED_ACTIVE_LOW ? LOW : HIGH);
                }
                break;
        }
    }
    // WS2812 LEDs are handled by their driver library
}
