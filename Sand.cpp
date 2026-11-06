#include "Sand.h"
#include "Simulation.h"

#include <iostream>
#include <ostream>

constexpr int COLOR_OFFSET = 15;

Sand::Sand(int x, int y) : Pixel(x, y) {
    SDL_Color color = {static_cast<Uint8>(237+random(-COLOR_OFFSET,COLOR_OFFSET)),
        static_cast<Uint8>(197+random(-COLOR_OFFSET,COLOR_OFFSET)),
        static_cast<Uint8>(109+random(-COLOR_OFFSET,COLOR_OFFSET))};
    setColor(color);
}

void Sand::update(Simulation& simulation) {
    int x = getX();
    int y = getY();

    //try to move down
    if (simulation.movePixel(*this, x, y + 1))
        return;

    //if that fails try diagonal movement
    int direction = (rand() % 2 == 0) ? -1 : 1;
    if (simulation.movePixel(*this, x + direction, y + 1))
        return;

    simulation.movePixel(*this, x - direction, y + 1);
}
