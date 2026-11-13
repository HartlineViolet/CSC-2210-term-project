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
    float temp_ = 0;
    float conductivity_ = 0.5;
    const float AIR_TEMP = 0;
    const float AIR_CONDUCTIVITY = 0.5;
    string type_;
    void setType(const string &type);

    const int GRAVITY = 100;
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
    //virtual void interact(Simulation& simulation);
    string getType() const;
    float getTemp() const;
    void setTemp(float temp);
    float getConductivity() const;

    int random(int a, int b); //helper for generating colors
};


#endif //CSC_2210_TERM_PROJECT_PIXEL_H
