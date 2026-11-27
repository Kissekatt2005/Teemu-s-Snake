#pragma once

#include "SDL.h"
#include "window.h"
#include <stdexcept>

class Renderer
{
public:
    Renderer(const Window& window, int index, Uint32 flags)
        : renderer(SDL_CreateRenderer(window.get_window(), index, flags))
    {
        if (renderer == nullptr)
        {
            throw std::runtime_error(SDL_GetError());
        }
    }
    ~Renderer()
    {
        SDL_DestroyRenderer(renderer);
    }
    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;
    Renderer(Renderer&&) = delete;
    Renderer& operator=(Renderer&&) = delete;

    SDL_Renderer* get_renderer() const noexcept {return renderer;}

private:
    SDL_Renderer* renderer = nullptr;
};
