#ifndef CSC_2210_TERM_PROJECT_LIQUID_H
#define CSC_2210_TERM_PROJECT_LIQUID_H
#include "../Simulation.h"


class Liquid : public Pixel {
protected:
    float viscosity_;
public:
    Liquid(int x, int y, SDL_Color c, int viscosity);
    void update(Simulation& simulation) override;
};


#endif //CSC_2210_TERM_PROJECT_LIQUID_H
