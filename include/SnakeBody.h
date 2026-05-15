#ifndef SNAKEBODY_H
#define SNAKEBODY_H

#include "Tile.h"

class SnakeBody: public Tile {
    public:
        SnakeBody(size_t x, size_t y);
        ~SnakeBody();
        TileType Type() const override;
        void SetType(TileType type) override;
        BoardStatus Update(Direction direction, Board& board, size_t coord[2]) override;
        void PrepareToUpdate() override;
        void Move(Board& board, size_t x, size_t y, bool isGrowing);
    private:
        SnakeBody* _nextBody;
        TileType _type;
        size_t _x;
        size_t _y;
};

#endif