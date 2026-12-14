/*
 * Copyright (c) 2026 Dabbiru Rakshith Sai.
 * All rights reserved.
 */

#pragma once
#include <string>
using namespace std;

class ChessBoard;

class Piece
{
public:
    string symbol;
    string colour;
    bool castle_flag;

protected:
    bool attacking_squares[8][8];
    bool available_squares[8][8];
    virtual bool is_valid_move(int r1, int c1, int r2, int c2, ChessBoard &game) = 0;
    virtual void set_attacking_squares(ChessBoard &game) = 0;
    virtual void set_available_squares(ChessBoard &game) = 0;
    virtual ~Piece() = default;
    friend class ChessBoard;
};
