#pragma once
#include "board_config.h"

class LedManager {
public:
    LedManager();
    
    void update(unsigned long currentTime);
    void setLeft(uint8_t state);
    void setRight(uint8_t state);
    void setAll(uint8_t left, uint8_t right);
    
private:
    uint8_t leftState;
    uint8_t rightState;
    unsigned long lastBlink;
    
    void updateLed(int pin, uint8_t state, unsigned long currentTime);
};
