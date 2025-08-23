#include "SettingsMenu.hpp"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <algorithm>
#include <iostream>

static const char* FONT_PATH = "assets/OpenSans-Regular.ttf";
static const int FONT_SIZE = 32;

SettingsMenu::SettingsMenu(Renderer& renderer, int width, int height)
    : renderer(renderer), width(width), height(height), selectedOption(0), active(false), currentResolutionIdx(0), fullscreen(false), borderless(false)
{
    options = {"Resolution", "Fullscreen", "Borderless", "Apply", "Back"};
    resolutions = { {1280, 720}, {1440, 810}, {1920, 1080} };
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

SettingsMenu::~SettingsMenu() 
{
    if (font)
        TTF_CloseFont(font);
    TTF_Quit();
}

void SettingsMenu::HandleEvents(SDL_Event& event, bool& openMenu, int& outWidth, int& outHeight, bool& outFullscreen, bool& outBorderless) {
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
            case SDLK_LEFT:
                if (selectedOption == RESOLUTION)
                    currentResolutionIdx = (currentResolutionIdx - 1 + resolutions.size()) % resolutions.size();
                else if (selectedOption == FULLSCREEN)
                    fullscreen = !fullscreen;
                else if (selectedOption == BORDERLESS)
                    borderless = !borderless;
                break;
            case SDLK_RIGHT:
                if (selectedOption == RESOLUTION)
                    currentResolutionIdx = (currentResolutionIdx + 1) % resolutions.size();
                else if (selectedOption == FULLSCREEN)
                    fullscreen = !fullscreen;
                else if (selectedOption == BORDERLESS)
                    borderless = !borderless;
                break;
            case SDLK_RETURN:
            case SDLK_KP_ENTER:
                if (selectedOption == APPLY) 
                {
                    outWidth = resolutions[currentResolutionIdx].first;
                    outHeight = resolutions[currentResolutionIdx].second;
                    outFullscreen = fullscreen;
                    outBorderless = borderless;
                    openMenu = false;
                } 
                else if (selectedOption == BACK)
                    openMenu = false;
                break;
            default:
                break;
        }
    }
}

void SettingsMenu::Render() 
{
    SDL_Renderer* sdlRenderer = renderer.GetSDLRenderer();
    SDL_SetRenderDrawColor(sdlRenderer, 20, 20, 20, 255);
    SDL_RenderClear(sdlRenderer);

    int menuWidth = width / 2;
    int optionHeight = 60;
    int startY = (height - (optionHeight * options.size())) / 2;

    for (size_t i = 0; i < options.size(); ++i) 
    {
        SDL_FRect rect = { static_cast<float>(width / 2 - menuWidth / 2), static_cast<float>(startY + (int)i * optionHeight), static_cast<float>(menuWidth), static_cast<float>(optionHeight - 10) };
        if ((int)i == selectedOption)
            SDL_SetRenderDrawColor(sdlRenderer, 100, 180, 100, 255);
        else
            SDL_SetRenderDrawColor(sdlRenderer, 40, 40, 40, 255);
        SDL_RenderFillRect(sdlRenderer, &rect);

        // Render text
        if (font) 
        {
            std::string label = options[i];
            if (i == RESOLUTION)
                label += ": " + std::to_string(resolutions[currentResolutionIdx].first) + "x" + std::to_string(resolutions[currentResolutionIdx].second);
            else if (i == FULLSCREEN)
            {
                if (fullscreen)
                    label += ": On";
                else
                    label += ": Off";
            }
            else if (i == BORDERLESS)
            {
                if (borderless)
                    label += ": On";
                else
                    label += ": Off";
            }
            SDL_Color color = {255, 255, 255, 255};
            if ((int)i == selectedOption) 
                color = {255, 255, 0, 255};
			SDL_Surface* textSurface = TTF_RenderText_Solid(font, options[i].c_str(), SDL_strlen(options[i].c_str()), color);
            if (textSurface) 
            {
                SDL_Texture* textTexture = SDL_CreateTextureFromSurface(sdlRenderer, textSurface);
                if (textTexture) 
                {
                    int textW = textSurface->w;
                    int textH = textSurface->h;
                    SDL_FRect textRect = { rect.x + (rect.w - textW) / 2, rect.y + (rect.h - textH) / 2, (float)textW, (float)textH };
                    SDL_RenderTexture(sdlRenderer, textTexture, nullptr, &textRect);
                    SDL_DestroyTexture(textTexture);
                }
                SDL_DestroySurface(textSurface);
            }
        }
    }
    SDL_RenderPresent(sdlRenderer);
}
