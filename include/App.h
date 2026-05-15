#ifndef APP_H
#define APP_H

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "Game.h"
#include <string>

enum AppState {
    STOP,
    MENU,
    WIN,
    LOOSE,
    GAME
};

class App {
    public:
        App();
        ~App();
        void Start();
        void StopGame(int score, AppState state);
    private:
        void AppLoop();
        void Input();
        void Render();
        void StartGame();
        void ShowMenu();
        void ShowWinScreen();
        void ShowLooseScreen();

        AppState _state;
        Game* _game = nullptr;
        SDL_Window* _window;
        SDL_Renderer* _renderer;
        SDL_Texture* _menuTexture;
        SDL_Texture* _winScreenTexture;
        SDL_Texture* _looseScreenTexture;
        TTF_TextEngine* _textEngine;
        TTF_Font* _font;
        int _score;
        int _bufferValue;
        int* _chaningValue;
        int _boardHeight;
        int _boardWidth;
};

#endif