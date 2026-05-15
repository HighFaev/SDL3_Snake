#include "Board.h"

Board::Board(): _tiles(nullptr) {
}

Board::Board(size_t width, size_t height): _width(width), _height(height) {
    //Create 2D array of tiles
    _tiles = new Tile**[height];
    
    //Initialize board
    for(size_t x = 0; x < height; x++) {
        _tiles[x] = new Tile*[width];
        for(size_t y = 0; y < width; y++) {
            _tiles[x][y] = new Tile(GRASS);
        }
    }
}

void Board::operator=(Board&& other) {
    _width = other._width;
    _height = other._height;
    _tiles = other._tiles;
    other._tiles = nullptr;    
}

Board::~Board() {
    if(_tiles != nullptr) {
        for(size_t x = 0; x < _height; x++) {
            delete[] _tiles[x];
            for(size_t y = 0; y < _width; y++) {
                delete _tiles[x][y];
            }
        }
        delete[] _tiles;
    }
}

size_t Board::Width() const{
    return _width;
}

size_t Board::Height() const {
    return _height;
}

const Tile& Board::GetTile(size_t x, size_t y) const {
    return *_tiles[x][y];
}

std::vector<BoardStatus> Board::UpdateBoard(Direction direction) {
    for(size_t x = 0; x < _height; x++) {
        for(size_t y = 0; y < _width; y++) {
            _tiles[x][y]->PrepareToUpdate();
        }
    }

    std::vector<BoardStatus> responce;
    responce.reserve(sizeof(BoardStatus) * _width * _height);
    for(size_t x = 0; x < _height; x++) {
        for(size_t y = 0; y < _width; y++) {
            size_t coord[2] = {x, y};
            BoardStatus status = _tiles[x][y]->Update(direction, *this, coord);
            if(status != NOTHING)
                responce.push_back(status);
        }
    }
    return responce;
}

void Board::InsertToCoord(size_t x, size_t y, Tile* tile) {
    if(_tiles[x][y] != nullptr)
        delete _tiles[x][y];
    _tiles[x][y] = tile;
}

void Board::RelocateToCoord(size_t x, size_t y, Tile* tile, size_t prevX, size_t prevY) {
    _tiles[prevX][prevY] = nullptr;
    _tiles[x][y] = tile;
}

Tile* Board::GenerateTyle(TileType type) {
    Tile* tile;
    switch(type) {
        default:
        case NONE:
            tile = new Tile(NONE);
        break;
        case GRASS:
            tile = new Tile(GRASS);
        break;
        case APPLE:
            tile = new Tile(APPLE);
        break;
        case SNAKE_HEAD:
            tile = new SnakeHead();
        break;
    }
    return tile;
}

void Board::InsertToFreeTyle(TileType type) {
    //find free tile
    size_t x, y;
    do
    {
        x = rand() % _height;
        y = rand() % _width;
    } while (_tiles[x][y]->Type() != GRASS);
    
    //free old tile and insert new tile
    delete _tiles[x][y];
    _tiles[x][y] = GenerateTyle(type);
}

void Board::Clear() {
    for(size_t x = 0; x < _height; x++) {
        for(size_t y = 0; y < _width; y++) {
            InsertToCoord(x, y, new Tile(GRASS));
        }
    }
}