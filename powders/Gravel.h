#ifndef CSC_2210_TERM_PROJECT_GRAVEL_H
#define CSC_2210_TERM_PROJECT_GRAVEL_H
#include "../material_states/Powder.h"


class Gravel : public Powder {
public:
    Gravel(int x, int y);
    void tempInteraction(Simulation& simulation) override;
};


#endif //CSC_2210_TERM_PROJECT_GRAVEL_H
