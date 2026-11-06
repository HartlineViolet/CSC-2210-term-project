#include "Liquid.h"

Liquid::Liquid(int x, int y, SDL_Color c): Pixel(x, y, c) {};

void Liquid::update(Simulation &simulation) {
    int x = getX();
    int y = getY();

    //try to move down
    if (simulation.movePixel(*this, x, y + 1))
        return;

    //if that fails try diagonal movement
    int direction = (rand() % 2 == 0) ? -1 : 1;
    if (simulation.movePixel(*this, x + direction, y + 1))
        return;
    if (simulation.movePixel(*this, x - direction, y+1))
        return;
    simulation.movePixel(*this, x - direction, y);
}