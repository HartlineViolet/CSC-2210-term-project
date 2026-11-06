#include "Steel.h"

constexpr int COLOR_OFFSET = 3;

Steel::Steel(int x, int y) : ImmovableMaterial(x, y,
{static_cast<Uint8>(80+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(80+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(90+random(-COLOR_OFFSET,COLOR_OFFSET))}) {}