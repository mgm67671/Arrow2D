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
         * @brief Handles input events for the main menu.
         *
         * Processes the given SDL_Event and updates the provided flags based on user actions.
         *
         * @param event Reference to the SDL_Event to be handled.
         * @param running Reference to a boolean flag indicating if the application should keep running.
         * @param startGame Reference to a boolean flag that will be set to true if the user chooses to start a new game.
         * @param loadGame Reference to a boolean flag that will be set to true if the user chooses to load a game.
         * @param openSettings Reference to a boolean flag that will be set to true if the user chooses to open the settings menu.
         */
        void HandleEvents(SDL_Event& event, bool& running, bool& startGame, bool& loadGame, bool& openSettings);

        /**
         * @brief Renders the main menu interface.
         *
         * This function is responsible for drawing all visual elements of the main menu
         * onto the screen. It should be called every frame while the main menu is active.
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
