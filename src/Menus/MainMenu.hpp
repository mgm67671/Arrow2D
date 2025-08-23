#ifndef MAINMENU_HPP
#define MAINMENU_HPP

#include <vector>
#include <string>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "Renderer.hpp"

/**
 * @class MainMenu
 * @brief Handles the main menu UI and logic.
 */
class MainMenu 
{
    public:
        enum MenuOption 
        {
            NEW_GAME,
            LOAD_GAME,
            SETTINGS,
            EXIT_GAME,
            OPTION_COUNT
        };

    MainMenu(Renderer& renderer, int width, int height);
    ~MainMenu();

        /**
         * @brief Handles input events for the menu.
         */
        void HandleEvents(SDL_Event& event, bool& running, bool& startGame, bool& loadGame, bool& openSettings);

        /**
         * @brief Renders the main menu.
         */
        void Render();

        /**
         * @brief Returns true if the menu is active.
         */
        bool IsActive() const { return active; }

        /**
         * @brief Sets the menu active or inactive.
         */
        void SetActive(bool state) { active = state; }
        
        /**
         * @brief Sets the size of the menu.
         * 
         * Updates the width and height of the menu to the specified values.
         * 
         * @param width The new width of the menu.
         * @param height The new height of the menu.
         */
        void SetSize(int width, int height) { this->width = width; this->height = height; }

    private:
        Renderer& renderer;
        int width;
        int height;
        int selectedOption;
        bool active;
        std::vector<std::string> options;
        TTF_Font* font = nullptr;
};

#endif // MAINMENU_HPP
