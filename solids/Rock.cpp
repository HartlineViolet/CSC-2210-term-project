#include "Rock.h"
#include "../Simulation.h"

constexpr int COLOR_OFFSET = 5;

Rock::Rock(int x, int y)
: Solid(x, y, {static_cast<Uint8>(100+random(-COLOR_OFFSET,COLOR_OFFSET)),
static_cast<Uint8>(100+random(-COLOR_OFFSET,COLOR_OFFSET)),
static_cast<Uint8>(100+random(-COLOR_OFFSET,COLOR_OFFSET))}) {setType("Rock");}