#ifndef CSC_2210_TERM_PROJECT_IMMOVABLEMATERIAL_H
#define CSC_2210_TERM_PROJECT_IMMOVABLEMATERIAL_H
#include "../Pixel.h"


class ImmovableMaterial : public Pixel{
    public:
    ImmovableMaterial(int x, int y, SDL_Color c);
    void update(Simulation& simulation) override;
    string getState() const override;
};


#endif //CSC_2210_TERM_PROJECT_IMMOVABLEMATERIAL_H
