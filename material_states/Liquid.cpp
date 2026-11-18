#include "Liquid.h"

Liquid::Liquid(int x, int y, SDL_Color c, float viscosity, int dispersal): Pixel(x, y, c) {
    viscosity_ = viscosity;
    dispersal_ = dispersal;
};

void Liquid::update(Simulation &simulation) {
    int x = getX();
    int y = getY();
    int direction = (rand() % 2 == 0) ? -1 : 1;
    //try to move down
    for (int i {0}; i < simulation.SPEED; i++) {
        x = getX();
        y = getY();
        direction = (rand() % 2 == 0) ? -1 : 1;
        if (simulation.movePixel(*this, x, y + 1)) {
            bool move = rand() % dispersal_ == 0;
            if (move) {
                simulation.movePixel(*this, x + direction, y + 1);
            }
        } else {
            //if that fails try diagonal movement
            if (simulation.movePixel(*this, x + direction, y + 1)) {
                return;
            }else {
                simulation.movePixel(*this, x - direction, y);
            }
        }

    }
}