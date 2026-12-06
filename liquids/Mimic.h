#ifndef CSC_2210_TERM_PROJECT_MIMIC_H
#define CSC_2210_TERM_PROJECT_MIMIC_H

#include "../material_states/Liquid.h"

class Mimic : public Liquid {
private:
    SDL_Color generateColor();
public:
    Mimic(int x, int y);
    void materialInteraction(Simulation& simulation) override;
};


#endif //CSC_2210_TERM_PROJECT_MIMIC_H
