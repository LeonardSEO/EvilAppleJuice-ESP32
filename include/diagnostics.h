#pragma once
#include <Arduino.h>
#include <stdint.h>

// Memory diagnostics
void printMemoryDiagnostics();
void trackHeapBaseline();
void reportMemoryLeaks();
size_t getAvailableHeap();
size_t getMinAvailableHeap();
size_t getLargestFreeBlock();

// Performance tracking
void recordStartupTime();
void printPerformanceReport();
unsigned long getBootTimeMs();

// Heap fragmentation analysis
void printHeapFragmentation();
