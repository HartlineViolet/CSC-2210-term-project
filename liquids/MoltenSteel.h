#ifndef CSC_2210_TERM_PROJECT_MOLTENSTEEL_H
#define CSC_2210_TERM_PROJECT_MOLTENSTEEL_H

#include "../material_states/Liquid.h"


class MoltenSteel : public Liquid{
    public:
    MoltenSteel(int x, int y);
    //void tempInteraction(Simulation& simulation) override;
};


#endif //CSC_2210_TERM_PROJECT_MOLTENSTEEL_H
