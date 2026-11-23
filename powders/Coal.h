#ifndef CSC_2210_TERM_PROJECT_COAL_H
#define CSC_2210_TERM_PROJECT_COAL_H
#include "../material_states/Powder.h"

constexpr int COLOR_OFFSET = 15;

class Coal : public Powder{
    SDL_Color baseColor_ = {static_cast<Uint8>(15+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(15+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(15+random(-COLOR_OFFSET,COLOR_OFFSET))};
    SDL_Color altColor_ = {static_cast<Uint8>(220+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(15+random(-COLOR_OFFSET,COLOR_OFFSET)),
    static_cast<Uint8>(15+random(-COLOR_OFFSET,COLOR_OFFSET))};
public:
    Coal(int x, int y);
    void tempInteraction(Simulation& simulation) override;
};


#endif //CSC_2210_TERM_PROJECT_COAL_H
