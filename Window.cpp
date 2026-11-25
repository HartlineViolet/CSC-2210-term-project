#include "Window.h"

Window::Window(int width, int height, int x, int y, SDL_Color color, int pixelSize) {
    width_ = width;
    height_ = height;
    x_ = x;
    y_ = y;
    color_ = color;
    pixelSize_ = pixelSize;
}

void Window::addIcon(Icon* icon) {
    icon->setPos(x_+xOffset, y_+yOffset);
    xOffset += icon->getWidth() + space;
    //yOffset += icon->getWidth() + space;
    icons_.push_back(icon);
}

void Window::addIcons(const std::vector<Icon*>& icons) {
    for (Icon* icon : icons) {
        addIcon(icon);
    }
}

void Window::draw(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(
                renderer,
                color_.r,
                color_.g,
                color_.b,
                color_.a
            );
    SDL_FRect rect = {
        static_cast<float>(x_),
        static_cast<float>(y_),
        static_cast<float>(width_),
        static_cast<float>(height_)};

    SDL_RenderFillRect(renderer, &rect);

    for (auto& icon : icons_) {
        icon->draw(renderer, pixelSize_, icon->borderColor());
    }


}