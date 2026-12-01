#pragma once
#include "SDL.h"
#include <stdexcept>

struct SDLI
{
	SDLI(Uint32 init)
	{
		if (SDL_Init(init) != 0)
		{
			throw std::runtime_error(SDL_GetError());
		}
	}
	~SDLI()noexcept
	{
		SDL_Quit();
	}

	SDLI(const SDLI&) = delete;
	SDLI& operator=(const SDLI&) = delete;
	SDLI(SDLI&&) = delete;
	SDLI& operator=(SDLI&&) = delete;
};