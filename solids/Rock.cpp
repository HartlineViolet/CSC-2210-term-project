#include "Rock.h"
#include "../Simulation.h"

Rock::Rock(int x, int y)
    : Solid(x, y, {100, 100, 100, 255}) {}
