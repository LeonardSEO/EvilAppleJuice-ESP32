#pragma once
#include <Preferences.h>

class StorageManager {
public:
    StorageManager(const char* namespaceName);
    
    void loadMode(int& mode);
    void saveMode(int mode);
    
private:
    Preferences preferences;
    int currentMode;
    bool dirty;
};
