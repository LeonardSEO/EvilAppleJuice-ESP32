#include "diagnostics.h"
#include <esp_heap_caps.h>
#include <esp_timer.h>

static size_t s_heapBaseline = 0;
static unsigned long s_bootStartMs = 0;

void trackHeapBaseline() {
    s_heapBaseline = ESP.getFreeHeap();
}

void printMemoryDiagnostics() {
    Serial.println("=== Memory Diagnostics ===");
    Serial.printf("Free heap:          %u\n", ESP.getFreeHeap());
    Serial.printf("Baseline heap:      %u\n", s_heapBaseline);
    Serial.printf("Delta (used since): %u\n", s_heapBaseline > 0 ? s_heapBaseline - ESP.getFreeHeap() : 0);
    Serial.printf("Min free heap:      %u\n", ESP.getMinFreeHeap());
    Serial.printf("Largest free block: %u\n", heap_caps_get_largest_free_block(MALLOC_CAP_8BIT));
    Serial.printf("Firmware size:      %u\n", ESP.getSketchSize());
    Serial.printf("SPI RAM available:  %u\n", heap_caps_get_free_size(MALLOC_CAP_SPIRAM));
    Serial.printf("Internal free:      %u\n", heap_caps_get_free_size(MALLOC_CAP_INTERNAL));
    Serial.println();
}

void printHeapFragmentation() {
    Serial.println("=== Heap Fragmentation ===");
    size_t freeTotal = ESP.getFreeHeap();
    size_t largestBlock = heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);
    
    if (freeTotal > 0) {
        float fragmentation = (1.0f - (float)largestBlock / (float)freeTotal) * 100.0f;
        Serial.printf("Fragmentation: %.1f%%\n", fragmentation);
        if (fragmentation < 20.0f) {
            Serial.println("Status: Good");
        } else if (fragmentation < 50.0f) {
            Serial.println("Status: Moderate");
        } else {
            Serial.println("Status: High - consider compaction");
        }
    }
    Serial.println();
}

void reportMemoryLeaks() {
    if (s_heapBaseline > 0) {
        size_t used = s_heapBaseline - ESP.getFreeHeap();
        if (used > 1024) {
            Serial.printf("Possible memory leak: %u bytes used since baseline\n", used);
        }
    }
}

void recordStartupTime() {
    s_bootStartMs = millis();
}

unsigned long getBootTimeMs() {
    if (s_bootStartMs == 0) {
        recordStartupTime();
    }
    return millis() - s_bootStartMs;
}

void printPerformanceReport() {
    Serial.println("=== Performance Report ===");
    Serial.printf("Boot time:    %lu ms\n", getBootTimeMs());
    Serial.printf("CPU freq:     %u MHz\n", ESP.getCpuFreqMHz());
    Serial.printf("Uptime:       %lu ms\n", millis());
    printMemoryDiagnostics();
    printHeapFragmentation();
}

size_t getAvailableHeap() {
    return ESP.getFreeHeap();
}

size_t getMinAvailableHeap() {
    return ESP.getMinFreeHeap();
}

size_t getLargestFreeBlock() {
    return heap_caps_get_largest_free_block(MALLOC_CAP_8BIT);
}