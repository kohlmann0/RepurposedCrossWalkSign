#pragma once

enum Mode {  
  CHANGE_MODE = 0,
  COUNTING = 1,
  STOP_WATCH = 2
};

inline int modeNumberForMode(Mode mode) {
  switch (mode) {    
    case CHANGE_MODE: return 0;
    case COUNTING: return 1;
    case STOP_WATCH: return 2;
    default: return 1;
  }
}

inline int clampModeNumber(int number) {
  if (number < 0) {
    return 0;
  }
  if (number > 2) {
    return 2;
  }
  return number;
}

inline Mode modeForNumber(int number) {
  switch (clampModeNumber(number)) {
    case 0: return CHANGE_MODE;
    case 1: return COUNTING;
    case 2: return STOP_WATCH;
    default: return COUNTING;
  }
}

