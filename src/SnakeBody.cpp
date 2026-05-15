#include "SnakeBody.h"
#include "Board.h"

SnakeBody::SnakeBody(size_t x, size_t y) :
    _x(x),
    _y(y),
    _type(SNAKE_BODY),
    _nextBody(nullptr)
{
}

SnakeBody::~SnakeBody() {

}

TileType SnakeBody::Type() const{
    return _type;
}

void SnakeBody::SetType(TileType type) {
    //Cannt change snake body tile
    return;
}

void SnakeBody::PrepareToUpdate() {
    // Do nothing
}

BoardStatus SnakeBody::Update(Direction direction, Board& board, size_t coord[2]) {
    // Do nothing
    return NOTHING;
}

void SnakeBody::Move(Board& board, size_t x, size_t y, bool isGrowing) {
    board.RelocateToCoord(x, y, this, _x, _y);
    
    if(_nextBody != nullptr) {
        _nextBody->Move(board, _x, _y, isGrowing);
    }
    else {
        board.InsertToCoord(_x, _y, board.GenerateTyle(GRASS));
        if(isGrowing) {
            SnakeBody* newBody = new SnakeBody(_x, _y);
            board.InsertToCoord(_x, _y, newBody);
            _nextBody = newBody;
        }
    }
    _x = x;
    _y = y;
}