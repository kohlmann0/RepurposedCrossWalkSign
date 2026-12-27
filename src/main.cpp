#include <Arduino.h>
#include "Common/debugPrint.h"
#include "Common/driver.h"
#include "Common/stopwatch_logic.h"
#include "Common/mode_logic.h"

// currentMode is defined by the mode logic implementation.
volatile Mode currentMode;
volatile int selectedModeNumber;
volatile int currentValue;


StopwatchState stopwatchState = {false, 0, 0};

// put function declarations here:
int clamp(int, int, int);
void displayCurrentValue();
void EnterChangeMode();
void ExitChangeMode();
void CountUp();
void CountDown();
void ResetToZero();
void HandlePendingButtonEvents();
void ToggleStopwatch();
void StopStopwatch();



void setup() {

#if !(defined(AttachDebugger) && AttachDebugger == 1)
  // If we aren't attaching a debugger, initialize the serial port for the regular Serial output.
  Serial.begin(9600);
  Serial.println(F("*** Setup Begins ***"));
#endif
  
  currentValue = 0;
  selectedModeNumber = 1; // Default to COUNTING mode

  driver::setup(); // Call the driver setup function to initialize the display and any other necessary components
  displayCurrentValue(); // Initialize display to show 0
}

void loop() {
  // Poll the yellow button (no interrupt available on this pin)
  driver::loop();

  HandlePendingButtonEvents();
  displayCurrentValue();
  delay(50); // Allow updates to appear smoothly while still conserving power
}

void ResetToZero() {
  if (currentMode == STOP_WATCH) {
    stopwatchReset(stopwatchState);
  } else {
    currentValue = 0;
  }
}

void CountUp() {
  currentValue = clamp(currentValue + 1, 0, 99);
}

void CountDown() {
  currentValue = clamp(currentValue - 1, 0, 99);
}

void ToggleStopwatch() {
  stopwatchToggle(stopwatchState, millis());
}

void StopStopwatch() {
  stopwatchStop(stopwatchState, millis());
}

void EnterChangeMode() {
  const Mode previousMode = currentMode;
  currentMode = CHANGE_MODE;
  selectedModeNumber = clampModeNumber(modeNumberForMode(previousMode));
  DebugPrint(F("Entered CHANGE_MODE"));
}

void ExitChangeMode() {
  currentMode = modeForNumber(selectedModeNumber);

  if (currentMode == STOP_WATCH) {
    stopwatchReset(stopwatchState);
  } else {
    currentValue = 0;
  }

  DebugPrint(F("Exited CHANGE_MODE"));
}

int clamp(int d, int min, int max) {
  const int t = d < min ? min : d;
  return t > max ? max : t;
}

void displayCurrentValue() {
  if (currentMode == CHANGE_MODE) {
    const bool showModeNumber = ((millis() / 250) % 2) == 0;
    if (showModeNumber) {
      driver::display(selectedModeNumber);
    } else {
      driver::displayBlank();
    }
    return;
  }

  if (currentMode == STOP_WATCH) {
    driver::display(stopwatchDisplayValue(stopwatchState, millis()));
  } else {
    driver::display(currentValue);
  }
}

void HandlePendingButtonEvents() {
  
  if (yellowButtonLongPress && currentMode != CHANGE_MODE) {
    yellowButtonLongPress = false;
    EnterChangeMode();
  }
  else
  {
    switch (currentMode) 
    {    
      case CHANGE_MODE:
        if (greenButtonShortPress) {
          selectedModeNumber = clampModeNumber(selectedModeNumber + 1);
        } else if (redButtonShortPress) {
          selectedModeNumber = clampModeNumber(selectedModeNumber - 1);
        } else if (yellowButtonShortPress) {
          ExitChangeMode();
        }
        break;

      case COUNTING:
        if (greenButtonShortPress) {
          CountUp();
        } else if (redButtonShortPress) {
          CountDown();
        } else if (yellowButtonShortPress) {
          ResetToZero();
        }
        break;

      case STOP_WATCH:
        if (greenButtonShortPress) {
          ToggleStopwatch();
        } else if (redButtonShortPress) {
          StopStopwatch();
        } else if (yellowButtonShortPress) {
          ResetToZero();
        }
        break;
    }
  }

  // Reset the button press flags after handling them
    greenButtonShortPress = false;    
    yellowButtonShortPress = false;
    redButtonShortPress = false;
    greenButtonLongPress = false;
    yellowButtonLongPress = false;
    redButtonLongPress = false;



  if (yellowButtonShortPress) {
    yellowButtonShortPress = false;

    if (currentMode == CHANGE_MODE) {
      currentMode = modeForNumber(selectedModeNumber);
      if (currentMode == STOP_WATCH) {
        stopwatchReset(stopwatchState);
      } else {
        currentValue = 0;
      }
      yellowButtonLongPress = false;
      return;
    }
  }

  if (yellowButtonLongPress) {
    yellowButtonLongPress = false;

    if (currentMode == CHANGE_MODE) {
      selectedModeNumber = clampModeNumber(selectedModeNumber - 1);
    } else if (currentMode == COUNTING) {
      CountDown();
    } else {
      StopStopwatch();
    }

    EnterChangeMode();
  } else {
    ResetToZero();
  }
}


