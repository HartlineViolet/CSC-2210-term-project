#ifndef CSC_2210_TERM_PROJECT_SOLID_H
#define CSC_2210_TERM_PROJECT_SOLID_H

#include "../Pixel.h"


class Solid : public Pixel{
    public:
    Solid(int x, int y, SDL_Color c);
    void update(Simulation& simulation) override;
    string getState() const override;
};


#endif //CSC_2210_TERM_PROJECT_SOLID_H
