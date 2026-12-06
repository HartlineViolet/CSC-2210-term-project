#include "Simulation.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <utility>

#include "gasses/MimicGas.h"
#include "gasses/Smoke.h"
#include "gasses/Steam.h"
#include "immovable_materials/Glass.h"
#include "immovable_materials/Steel.h"
#include "liquids/Honey.h"
#include "liquids/Mimic.h"
#include "liquids/MoltenCopper.h"
#include "liquids/MoltenGold.h"
#include "liquids/MoltenRock.h"
#include "liquids/MoltenSteel.h"
#include "liquids/Water.h"
#include "powders/Coal.h"
#include "powders/CopperPowder.h"
#include "powders/GoldPowder.h"
#include "powders/Sand.h"
#include "solids/Copper.h"
#include "solids/Gold.h"
#include "solids/Ice.h"
#include "solids/Rock.h"

const SDL_Color BACKGROUND_COLOR {40,40,40,255};

using namespace std;

Simulation::Simulation(int width, int height, int pixelSize)
    : width_{width},
      height_{height}, pixelSize_ {pixelSize} {

    grid_.resize(height_);

    for (auto& row : grid_) {
        row.resize(width_);
    }
}

void Simulation::setCursor(int radius) {
    cursorRadius_ = radius;
    cursorPoints_.resize(radius*2+1);
    for (auto& row : cursorPoints_) {
        row.resize(radius*2+1);
    }

    //clear the entire cursor grid, set to 0
    for (auto& row : cursorPoints_) {
        for (auto& i : row) {
            row[i] = 0;
        }
    }

    switch (radius) {
        case 0:
            cursorPoints_[0][0] = 1;
            break;
        case 1:
            cursorPoints_[0][1] = 1;
            cursorPoints_[1][0] = 1;
            cursorPoints_[1][1] = 1;
            cursorPoints_[1][2] = 1;
            cursorPoints_[2][1] = 1;
            break;
        case 2:
            cursorPoints_[0][2] = 1;

            cursorPoints_[1][1] = 1;
            cursorPoints_[1][2] = 1;
            cursorPoints_[1][3] = 1;

            cursorPoints_[2][0] = 1;
            cursorPoints_[2][1] = 1;
            cursorPoints_[2][2] = 1;
            cursorPoints_[2][3] = 1;
            cursorPoints_[2][4] = 1;

            cursorPoints_[3][1] = 1;
            cursorPoints_[3][2] = 1;
            cursorPoints_[3][3] = 1;

            cursorPoints_[4][2] = 1;
            break;
        case 3:
            cursorPoints_[0][2] = 1;
            cursorPoints_[0][3] = 1;
            cursorPoints_[0][4] = 1;

            cursorPoints_[1][1] = 1;
            cursorPoints_[1][2] = 1;
            cursorPoints_[1][3] = 1;
            cursorPoints_[1][4] = 1;
            cursorPoints_[1][5] = 1;

            cursorPoints_[2][0] = 1;
            cursorPoints_[2][1] = 1;
            cursorPoints_[2][2] = 1;
            cursorPoints_[2][3] = 1;
            cursorPoints_[2][4] = 1;
            cursorPoints_[2][5] = 1;
            cursorPoints_[2][6] = 1;

            cursorPoints_[3][0] = 1;
            cursorPoints_[3][1] = 1;
            cursorPoints_[3][2] = 1;
            cursorPoints_[3][3] = 1;
            cursorPoints_[3][4] = 1;
            cursorPoints_[3][5] = 1;
            cursorPoints_[3][6] = 1;

            cursorPoints_[4][0] = 1;
            cursorPoints_[4][1] = 1;
            cursorPoints_[4][2] = 1;
            cursorPoints_[4][3] = 1;
            cursorPoints_[4][4] = 1;
            cursorPoints_[4][5] = 1;
            cursorPoints_[4][6] = 1;

            cursorPoints_[5][1] = 1;
            cursorPoints_[5][2] = 1;
            cursorPoints_[5][3] = 1;
            cursorPoints_[5][4] = 1;
            cursorPoints_[5][5] = 1;

            cursorPoints_[6][2] = 1;
            cursorPoints_[6][3] = 1;
            cursorPoints_[6][4] = 1;
            break;
        default:
            for (auto& row : cursorPoints_) {
                for (int i = 0; i < row.size(); i++) {
                    row[i] = 1;
                }
            }
            break;
    }
}

