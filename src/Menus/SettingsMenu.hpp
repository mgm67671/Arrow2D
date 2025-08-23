#ifndef SETTINGSMENU_HPP
#define SETTINGSMENU_HPP

#include <vector>
#include <string>
#include <SDL3/SDL.h>
#include "Renderer.hpp"
#include <SDL3_ttf/SDL_ttf.h>

/**
 * @class SettingsMenu
 * @brief Handles the settings menu UI and logic.
 */
class SettingsMenu 
{
    public:
        enum SettingOption 
        {
            RESOLUTION,
            FULLSCREEN,
            BORDERLESS,
            APPLY,
            BACK,
            OPTION_COUNT
        };

        SettingsMenu(Renderer& renderer, int width, int height);
        ~SettingsMenu();

        void HandleEvents(SDL_Event& event, bool& openMenu, int& outWidth, int& outHeight, bool& outFullscreen, bool& outBorderless);
        void Render();
        bool IsActive() const { return active; }
                // Update menu size
                void SetSize(int width, int height) { this->width = width; this->height = height; }
        void SetActive(bool state) { active = state; }

    private:
        Renderer& renderer;
        int width;
        int height;
        int selectedOption;
        bool active;
        std::vector<std::string> options;
        std::vector<std::pair<int, int>> resolutions;
        int currentResolutionIdx;
        bool fullscreen;
        bool borderless;
        TTF_Font* font = nullptr;
};

#endif // SETTINGSMENU_HPP
