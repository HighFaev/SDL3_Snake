#include "SnakeHead.h"
#include "Board.h"

SnakeHead::SnakeHead() :
    _type(SNAKE_HEAD),
    _nextBody(nullptr)
{
}

SnakeHead::~SnakeHead() {

}

TileType SnakeHead::Type() const{
    return _type;
}

void SnakeHead::SetType(TileType type) {
    //Cannt change snake head tile
    return;
}

void SnakeHead::PrepareToUpdate() {
    _updated = false;
}

BoardStatus SnakeHead::Update(Direction direction, Board& board, size_t coord[2]) {
    if(_updated)
        return NOTHING;
    
    _updated = true;
    const int moves[4][2] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};
    
    int new_pos[2] = {int(coord[0]) + moves[direction][0], int(coord[1]) + moves[direction][1]};
    
    
    if(new_pos[0] < 0) {
        new_pos[0] = board.Height() - 1;
    }
    if(new_pos[0] >= board.Height()) {
        new_pos[0] = 0;
    }
    if(new_pos[1] < 0) {
        new_pos[1] = board.Width() - 1;
    }
    if(new_pos[1] >= board.Width()) {
        new_pos[1] = 0;
    }

    bool hasApple = board.GetTile(new_pos[0], new_pos[1]).Type() == APPLE;
    
    if(board.GetTile(new_pos[0], new_pos[1]).Type() != APPLE &&
        board.GetTile(new_pos[0], new_pos[1]).Type() != GRASS) {
            return GAME_OVER;
    }

    board.RelocateToCoord(new_pos[0], new_pos[1], this, coord[0], coord[1]);
    board.InsertToCoord(coord[0], coord[1], board.GenerateTyle(GRASS));


    if(hasApple) {
        if(_nextBody != nullptr) {
            _nextBody->Move(board, coord[0], coord[1], true);
        } else {
            SnakeBody* newBody = new SnakeBody(coord[0], coord[1]);
            board.InsertToCoord(coord[0], coord[1], newBody);
            _nextBody = newBody;
        }
        return APPLE_EATEN;
    }
    else {
        if(_nextBody != nullptr) {
            _nextBody->Move(board, coord[0], coord[1], false);
        }
        return NOTHING;
    }
}