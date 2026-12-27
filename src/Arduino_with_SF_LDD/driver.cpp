#pragma once
#include <Arduino.h>
#include "Common/driver.h"
#include "Common/debugPrint.h"
#include "SparkFunLargeDigitDriver/SparkFunLargeDigitDriver.h"
#include "pinout_config.h"

// Definitions for the pin declarations used by SparkFunLargeDigitDriver.
byte segmentLatch = SEGMENT_LATCH_OUTPUT;
byte segmentClock = SEGMENT_CLOCK_OUTPUT;
byte segmentData = SEGMENT_DATA_OUTPUT;

bool greenButtonShortPress = false;
bool yellowButtonShortPress = false;
bool redButtonShortPress = false;

bool greenButtonLongPress = false;
bool yellowButtonLongPress = false;
bool redButtonLongPress = false;

bool greenButtonCurrentlyHolding = false;
bool yellowButtonCurrentlyHolding = false;
bool redButtonCurrentlyHolding = false;


namespace driver {
    constexpr byte GREEN_BUTTON_INPUT_PIN = GREEN_BUTTON_INPUT;
    constexpr byte RED_BUTTON_INPUT_PIN = RED_BUTTON_INPUT;    
    constexpr byte YELLOW_BUTTON_INPUT_PIN = YELLOW_BUTTON_INPUT;
    constexpr byte SEGMENT_LATCH_OUTPUT_PIN = SEGMENT_LATCH_OUTPUT;
    constexpr byte SEGMENT_CLOCK_OUTPUT_PIN = SEGMENT_CLOCK_OUTPUT;
    constexpr byte SEGMENT_DATA_OUTPUT_PIN = SEGMENT_DATA_OUTPUT;

    void display(int currentValue)
    {
        SparkFunLargeDigitDriver::display(currentValue);
    }
    void displayBlank()
    {
        SparkFunLargeDigitDriver::displayBlank();
    }
    void setup()
    {        
        // Set input interrupts for the buttons
        pinMode(driver::GREEN_BUTTON_INPUT_PIN, INPUT_PULLUP);
        pinMode(driver::RED_BUTTON_INPUT_PIN, INPUT_PULLUP);
        pinMode(driver::YELLOW_BUTTON_INPUT_PIN, INPUT_PULLUP);

        SparkFunLargeDigitDriver::setup();
    }
    
    void loop()
    {    

        // Do Nothing for now.
    }
}