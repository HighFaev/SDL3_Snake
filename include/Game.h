#ifndef GAME_H
#define GAME_H

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>
#include "Board.h"

class App;

class Game {
    public:
        Game(App* app, SDL_Window* window, SDL_Renderer* renderer, int height, int width);
        void GameLoop();
    private:
        void StartGame();
        void Tick();
        void Input();
        void Render();
        void Update();
        void RenderBoard(int offsetX, int offsetY); 

        //SDL_data
        SDL_Window* _window;
        SDL_Renderer* _renderer;
        Uint32 _lastTick = 0;
        bool _running;
        const bool* _keys;

        int _screenWidth;
        int _screenHeight;
        float _tyleHeight;

        //Game_data
        Board _board;
        Direction _playersDirection;
        bool _buttonPressed;
        int _speed;
        int _deltaSpeed;
        const int _maxSpeed = 750;
        const int _minSpeed = 250;
        Uint32 _lastTickUpdate = 0;
        int _score;

        //Pointer to app to return
        App* _app;


};

#endif