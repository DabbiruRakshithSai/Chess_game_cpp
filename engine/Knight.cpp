/*
 * Copyright (c) 2026 Dabbiru Rakshith Sai.
 * All rights reserved.
 */

#include "Knight.h"
#include "ChessBoard.h"
#include <cstdlib>

Knight::Knight(string colour)
{
    if (colour == "white")
        symbol = "♞";
    else
        symbol = "♘";
    this->colour = colour;
    castle_flag = false;
}

bool Knight::is_valid_move(int r1, int c1, int r2, int c2, ChessBoard &game)
{
    set_available_squares(game);
    return available_squares[r2][c2];
}

void Knight::set_attacking_squares(ChessBoard &game)
{
    Piece *piece = NULL;
    int r, c;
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
    int row_moves[8] = {-2, -2, -1, -1, 1, 1, 2, 2};
    int col_moves[8] = {-1, 1, -2, 2, -2, 2, -1, 1};
    for (int i = 0; i < 8; i++)
    {
        int nr = r + row_moves[i];
        int nc = c + col_moves[i];
        if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8)
        {
            Piece *opponent = game.TempBoard[nr][nc];
            if (colour == "white" && opponent && opponent->colour == "black")
                attacking_squares[nr][nc] = true;
            if (colour == "black" && opponent && opponent->colour == "white")
                attacking_squares[nr][nc] = true;
        }
    }
}

void Knight::set_available_squares(ChessBoard &game)
{
    Piece *piece = NULL;
    int r, c;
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
    int row_moves[8] = {-2, -2, -1, -1, 1, 1, 2, 2};
    int col_moves[8] = {-1, 1, -2, 2, -2, 2, -1, 1};
    Piece *opponent;
    for (int i = 0; i < 8; i++)
    {
        int nr = r + row_moves[i];
        int nc = c + col_moves[i];
        if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8)
        {
            opponent = game.TempBoard[nr][nc];
            if (opponent)
            {
                if (colour == "white" && opponent->colour != "white")
                    available_squares[nr][nc] = true;
                if (colour == "black" && opponent->colour != "black")
                    available_squares[nr][nc] = true;
            }
            else
                available_squares[nr][nc] = true;
        }
    }
}
