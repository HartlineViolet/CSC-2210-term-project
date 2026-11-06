#ifndef CSC_2210_TERM_PROJECT_SAND_H
#define CSC_2210_TERM_PROJECT_SAND_H
#include "Pixel.h"


class Sand : virtual public Pixel {
public:
    explicit Sand(int x, int y);
    void update(Simulation& simulation) override;
};


#endif //CSC_2210_TERM_PROJECT_SAND_H
