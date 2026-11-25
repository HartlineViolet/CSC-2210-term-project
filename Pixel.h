#ifndef CSC_2210_TERM_PROJECT_PIXEL_H
#define CSC_2210_TERM_PROJECT_PIXEL_H

#include <vector>
#include <SDL3/SDL.h>
#include <string>
//#include "Simulation.h"

class Simulation;

using namespace std;

class Pixel {
protected:
    SDL_Color color_;
    SDL_Color baseColor_;
    SDL_Color altColor_;
    int x_;
    int y_;
    int density_;
    float baseTemp_ = 100;
    float temp_ = 0;
    float conductivity_ = 0.5f;
    string type_;
    void setType(const string &type);

    const int GRAVITY = 100;
public:
    Pixel(int x, int y);
    Pixel(int x, int y, SDL_Color color);
    virtual ~Pixel() = default;
    SDL_Color getColor() const;
    void setColor(SDL_Color color);
    SDL_Color getBaseColor() const;
    int getX() const;
    int getY() const;
    void setPos(int x, int y);
    void describe() const;
    virtual void update(Simulation& simulation) = 0;
    virtual void tempInteraction(Simulation& simulation);
    string getType() const;
    float getTemp() const;
    void setTemp(float temp);
    float getConductivity() const;
    void setConductivity(float conductivity);

    int random(int a, int b); //helper for generating colors
};


#endif //CSC_2210_TERM_PROJECT_PIXEL_H
