#include "App.h"

App::App() : _boardHeight(3), _boardWidth(3), _state(STOP), _score(0){
    if(!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Failed SDL_VIDEO initializing!");
    }
    if(!TTF_Init()) {
        SDL_Log("Failed TTF init!");
    }

    SDL_CreateWindowAndRenderer("S_n_A_k_E", 400, 300, SDL_WINDOW_RESIZABLE, &_window, &_renderer);
    //SDL_SetRenderLogicalPresentation(_renderer, 1920, 1080, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    SDL_Surface* menuSurface = IMG_Load("assets/png/MainScreen.png");
    if(menuSurface == nullptr) {
        SDL_Log("cannt load menu.png!");
    }
    _menuTexture = SDL_CreateTextureFromSurface(_renderer, menuSurface);

    _font = TTF_OpenFont("./assets/fonts/ApplestormShadowRegular.ttf", 100.0f);
    if(_font == nullptr) {
        SDL_Log("Cannt load font!");
    }
    _textEngine = TTF_CreateSurfaceTextEngine();

    SDL_Surface* looseScreenSurface = IMG_Load("assets/png/LooseScreen.png");
    _looseScreenTexture = SDL_CreateTextureFromSurface(_renderer, looseScreenSurface);
    if(looseScreenSurface == nullptr) {
        SDL_Log("cannt load loose.png!");
    }

    SDL_Surface* winScreenSurface = IMG_Load("assets/png/WinScreen.png");
    _winScreenTexture = SDL_CreateTextureFromSurface(_renderer, winScreenSurface);
    if(winScreenSurface == nullptr) {
        SDL_Log("cannt load win.png!");
    }

    if(_menuTexture == nullptr || _looseScreenTexture == nullptr || _winScreenTexture == nullptr) {
        SDL_Log("ERROR WHILE LOADING PNG RESOURCES");
    }
}

App::~App() {
    if(_game != nullptr)
        delete _game;
}

void App::Start() {
    _state = MENU;
    AppLoop();
}

void App::Input() {
    SDL_Event event;
    int wInt, hInt;
    SDL_GetRenderOutputSize(_renderer, &wInt, &hInt);
    //SDL_Log("%d %d", w, h);
    float w = wInt;
    float h = hInt;
     
    SDL_FRect StartButton{w * 0.25f, h * 0.5f, w * 0.25f, h * 0.2f};
    SDL_FRect ChangeHeightButton{w * 0.6f, h * 0.7f, w * 0.25f, h * 0.1f};
    SDL_FRect ChangeWidthButton{w * 0.6f, h * 0.83f, w * 0.25f, h * 0.1f};
    SDL_FRect MenuButon{w * 0.8f, h * 0.8f, w * 0.2f, h * 0.2f};
    
    while(SDL_PollEvent(&event)) {
        if(event.type == SDL_EVENT_QUIT) {
            _state = STOP;
        }
        if(event.type == SDL_EVENT_TEXT_INPUT) {
            SDL_Log("%c", event.text.text[0]);
            if(std::isdigit(event.text.text[0])) {
                _bufferValue *= 10;
                _bufferValue += event.text.text[0] - '0';
            }
        }
        if(event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_RETURN) {
            SDL_StopTextInput(_window);
            if(_bufferValue > 0 && _chaningValue != nullptr)
                *_chaningValue = _bufferValue;
        }
        if(event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
            SDL_FPoint mouse{.x = event.button.x, .y = event.button.y};
            switch (_state)
            {
            case MENU:
                if(SDL_PointInRectFloat(&mouse, &StartButton)) {
                    StartGame();
                    return;
                }
                if(SDL_PointInRectFloat(&mouse, &ChangeHeightButton)) {
                    _bufferValue = 0;
                    SDL_StartTextInput(_window);
                    _chaningValue = &_boardHeight;
                    SDL_Log("CHANGE HEIGHT");
                }
                if(SDL_PointInRectFloat(&mouse, &ChangeWidthButton)) {
                    _bufferValue = 0;
                    SDL_StartTextInput(_window);
                    _chaningValue = &_boardWidth;
                    SDL_Log("CHANGE WIDTH");
                }
                break;
            case LOOSE:
            case WIN:
                _state = MENU;
                break;
            default:
                break;
            }
        }
    }
}

