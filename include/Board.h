#ifndef BOARD_H
#define BOARD_H

#include "Tile.h"
#include "SnakeHead.h"

#include <cstdlib>
#include <vector>

class Board {
    public:
    Board();
    Board(size_t width, size_t height);
    Board(const Board& other) = delete;
    Board(Board&& other) = delete;
    void operator=(Board&& other);
    ~Board();

    size_t Width() const;
    size_t Height() const;
    const Tile& GetTile(size_t x, size_t y) const;
    void InsertToFreeTyle(TileType type);
    std::vector<BoardStatus> UpdateBoard(Direction direction);
    void InsertToCoord(size_t x, size_t y, Tile* tile);
    void RelocateToCoord(size_t x, size_t y, Tile* tile, size_t prevX, size_t prevY);
    Tile* GenerateTyle(TileType type);
    void Clear();

    private:
    Tile*** _tiles;
    size_t _width;
    size_t _height;
};

#endif