bool Simulation::isEmpty(int x, int y) const {

    if (x < 0 || x >= width_ || y < 0 || y >= height_)
        return false;

    return grid_[y][x] == nullptr;
}


bool Simulation::movePixel(Pixel& pixel, int newX, int newY) {
    if (!isEmpty(newX, newY))
        return false;

    int oldX = pixel.getX();
    int oldY = pixel.getY();

    grid_[newY][newX] = std::move(grid_[oldY][oldX]);
    grid_[newY][newX]->setPos(newX, newY);

    return true;
}

/*
 * adds a pixel to the grid
 */
void Simulation::addPixel(string type, int x, int y, bool bipass) {
    if (type == "Sand") {
        addHelper(make_unique<Sand>(x, y), bipass);
    } else if (type == "Rock") {
        addHelper(make_unique<Rock>(x, y), bipass);
    } else if (type == "Water") {
        addHelper(make_unique<Water>(x, y), bipass);
    } else if (type == "Steel") {
        addHelper(make_unique<Steel>(x, y), bipass);
    } else if (type == "Honey") {
        addHelper(make_unique<Honey>(x, y), bipass);
    } else if (type == "Steam") {
        addHelper(make_unique<Steam>(x,y), bipass);
    } else if (type == "MoltenRock") {
        addHelper(make_unique<MoltenRock>(x,y), bipass);
    } else if (type == "MoltenSteel") {
        addHelper(make_unique<MoltenSteel>(x,y), bipass);
    } else if (type == "Coal") {
        addHelper(make_unique<Coal>(x,y), bipass);
    } else if (type == "Glass") {
        addHelper(make_unique<Glass>(x, y), bipass);
    } else if (type == "Smoke") {
        addHelper(make_unique<Smoke>(x, y), bipass);
    } else if (type == "Ice") {
        addHelper(make_unique<Ice>(x, y), bipass);
    } else if (type == "CopperPowder") {
        addHelper(make_unique<CopperPowder>(x, y), bipass);
    } else if (type == "Copper") {
        addHelper(make_unique<Copper>(x, y), bipass);
    } else if (type == "MoltenCopper") {
        addHelper(make_unique<MoltenCopper>(x, y), bipass);
    } else if (type == "GoldPowder") {
        addHelper(make_unique<GoldPowder>(x, y), bipass);
    } else if (type == "MoltenGold") {
        addHelper(make_unique<MoltenGold>(x, y), bipass);
    } else if (type == "Gold") {
        addHelper(make_unique<Gold>(x, y), bipass);
    } else if (type == "Mimic") {
        addHelper(make_unique<Mimic>(x, y), bipass);
    } else if (type == "MimicGas") {
        addHelper(make_unique<MimicGas>(x, y), bipass);
    }
}

void Simulation::addHelper(unique_ptr<Pixel> pixel, bool bipass) {
    int x = pixel->getX();
    int y = pixel->getY();
    if (isEmpty(x, y) || bipass) {
        grid_[y][x] = std::move(pixel);
    }
}

/*
 * set a pixel to the grid
 */
void Simulation::setPixel(std::unique_ptr<Pixel> pixel) {
    int x = pixel->getX();
    int y = pixel->getY();

    grid_[y][x] = std::move(pixel);
}

void Simulation::setPixel(string type, int x, int y) {
    //cout << type << endl;
    addPixel(std::move(type), x, y, true);
}

Pixel* Simulation::getPixel(int x, int y) const {
    if (x < 0 || y < 0 ||
        y >= grid_.size() ||
        x >= grid_[y].size()) {
        return nullptr;
    }

    return grid_[y][x].get();
}

