#ifndef CSC_2210_TERM_PROJECT_STEEL_H
#define CSC_2210_TERM_PROJECT_STEEL_H

#include "../material_states/ImmovableMaterial.h"


class Steel : public ImmovableMaterial {
    public:
    Steel(int x, int y);
    //void tempInteraction(Simulation& simulation) override;
};


#endif //CSC_2210_TERM_PROJECT_STEEL_H
