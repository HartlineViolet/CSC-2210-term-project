#ifndef CSC_2210_TERM_PROJECT_LIQUID_H
#define CSC_2210_TERM_PROJECT_LIQUID_H
#include "../Simulation.h"


class Liquid : public Pixel {
protected:
    float viscosity_;
    int dispersal_;
public:
    Liquid(int x, int y, SDL_Color c, float viscosity, int dispersal);
    void update(Simulation& simulation) override;
};


#endif //CSC_2210_TERM_PROJECT_LIQUID_H
