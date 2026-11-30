#pragma once
#include "board_config.h"

enum class ButtonEvent {
    NONE,
    SHORT_PRESS,
    LONG_PRESS
};

class ButtonManager {
public:
    ButtonManager();
    
    ButtonEvent poll(unsigned long currentTime);
    
private:
    bool lastState;
    unsigned long lastChange;
    unsigned long pressStart;
    
    bool isPressed;
    bool needReset;
};
