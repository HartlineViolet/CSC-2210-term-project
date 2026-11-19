#include "Steam.h"

constexpr int COLOR_OFFSET = 2;

Steam::Steam(int x, int y): Gas(x, y,
{static_cast<Uint8>(100+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(100+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(100+random(-COLOR_OFFSET,COLOR_OFFSET)),}, 14) {setType("Steam");};

