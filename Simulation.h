#ifndef CSC_2210_TERM_PROJECT_SIMULATION_H
#define CSC_2210_TERM_PROJECT_SIMULATION_H

#include <vector>
#include <memory>

#include "Pixel.h"

using namespace std;

class Simulation {
private:
    int width_;
    int height_;
    vector<vector<unique_ptr<Pixel>>> grid_;
    int pixelSize_;
    int cursorRadius_ {1};
    vector<vector<int>> cursorPoints_;
    const float BORDER_SIZE {1.f};
    void addHelper(unique_ptr<Pixel> pixel, bool bipass);
    const float AIR_TEMP = 100.f;
    const float AIR_CONDUCTIVITY = 0.005f;
    float calculateHeatTransfer(Pixel& current, Pixel& neighbor);
public:
    const int SPEED {2};
    Simulation(int width, int height, int pixelSize);
    void setCursor(int radius);

    bool isEmpty(int x, int y) const;
    Pixel* getPixel(int x, int y) const;

    bool movePixel(Pixel& pixel, int newX, int newY);

    void addPixel(string type, int x, int y, bool bipass = false);

    void setPixel(unique_ptr<Pixel> pixel);
    void setPixel(string type, int x, int y);

    void update();
    float updateTemp(int x, int y);
    void setTemp(int x, int y, float temp);
    void setColor(int x, int y, SDL_Color c);

    void render(SDL_Renderer* renderer) const;
    void renderMouse(int x, int y, SDL_Renderer* renderer);
    void drawOutline(int x, int y, SDL_Renderer* renderer);
    void clickEvent(string type, int x, int y);

    void remove(Pixel& pixel);

    bool save(const string& filename) const;
    bool load(const string& filename);
};


#endif //CSC_2210_TERM_PROJECT_SIMULATION_H
