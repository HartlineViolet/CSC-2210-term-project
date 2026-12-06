#ifndef CSC_2210_TERM_PROJECT_MIMICGAS_H
#define CSC_2210_TERM_PROJECT_MIMICGAS_H
#include "../material_states/Gas.h"


class MimicGas : public Gas{
private:
    SDL_Color generateColor();
public:
    MimicGas(int x, int y);
    void materialInteraction(Simulation& simulation) override;
};


#endif //CSC_2210_TERM_PROJECT_MIMICGAS_H
