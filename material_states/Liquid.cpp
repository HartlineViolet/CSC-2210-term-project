#include "Liquid.h"

Liquid::Liquid(int x, int y, SDL_Color c, int viscosity): Pixel(x, y, c) {
    viscosity_ = viscosity;
};

void Liquid::update(Simulation &simulation) {
    int x = getX();
    int y = getY();
    //try to move down
    if (simulation.movePixel(*this, x, y + 1))
        return;

    //if that fails try diagonal movement
    int direction = (rand() % 2 == 0) ? -1 : 1;
    if (viscosity_ >= 1) {
        viscosity_ = static_cast<int>(viscosity_);
        for (int i = 0; i < viscosity_; i++) {
            x = getX();
            y = getY();
            if (simulation.movePixel(*this, x + direction, y + 1))
                continue;
            else if (simulation.movePixel(*this, x - direction, y+1))
                continue;
            else if (simulation.movePixel(*this, x + direction*2, y + 1))
                continue;
            else if (simulation.movePixel(*this, x - direction*2, y+1))
                continue;
            else if (simulation.movePixel(*this, x + direction*3, y + 1))
                continue;
            else if (simulation.movePixel(*this, x - direction*3, y+1))
                continue;
            simulation.movePixel(*this, x - direction, y);
        }
    }else {
        bool move = (rand() % 2 == 0) ? true : false;
        if (move) {
            x = getX();
            y = getY();
            if (simulation.movePixel(*this, x + direction, y + 1)){}

            else if (simulation.movePixel(*this, x - direction, y+1)){}

            else if (simulation.movePixel(*this, x + direction*2, y + 1)){}

            else if (simulation.movePixel(*this, x - direction*2, y+1)){}

            else if (simulation.movePixel(*this, x + direction*3, y + 1)) {}
            else if (simulation.movePixel(*this, x - direction*3, y+1)){}

            simulation.movePixel(*this, x - direction, y);
        }
    }
}