#ifndef CSC_2210_TERM_PROJECT_GAS_H
#define CSC_2210_TERM_PROJECT_GAS_H
#include "../Simulation.h"


class Gas : public Pixel{
protected:
    int dispersal_;
public:
    Gas(int x, int y, SDL_Color c, int dispersal);
    void update(Simulation& simulation) override;
    string getState() const override;
};


#endif //CSC_2210_TERM_PROJECT_GAS_H
