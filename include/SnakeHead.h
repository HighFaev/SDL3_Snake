#ifndef SNAKEHEAD_H
#define SNAKEHEAD_H

#include "Tile.h"
#include "SnakeBody.h"

class SnakeHead: public Tile {
    public:
        SnakeHead();
        ~SnakeHead();
        TileType Type() const override;
        void SetType(TileType type) override;
        BoardStatus Update(Direction direction, Board& board, size_t coord[2]) override;
        void PrepareToUpdate() override;
    private:
        TileType _type;
        bool _updated;
        SnakeBody* _nextBody;
};

#endif