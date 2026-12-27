#pragma once
#include <Arduino.h>

namespace SparkFunLargeDigitDriver {
    void display(int currentValue);
    void displayBlank();
    void setup();
}

extern byte segmentLatch; // 5 // white
extern byte segmentClock; // 6 // red
extern byte segmentData;  // 7  // black