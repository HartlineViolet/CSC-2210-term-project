#include "Sand.h"
#include "Simulation.h"

#include <iostream>
#include <ostream>

Sand::Sand(int x, int y) : Pixel(x, y) {
    SDL_Color color = {static_cast<Uint8>(237+random(-5,5)),
        static_cast<Uint8>(197+random(-5,5)),
        static_cast<Uint8>(109+random(-5,5))};
    setColor(color);
}

void Sand::update(Simulation& simulation) {
    cout<<"Sand::update"<<endl;
}