void Simulation::setTemp(int x, int y, float temp) {
    grid_[y][x]->setTemp(temp);
}

float Simulation::updateTemp(int x, int y) {
    float currentTemp = grid_[y][x]->getTemp();
    float tempChange = 0.0f;

    constexpr float transferRate = 0.12f;

    // Left
    if (x > 0 && grid_[y][x-1]) {
        float neighborTemp = grid_[y][x-1]->getTemp();
        float conductivity = grid_[y][x-1]->getConductivity();

        tempChange += (neighborTemp - currentTemp) * conductivity * transferRate;
    } else {
        tempChange += (AIR_TEMP - currentTemp) * AIR_CONDUCTIVITY * transferRate;
    }

    // Right
    if (x < width_ - 1 && grid_[y][x+1]) {
        float neighborTemp = grid_[y][x+1]->getTemp();
        float conductivity = grid_[y][x+1]->getConductivity();

        tempChange += (neighborTemp - currentTemp) * conductivity * transferRate;
    }else {
        tempChange += (AIR_TEMP - currentTemp) * AIR_CONDUCTIVITY * transferRate;
    }

    // Top
    if (y > 0 && grid_[y-1][x]) {
        float neighborTemp = grid_[y-1][x]->getTemp();
        float conductivity = grid_[y-1][x]->getConductivity();

        tempChange += (neighborTemp - currentTemp) * conductivity * transferRate;
    } else {
        tempChange += (AIR_TEMP - currentTemp) * AIR_CONDUCTIVITY * transferRate;
    }

    // Bottom
    if (y < height_ - 1 && grid_[y+1][x]) {
        float neighborTemp = grid_[y+1][x]->getTemp();
        float conductivity = grid_[y+1][x]->getConductivity();

        tempChange += (neighborTemp - currentTemp) * conductivity * transferRate;
    } else {
        tempChange += (AIR_TEMP - currentTemp) * AIR_CONDUCTIVITY * transferRate;
    }

    return currentTemp + (tempChange*grid_[y][x]->getConductivity());
}

/*
 * simply calls update on every non-null pixel
 */
void Simulation::update() {
    for (int y = height_ - 1; y >= 0; y--) {
        for (int x = width_-1; x >= 0; x--) {
            if (grid_[y][x] != nullptr) {
                float temp = updateTemp(x, y);
                grid_[y][x]->setTemp(temp);
                grid_[y][x]->tempInteraction(*this);
                grid_[y][x]->materialInteraction(*this);
                //grid_[y][x]->setTemp(temp);
                grid_[y][x]->update(*this);
            }
        }
    }
}

void Simulation::render(SDL_Renderer* renderer) const {
    SDL_SetRenderDrawColor(renderer, BACKGROUND_COLOR.r, BACKGROUND_COLOR.g,
        BACKGROUND_COLOR.b, BACKGROUND_COLOR.a);
    SDL_RenderClear(renderer);

    for (const auto& row : grid_) {
        for (const auto& pixel : row) {

            if (pixel == nullptr)
                continue;

            SDL_Color color = pixel->getColor();

            SDL_SetRenderDrawColor(
                renderer,
                color.r,
                color.g,
                color.b,
                color.a
            );

            SDL_FRect rect = {
                static_cast<float>(pixel->getX() * pixelSize_),
                static_cast<float>(pixel->getY() * pixelSize_),
                static_cast<float>(pixelSize_),
                static_cast<float>(pixelSize_)
            };

            SDL_RenderFillRect(renderer, &rect);

        }
    }
}

bool Simulation::save(const string& filename) const{
    ofstream outfile;
    outfile.open(filename.c_str());
    if (outfile.is_open()) {
        for (int y = height_ - 1; y >= 0; y--) {
            for (int x = 0; x < width_; x++) {
                if (grid_[y][x] != nullptr) {
                    outfile << x << " " << y << " "
                    << grid_[y][x]->getType() << " "
                    << grid_[y][x]->getTemp() << " " << endl;
                }
            }
        }
        outfile.close();
        return true;
    }
    return false;

}

