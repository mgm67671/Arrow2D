#include <iostream>
#include "Renderer.hpp"
#include "InputManager.hpp"
#include "TextureManager.hpp"
#include "Engine.hpp"
#include "Scenes/TestScene.hpp"
#include "Menus/MainMenu.hpp"
#include "GameConfig.hpp"
#include "Menus/SettingsMenu.hpp"

Engine& Engine::Instance()
{
    static Engine instance;
    return instance;
}

bool Engine::Init(const char* title, int width, int height)
{
    this->title = WINDOW_TITLE;
    this->width = WINDOW_WIDTH;
    this->height = WINDOW_HEIGHT;

    // Use singleton subsystems
    renderer = &Renderer::Instance();
    inputManager = &InputManager::Instance();
    textureManager = &TextureManager::Instance();
        this->window = SDL_CreateWindow(WINDOW_TITLE, WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_FLAGS);
    if (!inputManager)
    {
        std::cerr << "Failed to initialize input manager subsystem." << std::endl;
        return false;
    }
    if (!textureManager)
    {
        std::cerr << "Failed to initialize texture manager subsystem." << std::endl;
        return false;
    }
    if (!window)
    {
        std::cerr << "Failed to create SDL_Window: " << SDL_GetError() << std::endl;
        return false;
    }
    if (!renderer->Init(window))
    {
        std::cerr << "Failed to initialize renderer." << std::endl;
        SDL_DestroyWindow(window);
        return false;
    }

    // Create main and settings menus
    mainMenu = new MainMenu(*renderer, WINDOW_WIDTH, WINDOW_HEIGHT);
    settingsMenu = new SettingsMenu(*renderer, WINDOW_WIDTH, WINDOW_HEIGHT);
    showMenu = true;
    showSettings = false;
    scene = nullptr;

    running = true;
    Run();
    SDL_DestroyWindow(window);
    return true;
}

void Engine::Clean()
{
    if (scene) delete scene;
    if (mainMenu) delete mainMenu;
    if (settingsMenu) delete settingsMenu;
}

void Engine::Run()
{
    Uint64 prevTicks = SDL_GetPerformanceCounter();
    const double freq = (double)SDL_GetPerformanceFrequency();
    bool startGame = false, loadGame = false, openSettings = false;
    int newWidth = WINDOW_WIDTH, newHeight = WINDOW_HEIGHT;
    bool newFullscreen = false, newBorderless = false;
    bool applySettings = false;
    while (running)
    {
        Uint64 currTicks = SDL_GetPerformanceCounter();
        double dt = (currTicks - prevTicks) / freq;
        prevTicks = currTicks;

        SDL_Event event;
        while (SDL_PollEvent(&event)) 
        {
            if (showSettings && settingsMenu)
                settingsMenu->HandleEvents(event, showSettings, newWidth, newHeight, newFullscreen, newBorderless);
            else if (showMenu && mainMenu)
                mainMenu->HandleEvents(event, running, startGame, loadGame, openSettings);
            else
                inputManager->Update();
            if (event.type == SDL_EVENT_QUIT) 
                running = false;
        }
        // Detect if settings were applied (change in newWidth/newHeight/newFullscreen/newBorderless)
        static int lastWidth = WINDOW_WIDTH, lastHeight = WINDOW_HEIGHT;
        static bool lastFullscreen = false, lastBorderless = false;
        if ((newWidth != lastWidth) || (newHeight != lastHeight) || (newFullscreen != lastFullscreen) || (newBorderless != lastBorderless)) 
        {
            // Recreate window with new settings
            Uint32 flags = 0;
            if (newFullscreen) flags |= SDL_WINDOW_FULLSCREEN;
            if (newBorderless) flags |= SDL_WINDOW_BORDERLESS;
                SDL_DestroyWindow(this->window);
                this->window = SDL_CreateWindow(WINDOW_TITLE, newWidth, newHeight, flags);
            renderer->Init(window);
            // Update engine state
            this->width = newWidth;
            this->height = newHeight;
            if (mainMenu) 
                mainMenu->SetSize(newWidth, newHeight);
            if (settingsMenu) 
                settingsMenu->SetSize(newWidth, newHeight);
            lastWidth = newWidth;
            lastHeight = newHeight;
            lastFullscreen = newFullscreen;
            lastBorderless = newBorderless;
        }

        if (showSettings && settingsMenu) 
            settingsMenu->Render();
        else if (showMenu && mainMenu)
        {
            mainMenu->Render();
            if (startGame) 
            {
                if (scene) 
                    delete scene;
                scene = new TestScene(*renderer, *textureManager, WINDOW_WIDTH, WINDOW_HEIGHT);
                showMenu = false;
                startGame = false;
            }
            if (openSettings) 
            {
                showSettings = true;
                openSettings = false;
            }
        } 
        else 
        {
            Update(dt);
            Render();
        }
        SDL_Delay(std::max(0, (int)(1000.0 / FPS_LIMIT - dt * 1000)));
    }
}

void Engine::Update(double dt)
{
    if (scene)
        scene->Update(static_cast<float>(dt));
}

void Engine::HandleEvents()
{
    inputManager->Update();
}

void Engine::Render()
{
    renderer->Clean();
    if (scene)
        scene->Render(*renderer);
    renderer->Present();
}

void Engine::SetRunning(bool state)
{
    running = state;
}