void App::Render() {
    SDL_SetRenderDrawColor(_renderer, 255, 255, 255, 255);
    SDL_RenderClear(_renderer);
    
    switch(_state) {
        default:
        case MENU:
            ShowMenu();
        break;
        case WIN:
            ShowWinScreen();
        break;
        case LOOSE:
            ShowLooseScreen();
        break;
    }

    SDL_RenderPresent(_renderer);
}

void App::AppLoop() {
    while(_state != STOP) {
        if(_state == GAME)
            continue;
        Input();
        Render();
    }
}

void App::ShowMenu() {
    int w, h;
    SDL_GetRenderOutputSize(_renderer, &w, &h);

    SDL_RenderTexture(_renderer, _menuTexture, nullptr, nullptr);

    SDL_Color color{255, 0, 0, 255};
    
    SDL_Surface* heightTextSurface = TTF_RenderText_Blended(_font, std::to_string(_boardHeight).c_str(), 0, SDL_Color{248, 171, 29, 255});
    SDL_Texture* heightTextTexture = SDL_CreateTextureFromSurface(_renderer, heightTextSurface);

    SDL_Surface* widthTextSurface = TTF_RenderText_Blended(_font, std::to_string(_boardWidth).c_str(), 0, SDL_Color{248, 171, 29, 255});
    SDL_Texture* widthTextTexture = SDL_CreateTextureFromSurface(_renderer, widthTextSurface);

    SDL_RenderTexture(_renderer, heightTextTexture, NULL, new SDL_FRect{w * 0.87f, h * 0.68f, std::to_string(_boardHeight).size() * w * 0.03f, h * 0.1f});
    SDL_RenderTexture(_renderer, widthTextTexture, NULL, new SDL_FRect{w * 0.87f, h * 0.83f, std::to_string(_boardWidth).size() * w * 0.03f, h * 0.1f});
    //SDL_RenderDebugTextFormat(_renderer, w * 0.88, h * 0.73, "%d", _boardHeight);
    //SDL_RenderDebugTextFormat(_renderer, w * 0.88, h * 0.88, "%d", _boardWidth);
}

void App::ShowWinScreen() {
    int w, h;
    SDL_GetRenderOutputSize(_renderer, &w, &h);

    SDL_RenderTexture(_renderer, _winScreenTexture, nullptr, nullptr);
    
    SDL_Surface* scoreTextSurface = TTF_RenderText_Solid(_font, std::to_string(_score).c_str(), 0, SDL_Color{248, 171, 29, 255});
    SDL_Texture* scoreTextTexture = SDL_CreateTextureFromSurface(_renderer, scoreTextSurface);

    SDL_RenderTexture(_renderer, scoreTextTexture, NULL, new SDL_FRect{w * 0.79f, h * 0.53f, std::to_string(_score).size() * w * 0.03f, h * 0.1f});
    //SDL_RenderDebugTextFormat(_renderer, w * 0.80, h * 0.57, "%d", _score);
}

void App::ShowLooseScreen() {
    int w, h;
    SDL_GetRenderOutputSize(_renderer, &w, &h);

    SDL_RenderTexture(_renderer, _looseScreenTexture, nullptr, nullptr);
    SDL_Surface* scoreTextSurface = TTF_RenderText_Solid(_font, std::to_string(_score).c_str(), 0, SDL_Color{248, 171, 29, 255});
    SDL_Texture* scoreTextTexture = SDL_CreateTextureFromSurface(_renderer, scoreTextSurface);

    SDL_RenderTexture(_renderer, scoreTextTexture, NULL, new SDL_FRect{w * 0.79f, h * 0.53f, std::to_string(_score).size() * w * 0.03f, h * 0.1f});
    //SDL_RenderDebugTextFormat(_renderer, w * 0.80, h * 0.57, "%d", _score);
}

void App::StartGame(){
    _state = GAME;
    _game = new Game(this, _window, _renderer, _boardHeight, _boardWidth);
    _game->GameLoop();
}

void App::StopGame(int score, AppState state){
    _state = state;
    _score = score;

    SDL_SetRenderLogicalPresentation(_renderer, 0, 0, SDL_LOGICAL_PRESENTATION_DISABLED);
}

