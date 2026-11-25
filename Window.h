#ifndef CSC_2210_TERM_PROJECT_WINDOW_H
#define CSC_2210_TERM_PROJECT_WINDOW_H
#include <vector>

#include "Icon.h"
#include "SDL3/SDL_pixels.h"

using namespace std;

class Window {
private:
    SDL_Color color_{0,0,0,255};
    int width_;
    int height_;
    int x_;
    int y_;
    vector<Icon*> icons_;
    int pixelSize_;
    int xOffset = 20;
    int yOffset = 20;
    int space = 20;
public:
    Window(int width, int height, int x, int y, SDL_Color color, int pixelSize);
    void addIcon(Icon* icon);
    void addIcons(const vector<Icon*>& icons);
    void draw(SDL_Renderer* renderer);
};


#endif //CSC_2210_TERM_PROJECT_WINDOW_H
