#include "storage_manager.h"

StorageManager::StorageManager(const char* namespaceName)
    : currentMode(0)
    , dirty(false)
{
    preferences.begin(namespaceName, false);
}

void StorageManager::loadMode(int& mode) {
    currentMode = preferences.getInt("mode", 0);
    mode = currentMode;
    dirty = false;
}

void StorageManager::saveMode(int mode) {
    if (mode != currentMode) {
        preferences.putInt("mode", mode);
        currentMode = mode;
        dirty = false;
    }
}
