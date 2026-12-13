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
    int width_ = 0;
    int height_ = 0;
    int x_ = 0;
    int y_ = 0;
    vector<vector<SDL_Color>> iconGrid_;
    string type_;
    SDL_Color borderColor_ = {0,0,0,255};
public:
    Icon(string filename);
    Icon(string filename, string type);
    void initFile(string filename);
    bool inBounds(int x, int y) const;
    void draw(SDL_Renderer* renderer, float pixelSize);
    void draw(SDL_Renderer* renderer, float pixelSize, SDL_Color borderColor);
    void setPos(int x, int y);
    int getWidth() const;
    int getHeight() const;
    string type() const;
    SDL_Color borderColor() const;
    void setBorderColor(SDL_Color color);
};


#endif //CSC_2210_TERM_PROJECT_ICON_H
