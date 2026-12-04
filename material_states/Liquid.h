#ifndef CSC_2210_TERM_PROJECT_LIQUID_H
#define CSC_2210_TERM_PROJECT_LIQUID_H
#include "../Simulation.h"


class Liquid : public Pixel {
protected:
    int dispersal_;
public:
    Liquid(int x, int y, SDL_Color c, int dispersal);
    void update(Simulation& simulation) override;
    string getState() const override;
};


#endif //CSC_2210_TERM_PROJECT_LIQUID_H
