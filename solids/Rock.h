#ifndef CSC_2210_TERM_PROJECT_ROCK_H
#define CSC_2210_TERM_PROJECT_ROCK_H

#include "../material_states/Solid.h"


class Rock : public Solid {
public:
    Rock(int x, int y);
    //void tempInteraction(Simulation& simulation) override;
};


#endif //CSC_2210_TERM_PROJECT_ROCK_H
