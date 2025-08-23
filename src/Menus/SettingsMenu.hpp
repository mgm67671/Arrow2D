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

        /**
         * @brief Handles input events for the settings menu and updates output parameters accordingly.
         *
         * Processes the given SDL_Event to manage menu state and update settings such as window size,
         * fullscreen, and borderless mode. Modifies the referenced parameters based on user interactions.
         *
         * @param event Reference to the SDL_Event to be handled.
         * @param openMenu Reference to a boolean indicating whether the menu should remain open.
         * @param outWidth Reference to an integer to receive the updated window width.
         * @param outHeight Reference to an integer to receive the updated window height.
         * @param outFullscreen Reference to a boolean to receive the updated fullscreen state.
         * @param outBorderless Reference to a boolean to receive the updated borderless window state.
         */
        void HandleEvents(SDL_Event& event, bool& openMenu, int& outWidth, int& outHeight, bool& outFullscreen, bool& outBorderless);
       
        /**
         * @brief Renders the settings menu interface.
         *
         * This function is responsible for drawing the settings menu on the screen.
         * It should be called every frame when the settings menu is active.
         */
        void Render();

        /** 
         * @brief Checks if the settings menu is currently active.
         * @return true if the menu is active; false otherwise.
         */
        bool IsActive() const { return active; }

        /**
         * @brief Sets the size of the object.
         * 
         * Updates the width and height properties with the specified values.
         * 
         * @param width The new width to set.
         * @param height The new height to set.
         */
        void SetSize(int width, int height) { this->width = width; this->height = height; }

        /**
         * @brief Sets the active state of the settings menu.
         * @param state The new active state to set.
         */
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
