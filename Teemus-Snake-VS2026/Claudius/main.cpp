#include "SDL.h"
#include "RenderManager.h"
#include "ResourceManager.h"
#include "Game.h"
#include "Transform.h"
#include "Image.h"
#include "window.h"
#include "Renderer.h"
#include <iostream>
#include <exception>
#include "Color.h"
#include "Rectangle.h"
#include <stdexcept>

#undef main


// RenderManager

class SDLContext
{
public:
	SDLContext(unsigned flags)
	{
		if (SDL_Init(flags) != 0)
		{			
			throw std::runtime_error(SDL_GetError()); 
		}
	}
	~SDLContext(){SDL_Quit();}

	SDLContext(const SDLContext&) = delete;
	SDLContext& operator=(const SDLContext&) = delete;
	SDLContext(SDLContext&&) = delete;
	SDLContext& operator=(SDLContext&&) = delete;
};

struct RenderImpl
{
	SDL_Renderer* renderer;

};


void RenderManager::Render(const Rectangle& rect, const Color& color, const Transform& trans)
{
	rectEntries.push_back({ rect, color, trans });
}

void RenderManager::Clear()
{
	rectEntries.clear();
}

void DrawFrame(SDL_Renderer* renderer, const RenderManager& renderManager)
{
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
	SDL_RenderClear(renderer);
	for (const auto& entry : renderManager.rectEntries)
	{
		SDL_SetRenderDrawColor(renderer, entry.color.r, entry.color.g, entry.color.b, entry.color.a);
		SDL_Rect rect{ static_cast<int>(entry.trans.position.x),
					   static_cast<int>(entry.trans.position.y),
					   entry.rect.w,
					   entry.rect.h };
		//SDL_RenderDrawRect(renderer, &rect);	// <- If you want to draw the "outline" of the rectangle.
		SDL_RenderFillRect(renderer, &rect);  // <- If you want to draw a "filled" rectangle. 
	}
	SDL_RenderPresent(renderer);
}

int main()
{
	try {
		SDLContext sdl(SDL_INIT_TIMER | SDL_INIT_EVENTS | SDL_INIT_VIDEO);
		Window window("Base", 0, 0, 0, 0, SDL_WindowFlags::SDL_WINDOW_RESIZABLE);

		Renderer renderer(window, -1, SDL_RendererFlags::SDL_RENDERER_ACCELERATED);
		bool running = true;

		RenderManager renderManager;
		Game game;

		int width = 500;
		int height = 500;
		std::string title = "";
		game.Enter(width, height, title); //TODO: two-step initialization. smell.
		SDL_SetWindowSize(window.get_window(), width, height);
		SDL_SetWindowTitle(window.get_window(), title.c_str());
		SDL_SetWindowPosition(window.get_window(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);

		float dt = 1.0f / 60.0f;
		while (running)
		{
			SDL_Event e;
			while (SDL_PollEvent(&e))
			{
				switch (e.type)
				{
				case SDL_QUIT: running = false; break;
				case SDL_KEYDOWN: game.OnKeyDown(e.key.keysym.sym); break;
				case SDL_KEYUP: game.OnKeyUp(e.key.keysym.sym); break;
				}
			}
			game.Update(dt);
			game.Render(renderManager);
			DrawFrame(renderer.get_renderer(), renderManager);
			renderManager.Clear();
			SDL_Delay(1000 / 20); //<- "Framerate".
		}
	}
	catch (const std::exception& error)
	{
		std::cerr << "Game failed: " //w'ere in c++26. consider std::print...
			<< error.what() << '\n';
		return 1;
	}
	return 0;
}
