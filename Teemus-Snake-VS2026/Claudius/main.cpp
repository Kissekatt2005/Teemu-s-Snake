#include "SDL.h"
#include "RenderManager.h"
#include "ResourceManager.h"
#include "Game.h"
#include "Sprite.h"
#include "Transform.h"
#include "Image.h"
#include "window.h"
#include "Renderer.h"
#include <iostream>
#include <exception>

#undef main

// ResourceManager 

struct ResourceImpl
{
	ResourceImpl(SDL_Renderer* renderer) : renderer(renderer) {};
	std::vector<std::pair<std::string, SDL_Texture*>> textures;
	SDL_Renderer* renderer;
	SDL_Texture* GetTexture(unsigned int id)
	{
		if (id < textures.size())
			return textures[id].second;
		else
			return nullptr;
	}
};

bool ResourceManager::LoadImageFromFile(Image& image, const std::string &filePath)
{
	auto it = impl.textures.begin();
	unsigned int index = 0;
	while (it != impl.textures.end())
	{
		if ((*it).first == filePath)
		{
			image.id = index;
			return true;
		}
		it++;
		index++;
	}
	SDL_Surface* surface = SDL_LoadBMP(filePath.c_str());
	if (surface != nullptr)
	{
		SDL_Texture* texture = SDL_CreateTextureFromSurface(impl.renderer, surface);
		if (texture != nullptr)
		{
			impl.textures.push_back(std::pair<std::string, SDL_Texture*>(filePath, texture));
			image.id = static_cast<unsigned int>(impl.textures.size() - 1);
			image.width = surface->w;
			image.height = surface->h;
			return true;
		}
		else
		{
			const char* error = SDL_GetError();
			return false;
		}
	}
	else
	{
		const char* error = SDL_GetError();
		return false;
	}
	return false;
};

// RenderManager

struct RenderImpl
{
	SDL_Renderer* renderer;

};

void RenderManager::Render(const Sprite& sprite, const Transform& trans)
{
	spriteEntries.push_back({ sprite, trans });
}

void RenderManager::Render(const Rectangle& rect, const Color& color, const Transform& trans)
{
	rectEntries.push_back({ rect, color, trans });
}

void RenderManager::Clear()
{
	spriteEntries.clear();
	rectEntries.clear();
}

int main()
{
	if (SDL_Init(SDL_INIT_EVERYTHING) != 0)
	{
		std::cerr << "SDL initialization failed: "
			<< SDL_GetError() << '\n';
		return 1;
	}
	try {
		Window window("Base", 0, 0, 0, 0, SDL_WindowFlags::SDL_WINDOW_RESIZABLE);

		Renderer renderer(window, -1, SDL_RendererFlags::SDL_RENDERER_ACCELERATED);
		bool running = true;

		RenderManager renderManager;
		ResourceImpl resourceImpl(renderer.get_renderer());
		ResourceManager resourceManager(resourceImpl);
		Game game(resourceManager);

		int width = 500;
		int height = 500;
		std::string title = "";
		game.Enter(width, height, title);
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

			SDL_SetRenderDrawColor(renderer.get_renderer(), 0, 0, 0, 0);
			SDL_RenderClear(renderer.get_renderer());
			for (auto&& entry : renderManager.spriteEntries)
			{
				if (entry.sprite.image != nullptr)
				{
					SDL_Rect src{ entry.sprite.source.x, entry.sprite.source.y, entry.sprite.source.w, entry.sprite.source.h };
					SDL_Rect dst{ static_cast<int>(entry.trans.position.x),
								  static_cast<int>(entry.trans.position.y),
								  static_cast<int>(entry.sprite.image->width),
								  static_cast<int>(entry.sprite.image->height) };
					SDL_RenderCopy(renderer.get_renderer(), resourceImpl.GetTexture(entry.sprite.image->id), &src, &dst);
				}
				else
				{
					SDL_SetRenderDrawColor(renderer.get_renderer(), entry.sprite.color.r, entry.sprite.color.g, entry.sprite.color.b, entry.sprite.color.a);
					SDL_Rect rect{ static_cast<int>(entry.trans.position.x),
								   static_cast<int>(entry.trans.position.y),
								   entry.sprite.source.w,
								   entry.sprite.source.h };
					SDL_RenderDrawRect(renderer.get_renderer(), &rect);
				}
			}
			for (auto&& entry : renderManager.rectEntries)
			{
				SDL_SetRenderDrawColor(renderer.get_renderer(), entry.color.r, entry.color.g, entry.color.b, entry.color.a);
				SDL_Rect rect{ static_cast<int>(entry.trans.position.x),
							   static_cast<int>(entry.trans.position.y),
							   entry.rect.w,
							   entry.rect.h };
				//SDL_RenderDrawRect(renderer, &rect);	// <- If you want to draw the "outline" of the rectangle.
				SDL_RenderFillRect(renderer.get_renderer(), &rect);  // <- If you want to draw a "filled" rectangle. 
			}
			SDL_RenderPresent(renderer.get_renderer());
			renderManager.Clear();
			SDL_Delay(1000 / 20); //<- "Framerate".
		}
	}
	catch (const std::exception& error)
	{
		std::cerr << "Game failed: "
			<< error.what() << '\n';SDL_Quit();return 1;
	}
	SDL_Quit();
	return 0;
}
