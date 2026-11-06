#ifndef CSC_2210_TERM_PROJECT_POWDER_H
#define CSC_2210_TERM_PROJECT_POWDER_H
#include "../Pixel.h"


class Powder : public Pixel{
    public:
    Powder(int x, int y, SDL_Color c);
    void update(Simulation& simulation) override;
};


#endif //CSC_2210_TERM_PROJECT_POWDER_H
