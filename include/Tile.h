#ifndef TILE_H
#define TILE_H

#include <cstdlib>
#include "BoardStatus.h"


enum TileType {
    NONE,
    GRASS,
    APPLE,
    SNAKE_HEAD,
    SNAKE_BODY
};

enum Direction {
    UP,
    RIGHT,
    DOWN,
    LEFT
};

class Board;

class Tile {
    public:
        Tile(TileType type = NONE);
        virtual ~Tile();
        virtual TileType Type() const;
        virtual BoardStatus Update(Direction direction, Board& board, size_t coord[2]);
        virtual void SetType(TileType type);
        virtual void PrepareToUpdate();
    private:
        TileType _type;
};

#endif