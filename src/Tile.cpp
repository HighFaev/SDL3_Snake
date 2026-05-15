#include "Tile.h"

Tile::Tile(TileType type) : _type(type) {
}

Tile::~Tile() {
}

void Tile::SetType(TileType type) {
    _type = type;
}

TileType Tile::Type() const {
    return _type;
}

void Tile::PrepareToUpdate() {

}

BoardStatus Tile::Update(Direction direction, Board& board, size_t coord[2]) {
    return NOTHING;
}