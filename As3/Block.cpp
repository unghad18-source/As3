#include "Block.h"

void Block::Draw() const {
    if (!IsActive()) return;
    DrawRectangleRec(bounds, BROWN);
    DrawRectangleLinesEx(bounds, 2.0f, DARKBROWN);
}

void Block::Reset() {
    SetActive(true);
}

void Block::OnHit() {
    SetActive(false);
}