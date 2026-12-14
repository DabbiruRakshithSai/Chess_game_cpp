/*
 * Copyright (c) 2026 Dabbiru Rakshith Sai.
 * All rights reserved.
 */

#pragma once
#include "raylib.h"
#include "../engine/ChessBoard.h"

class ChessRenderer
{
private:
    Texture2D white_pieces[6];
    Texture2D black_pieces[6];
    int board_x = 80;
    int board_y = 80;
    int square = 80;

public:
    ChessRenderer();
    ~ChessRenderer();
    void draw(ChessBoard &game, int selected_row = -1, int selected_col = -1, bool board_flipped = false);
};