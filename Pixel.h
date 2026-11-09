#ifndef CSC_2210_TERM_PROJECT_PIXEL_H
#define CSC_2210_TERM_PROJECT_PIXEL_H

#include <vector>
#include <SDL3/SDL.h>
#include <string>

class Simulation;

using namespace std;

class Pixel {
protected:
    SDL_Color color_;
    int x_;
    int y_;
    int density_;
    int temp_ = 100;
    string type_;
    void setType(string type);
public:
    Pixel(int x, int y);
    Pixel(int x, int y, SDL_Color color);
    virtual ~Pixel() = default;
    SDL_Color getColor() const;
    void setColor(SDL_Color color);
    int getX() const;
    int getY() const;
    void setPos(int x, int y);
    void describe() const;
    virtual void update(Simulation& simulation) = 0;
    string getType() const;
    int getTemp() const;
    void setTemp(int temp);

    int random(int a, int b); //helper for generating colors
};


#endif //CSC_2210_TERM_PROJECT_PIXEL_H
