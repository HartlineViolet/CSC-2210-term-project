#ifndef CSC_2210_TERM_PROJECT_SAND_H
#define CSC_2210_TERM_PROJECT_SAND_H
#include "../material_states/Powder.h"


class Sand : public Powder {
public:
     Sand(int x, int y);
     //void tempInteraction(Simulation& simulation) override;
};


#endif //CSC_2210_TERM_PROJECT_SAND_H
