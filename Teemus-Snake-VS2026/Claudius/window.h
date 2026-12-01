#pragma once
#include <stdexcept>
#include "SDL.h"

struct Window
{
	Window(const std::string& title,int x, int y, int w, int h, Uint32 flags ) {
		window = SDL_CreateWindow(title.c_str(), x, y, w, h, flags);
		if (window == nullptr)
		{
			throw std::runtime_error(SDL_GetError());
		}
	}
	Window(const Window&) = delete;
	Window operator=(const Window&) = delete;
	Window(Window&&) = delete;
	Window operator=(Window&&) = delete;
	~Window() {
		SDL_DestroyWindow(window);
	}
	constexpr SDL_Window* get_window() const noexcept { return window; };
private:
	SDL_Window* window = nullptr;
};
