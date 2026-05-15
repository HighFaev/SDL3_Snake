#include "Game.h"
#include "App.h"
#include <vector>

Game::Game(App* app, SDL_Window* window, SDL_Renderer* renderer, int height, int width):
    _window(window),
    _renderer(renderer),
    _app(app)
{
    _keys = SDL_GetKeyboardState(nullptr);

    int screenWidth, screenHeight;
    SDL_GetRenderOutputSize(_renderer, &screenWidth, &screenHeight);

    _tyleHeight = std::min(float(screenHeight) / height, std::min(float(screenWidth) / width, 50.0f));

    SDL_SetRenderLogicalPresentation(_renderer, (_tyleHeight + 1) * width, (_tyleHeight + 1) * height, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    if(_renderer == nullptr) {
        SDL_Log("Failed getting renderer!");
    }

    //Setup Game data
    _board = std::move(Board(height, width));
    _playersDirection = UP;
    _running = true;
    _buttonPressed = false;
    _score = 0;
    _speed = _maxSpeed;
    _deltaSpeed = (_maxSpeed - _minSpeed) / (height * width);
}

void Game::StartGame() {
    _board.InsertToFreeTyle(SNAKE_HEAD);
    _board.InsertToFreeTyle(APPLE);
}

void Game::Input() {
    SDL_Event event;
    while(SDL_PollEvent(&event)) {
        if(_keys[SDL_SCANCODE_Q] || event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) {
            SDL_Log("QUIT");
            _running = false;
            _app->StopGame(_score, STOP);
        }
        else if(event.type == SDL_EVENT_KEY_DOWN) {
            _buttonPressed = true;
            switch (event.key.scancode) {
                case SDL_SCANCODE_W:
                case SDL_SCANCODE_UP:
                    _playersDirection = UP;
                    break;
                case SDL_SCANCODE_D:
                case SDL_SCANCODE_RIGHT:
                    _playersDirection = RIGHT;
                    break;
                case SDL_SCANCODE_S:
                case SDL_SCANCODE_DOWN:
                    _playersDirection = DOWN;
                    break;
                case SDL_SCANCODE_A:
                case SDL_SCANCODE_LEFT:
                    _playersDirection = LEFT;
                    break;
                default:
                    break;
            }
        }
    }
}

void Game::RenderBoard(int offsetX, int offsetY) {
    for(size_t x = 0; x < _board.Height(); x++) {
        for(size_t y = 0; y < _board.Width(); y++) {
            switch (_board.GetTile(x, y).Type())
            {
                default:
                case NONE:
                    SDL_SetRenderDrawColor(_renderer, 0, 0, 0, 255);
                    break;
                case GRASS:
                    SDL_SetRenderDrawColor(_renderer, 181, 230, 29, 255);
                    break;
                case APPLE:
                    SDL_SetRenderDrawColor(_renderer, 241, 78, 86, 255);
                    break;
                case SNAKE_HEAD:
                    SDL_SetRenderDrawColor(_renderer, 221, 198, 87, 255);
                    break;
                case SNAKE_BODY:
                    SDL_SetRenderDrawColor(_renderer, 233, 218, 148, 255);
                    break;
            }
            SDL_FRect tileRect {
                .x = static_cast<float>(offsetX + (_tyleHeight + 1) * x),
                .y = static_cast<float>(offsetY + (_tyleHeight + 1) * y),
                .w = _tyleHeight,
                .h = _tyleHeight
            };
            SDL_RenderFillRect(_renderer, &tileRect);
        }
    }
}

void Game::Render() {
    //clear screen
    SDL_SetRenderDrawColor(_renderer, 153, 217, 234, 255);
    SDL_RenderClear(_renderer);

    //draw Board
    Game::RenderBoard(0, 0);

    //draw TTU
    SDL_SetRenderDrawColor(_renderer, 255, 0, 0, 255);
    // SDL_RenderDebugTextFormat(_renderer, 0, 0, "TTU: %d", SDL_GetTicks() - _lastTick);
    // SDL_RenderDebugTextFormat(_renderer, 0, 10, "Score: %d", _score);
    //show
    SDL_RenderPresent(_renderer);
}

void Game::Update() {
    if(SDL_GetTicks() - _lastTickUpdate < _speed && _buttonPressed == false)
        return;
    _lastTickUpdate = SDL_GetTicks();
    std::vector<BoardStatus> responce = _board.UpdateBoard(_playersDirection);
    for(BoardStatus status : responce) {
        switch (status)
        {
        case APPLE_EATEN:
            _score++;
            if(_score == _board.Width() * _board.Height() - 1) {
                SDL_Log("You WON!");
                _running = false;
                _app->StopGame(_score, WIN);
            }
            else{
                _speed -= _deltaSpeed;
                _board.InsertToFreeTyle(APPLE);
            }
            break;
        case GAME_OVER:
            SDL_Log("Game over");
            _running = false;
            _app->StopGame(_score, LOOSE);
            break;
        default:
            break;
        }
    }
}

void Game::GameLoop() {
    StartGame();
    while(_running) {
        Tick();
        _lastTick = SDL_GetTicks();
        _buttonPressed = false;
    }
}

void Game::Tick() {
    Input();
    Update();
    Render();
}