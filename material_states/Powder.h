#ifndef CSC_2210_TERM_PROJECT_POWDER_H
#define CSC_2210_TERM_PROJECT_POWDER_H
#include "../Pixel.h"


class Powder : public Pixel{
protected:
    int dispersal_;
public:
    Powder(int x, int y, SDL_Color c, int dispersal);
    void update(Simulation& simulation) override;
    string getState() const override;
};


#endif //CSC_2210_TERM_PROJECT_POWDER_H
