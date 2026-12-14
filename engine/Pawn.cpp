/*
 * Copyright (c) 2026 Dabbiru Rakshith Sai.
 * All rights reserved.
 */

#include "Pawn.h"
#include "ChessBoard.h"
#include <cstdlib>

Pawn::Pawn(string colour)
{
    if (colour == "white")
        symbol = "♟";
    else
        symbol = "♙";
    this->colour = colour;
    castle_flag = false;
}

bool Pawn::is_valid_move(int r1, int c1, int r2, int c2, ChessBoard &game)
{
    set_attacking_squares(game);
    set_available_squares(game);
    return attacking_squares[r2][c2] || available_squares[r2][c2];
}

bool Pawn::is_path_clear(int r1, int c1, int r2, int c2, ChessBoard &game)
{
    if (abs(r1 - r2) == 2)
    {
        Piece *piece = game.TempBoard[(r1 + r2) / 2][c1];
        return !piece;
    }
    return true;
}

void Pawn::set_attacking_squares(ChessBoard &game)
{
    Piece *piece = NULL;
    int r, c, r1, r2, r3, c1, c2, c3;
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            this->attacking_squares[i][j] = false;
            if (game.TempBoard[i][j] == this)
            {
                r = i;
                c = j;
            }
        }
    }
    string symbol = this->symbol;
    string colour = this->colour;
    if (colour == "white")
    {
        r1 = r - 1;
        r2 = r - 1;
        c1 = c - 1;
        c2 = c + 1;
        if (r1 > -1 && c1 > -1 && r1 < 8 && c1 < 8 && game.TempBoard[r1][c1])
        {
            Piece *opponent = game.TempBoard[r1][c1];
            if (opponent->colour == "black")
                this->attacking_squares[r1][c1] = true;
        }
        if (r2 > -1 && c2 > -1 && r2 < 8 && c2 < 8 && game.TempBoard[r2][c2])
        {
            Piece *opponent = game.TempBoard[r2][c2];
            if (opponent->colour == "black")
                this->attacking_squares[r2][c2] = true;
        }
        if (game.enpassant_flag == 1 && r == game.enpassant_i && abs(c - game.enpassant_j) == 1)
        {
            r3 = game.enpassant_i - 1;
            c3 = game.enpassant_j;
            Piece *opponent = game.TempBoard[r3 + 1][c3];
            if (opponent && opponent->colour == "black")
                this->attacking_squares[r3][c3] = true;
        }
    }
    else
    {
        r1 = r + 1;
        r2 = r + 1;
        c1 = c - 1;
        c2 = c + 1;
        if (r1 > -1 && c1 > -1 && r1 < 8 && c1 < 8 && game.TempBoard[r1][c1])
        {
            Piece *opponent = game.TempBoard[r1][c1];
            if (opponent->colour == "white")
                this->attacking_squares[r1][c1] = true;
        }
        if (r2 > -1 && c2 > -1 && r2 < 8 && c2 < 8 && game.TempBoard[r2][c2])
        {
            Piece *opponent = game.TempBoard[r2][c2];
            if (opponent->colour == "white")
                this->attacking_squares[r2][c2] = true;
        }
        if (game.enpassant_flag == 1 && r == game.enpassant_i && abs(c - game.enpassant_j) == 1)
        {
            r3 = game.enpassant_i + 1;
            c3 = game.enpassant_j;
            Piece *opponent = game.TempBoard[r3 - 1][c3];
            if (opponent && opponent->colour == "white")
                this->attacking_squares[r3][c3] = true;
        }
    }
}

void Pawn::set_available_squares(ChessBoard &game)
{
    Piece *piece = NULL;
    int r, c, r1, r2, c1, c2;
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            this->available_squares[i][j] = false;
            if (game.TempBoard[i][j] == this)
            {
                r = i;
                c = j;
            }
        }
    }
    string symbol = this->symbol;
    string colour = this->colour;
    if (colour == "white")
    {
        r1 = r - 1;
        r2 = r - 2;
        c1 = c;
        c2 = c;
        if ((r1 > -1 && c1 > -1 && r1 < 8 && c1 < 8) && !game.TempBoard[r1][c1])
            this->available_squares[r1][c1] = true;
        if ((r2 > -1 && c2 > -1 && r2 < 8 && c2 < 8) && this->is_path_clear(r, c, r2, c2, game) && !game.TempBoard[r2][c2] && r == 6)
            this->available_squares[r2][c2] = true;
    }
    else
    {
        r1 = r + 1;
        r2 = r + 2;
        c1 = c;
        c2 = c;
        if ((r1 > -1 && c1 > -1 && r1 < 8 && c1 < 8) && !game.TempBoard[r1][c1])
            this->available_squares[r1][c1] = true;
        if ((r2 > -1 && c2 > -1 && r2 < 8 && c2 < 8) && this->is_path_clear(r, c, r2, c2, game) && !game.TempBoard[r2][c2] && r == 1)
            this->available_squares[r2][c2] = true;
    }
    set_attacking_squares(game);
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            if (attacking_squares[i][j])
                available_squares[i][j] = true;
        }
    }
}
