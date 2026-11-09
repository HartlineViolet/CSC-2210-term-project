#include "Steel.h"

constexpr int COLOR_OFFSET = 3;

Steel::Steel(int x, int y) : ImmovableMaterial(x, y,
{static_cast<Uint8>(130+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(130+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(150+random(-COLOR_OFFSET,COLOR_OFFSET))}) {setType("Steel");}