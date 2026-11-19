//
// Created by hartlinee on 11/19/2026.
//

#ifndef CSC_2210_TERM_PROJECT_STEAM_H
#define CSC_2210_TERM_PROJECT_STEAM_H
#include "../material_states/Gas.h"


class Steam : public Gas{
public:
    Steam(int x, int y);
    void tempInteraction(Simulation& simulation) override;
};


#endif //CSC_2210_TERM_PROJECT_STEAM_H
