#include "button_manager.h"
#include "config.h"

ButtonManager::ButtonManager()
    : lastState(buttonPressed())
    , lastChange(0)
    , pressStart(0)
    , isPressed(false)
    , needReset(false)
{
    initButton();
}

ButtonEvent ButtonManager::poll(unsigned long currentTime) {
    bool current = buttonPressed();
    
    if (current != lastState) {
        lastChange = currentTime;
        lastState = current;
    }
    
    if (current && !isPressed && currentTime - lastChange >= BUTTON_DEBOUNCE_MS) {
        isPressed = true;
        pressStart = currentTime;
    }
    
    if (!current && isPressed) {
        isPressed = false;
        unsigned long duration = currentTime - pressStart;
        
        if (duration >= BUTTON_LONG_PRESS_MS) {
            return ButtonEvent::LONG_PRESS;
        }
        return ButtonEvent::SHORT_PRESS;
    }
    
    return ButtonEvent::NONE;
}
