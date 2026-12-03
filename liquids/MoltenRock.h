#ifndef CSC_2210_TERM_PROJECT_MOLTENROCK_H
#define CSC_2210_TERM_PROJECT_MOLTENROCK_H
#include "../material_states/Liquid.h"


class MoltenRock : public Liquid {
protected:
    float temp_ = 650.f;
public:
    MoltenRock(int x, int y);
    //void tempInteraction(Simulation& simulation) override;
};


#endif //CSC_2210_TERM_PROJECT_MOLTENROCK_H
