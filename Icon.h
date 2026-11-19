#ifndef CSC_2210_TERM_PROJECT_ICON_H
#define CSC_2210_TERM_PROJECT_ICON_H
#include <string>
#include <vector>

#include "SDL3/SDL_render.h"

using namespace std;

/*
 *I wanted to avoid mixels, so I created my own image renderer
 *an Icon is a black and white image read from a binary txt file
 */
class Icon {
    int width_;
    int height_;
    int x_;
    int y_;
    vector<vector<SDL_Color>> iconGrid_;

public:
    Icon(string filename);
    bool inBounds(int x, int y) const;
    void draw(SDL_Renderer* renderer, float pixelSize);
};


#endif //CSC_2210_TERM_PROJECT_ICON_H
