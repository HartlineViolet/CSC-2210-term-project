#ifndef CSC_2210_TERM_PROJECT_WATER_H
#define CSC_2210_TERM_PROJECT_WATER_H

#include "../material_states/Liquid.h"



class Water : public Liquid{
public:
    Water(int x, int y);
    //void tempInteraction(Simulation& simulation) override;
};


#endif //CSC_2210_TERM_PROJECT_WATER_H