bool Simulation::load(const string& filename) {
    ifstream infile;
    infile.open(filename.c_str());
    if (infile.is_open()) {
        string line;
        while (getline(infile, line)) {
            int x = -1;
            int y = -1;
            string type;
            int temp = -1;

            istringstream iss(line);
            if (iss >> x >> y >> type >> temp) {
                addPixel(type, x, y);
                grid_[y][x]->setTemp(temp);
            }
        }
        infile.close();
        return true;
    }
    return false;
}

void Simulation::drawOutline(int x, int y, SDL_Renderer* renderer) {
    SDL_FRect left = {
        static_cast<float>(x * pixelSize_),
        static_cast<float>(y * pixelSize_),
        BORDER_SIZE,
        static_cast<float>(pixelSize_)
    };
    SDL_FRect right = {
        static_cast<float>(x * pixelSize_) + pixelSize_-BORDER_SIZE,
        static_cast<float>(y * pixelSize_),
        BORDER_SIZE,
        static_cast<float>(pixelSize_)
    };

    SDL_FRect top = {
        static_cast<float>(x * pixelSize_),
        static_cast<float>(y * pixelSize_),
        static_cast<float>(pixelSize_),
        BORDER_SIZE
    };
    SDL_FRect bot = {
        static_cast<float>(x * pixelSize_),
        static_cast<float>(y * pixelSize_)+ pixelSize_-BORDER_SIZE,
        static_cast<float>(pixelSize_),
        BORDER_SIZE
    };

    SDL_RenderFillRect(renderer, &left);
    SDL_RenderFillRect(renderer, &right);
    SDL_RenderFillRect(renderer, &top);
    SDL_RenderFillRect(renderer, &bot);
}

void Simulation::renderMouse(int x, int y, SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    int j = 0;
    for (auto& row : cursorPoints_) {
        for (int i = 0; i < row.size(); i++) {
            if (row[i] == 1) {
                drawOutline(x+j-cursorRadius_, y+i-cursorRadius_, renderer);
            }
        }
        j++;
    }
}

void Simulation::clickEvent(string type, int x, int y) {
    int j = 0;
    for (auto& row : cursorPoints_) {
        for (int i = 0; i < row.size(); i++) {
            if (row[i] == 1) {
                if (type != "HEAT" && type != "HEAT2" && type != "HEAT3" &&
                    type != "COLD" && type != "COLD2" && type != "COLD3") {
                    addPixel(type,x+j-cursorRadius_, y+i-cursorRadius_);
                } else {
                    int yNew = y+i-cursorRadius_;
                    int xNew = x+j-cursorRadius_;
                    if (yNew>0 && yNew<grid_.size() && xNew>0 && xNew<grid_[yNew].size()) {
                        if (grid_[yNew][xNew] != nullptr) {
                            float temp = grid_[yNew][xNew]->getTemp();
                            if (type == "HEAT") {
                                grid_[yNew][xNew]->setTemp(temp + 15);
                            } else if (type == "HEAT2") {
                                grid_[yNew][xNew]->setTemp(temp + 75);
                            } else if (type == "HEAT3") {
                                grid_[yNew][xNew]->setTemp(temp + 500);
                            } else if (type == "COLD") {
                                grid_[yNew][xNew]->setTemp(temp - 15);
                            } else if (type == "COLD2") {
                                grid_[yNew][xNew]->setTemp(temp - 75);
                            } else if (type == "COLD3") {
                                grid_[yNew][xNew]->setTemp(temp - 500);
                            }
                        }
                    }
                }
            }
        }
        j++;
    }
}

void Simulation::setColor(int x, int y, SDL_Color c) {
    grid_[y][x]->setColor(c);
}

// void Simulation::remove(Pixel& pixel) {
//     grid_[pixel.getY()][pixel.getX()] = nullptr;
// }