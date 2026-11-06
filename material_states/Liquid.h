#ifndef CSC_2210_TERM_PROJECT_LIQUID_H
#define CSC_2210_TERM_PROJECT_LIQUID_H
#include "../Simulation.h"


class Liquid : public Pixel {
public:
    Liquid(int x, int y, SDL_Color c);
    void update(Simulation& simulation) override;
};


#endif //CSC_2210_TERM_PROJECT_LIQUID_H
