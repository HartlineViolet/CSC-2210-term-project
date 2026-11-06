#ifndef CSC_2210_TERM_PROJECT_ROCK_H
#define CSC_2210_TERM_PROJECT_ROCK_H

#include "Pixel.h"


class Rock : public Pixel {
public:
    Rock(int x, int y);
    void update(Simulation& simulation) override;
};


#endif //CSC_2210_TERM_PROJECT_ROCK_H
