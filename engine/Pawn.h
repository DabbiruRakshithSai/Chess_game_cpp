/*
 * Copyright (c) 2026 Dabbiru Rakshith Sai.
 * All rights reserved.
 */

#pragma once
#include "Piece.h"

class Pawn : public Piece
{
public:
    Pawn(string colour);
    bool is_valid_move(int r1, int c1, int r2, int c2, ChessBoard &game);
    bool is_path_clear(int r1, int c1, int r2, int c2, ChessBoard &game);
    void set_attacking_squares(ChessBoard &game);
    void set_available_squares(ChessBoard &game);
    friend bool basic_validation(int r1, int c1, int r2, int c2, ChessBoard &game);
    friend class ChessBoard;
};
