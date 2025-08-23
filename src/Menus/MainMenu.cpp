
#include "MainMenu.hpp"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <algorithm>
#include <iostream>


static const char* FONT_PATH = "assets/OpenSans-Regular.ttf";
static const int FONT_SIZE = 32;

MainMenu::MainMenu(Renderer& renderer, int width, int height)
	: renderer(renderer), width(width), height(height), selectedOption(0), active(true)
{
	options = {"New Game", "Load Game", "Settings", "Exit Game"};
	if (TTF_Init() == 0) 
    {
		std::cerr << "Failed to initialize SDL_ttf: " << SDL_GetError() << std::endl;
		font = nullptr;
	} 
    else 
    {
		font = TTF_OpenFont(FONT_PATH, FONT_SIZE);
		if (!font)
			std::cerr << "Failed to load font: " << FONT_PATH << " Error: " << SDL_GetError() << std::endl;
	}
}

MainMenu::~MainMenu() 
{
	if (font)
		TTF_CloseFont(font);
	TTF_Quit();
}

void MainMenu::HandleEvents(SDL_Event& event, bool& running, bool& startGame, bool& loadGame, bool& openSettings) 
{
	if (event.type == SDL_EVENT_KEY_DOWN) 
    {
		switch (event.key.key) 
        {
			case SDLK_UP:
				selectedOption = (selectedOption - 1 + options.size()) % options.size();
				break;
			case SDLK_DOWN:
				selectedOption = (selectedOption + 1) % options.size();
				break;
			case SDLK_RETURN:
			case SDLK_KP_ENTER:
				switch (selectedOption) 
                {
					case NEW_GAME:
						startGame = true;
						active = false;
						break;
					case LOAD_GAME:
						loadGame = true;
						active = false;
						break;
					case SETTINGS:
						openSettings = true;
						break;
					case EXIT_GAME:
						running = false;
						break;
				}
				break;
			default:
				break;
		}
	}
}

void MainMenu::Render() 
{
	SDL_Renderer* sdlRenderer = renderer.GetSDLRenderer();
	SDL_SetRenderDrawColor(sdlRenderer, 30, 30, 30, 255);
	SDL_RenderClear(sdlRenderer);

	int menuWidth = width / 3;
	int optionHeight = 60;
	int startY = (height - (optionHeight * options.size())) / 2;

	for (size_t i = 0; i < options.size(); ++i) 
	{
		SDL_FRect rect = 
        { 
            static_cast<float>(width / 2 - menuWidth / 2), 
            static_cast<float>(startY + (int)i * optionHeight), 
            static_cast<float>(menuWidth), 
            static_cast<float>(optionHeight - 10) 
        };
		if ((int)i == selectedOption) 
			SDL_SetRenderDrawColor(sdlRenderer, 70, 130, 180, 255); // Highlighted
		else
			SDL_SetRenderDrawColor(sdlRenderer, 50, 50, 50, 255);
		SDL_RenderFillRect(sdlRenderer, &rect);

		// Render text using SDL_ttf
		if (font) 
        {
			SDL_Color color = {255, 255, 255, 255};
			if ((int)i == selectedOption) color = {255, 255, 0, 255};
			SDL_Surface* textSurface = TTF_RenderText_Solid(font, options[i].c_str(), SDL_strlen(options[i].c_str()), color);
			if (textSurface) 
			{
				SDL_Texture* textTexture = SDL_CreateTextureFromSurface(sdlRenderer, textSurface);
				if (textTexture) 
				{
					int textW = textSurface->w;
					int textH = textSurface->h;
					SDL_FRect textRect = 
					{ 
						rect.x + (rect.w - textW) / 2, 
						rect.y + (rect.h - textH) / 2, 
						(float)textW, (float)textH 
					};
					SDL_RenderTexture(sdlRenderer, textTexture, nullptr, &textRect);
					SDL_DestroyTexture(textTexture);
				}
				SDL_DestroySurface(textSurface);
			}
		}
	}

	SDL_RenderPresent(sdlRenderer);
}
