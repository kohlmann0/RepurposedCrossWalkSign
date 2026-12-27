#pragma once

namespace driver {
    void display(int currentValue);
    void displayBlank();
    void setup();
    void loop();
}

extern bool greenButtonShortPress;
extern bool yellowButtonShortPress;
extern bool redButtonShortPress;

extern bool greenButtonLongPress;
extern bool yellowButtonLongPress;
extern bool redButtonLongPress;

extern bool greenButtonCurrentlyHolding;
extern bool yellowButtonCurrentlyHolding;
extern bool redButtonCurrentlyHolding;
