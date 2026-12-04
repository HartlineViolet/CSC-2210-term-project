#include "Mimic.h"

constexpr int COLOR_OFFSET = 127;


Mimic::Mimic(int x, int y): Liquid(x, y,
{static_cast<Uint8>(128+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(128+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(128+random(-COLOR_OFFSET,COLOR_OFFSET)),}, 14) {
    setType("Mimic");
    setConductivity(0.9f);
    setMeltTemp(200.f);
    setMeltType("Steam");
}

void Mimic::materialInteraction(Simulation &simulation) {

}
