/*
 * Copyright (c) 2026 Dabbiru Rakshith Sai.
 * All rights reserved.
 */

#include "King.h"
#include "ChessBoard.h"
#include <cstdlib>

King::King(string colour)
{
    if (colour == "white")
        symbol = "♚";
    else
        symbol = "♔";
    this->colour = colour;
    this->castle_flag = true;
}

void King::set_attacking_squares(ChessBoard &game)
{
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
    int row_moves[8] = {1, 0, 1, 0, 1, -1, -1, -1};
    int col_moves[8] = {0, 1, 1, -1, -1, -1, 0, 1};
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

void King::set_available_squares(ChessBoard &game)
{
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
    Piece *piece;
    string symbol = this->symbol;
    string colour = this->colour;
    int row_moves[8] = {1, 0, 1, 0, 1, -1, -1, -1};
    int col_moves[8] = {0, 1, 1, -1, -1, -1, 0, 1};
    for (int i = 0; i < 8; i++)
    {
        int nr = r + row_moves[i];
        int nc = c + col_moves[i];
        if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8)
        {
            Piece *opponent = game.TempBoard[nr][nc];
            if (opponent)
            {
                if (colour == "white" && opponent->colour == "black" && opponent->symbol != "♔")
                    available_squares[nr][nc] = true;
                if (colour == "black" && opponent->colour == "white" && opponent->symbol != "♚")
                    available_squares[nr][nc] = true;
            }
            else
                available_squares[nr][nc] = true;
        }
    }
    /*if (!this->castle_flag)
        return;
    string opponent_colour = (colour == "white") ? "black" : "white";
    int row = (colour == "white") ? 7 : 0;
    piece = game.TempBoard[row][0];
    if (piece && piece->castle_flag && !game.is_square_attacked(row, 4, opponent_colour))
    {
        if (!game.is_square_attacked(row, 2, opponent_colour) && !game.is_square_attacked(row, 3, opponent_colour) && !game.TempBoard[row][1] && !game.TempBoard[row][2] && !game.TempBoard[row][3])
            available_squares[row][2] = true;
    }
    piece = game.TempBoard[row][7];
    if (piece && piece->castle_flag && !game.is_square_attacked(row, 4, opponent_colour))
    {
        if (!game.is_square_attacked(row, 5, opponent_colour) && !game.is_square_attacked(row, 6, opponent_colour) && !game.TempBoard[row][5] && !game.TempBoard[row][6])
            available_squares[row][6] = true;
    }*/
}

bool King::is_valid_move(int r1, int c1, int r2, int c2, ChessBoard &game)
{
    set_available_squares(game);
    if (available_squares[r2][c2])
        return true;
    if (r1 != r2 || abs(c2 - c1) != 2 || !castle_flag)
        return false;
    string opponent = (colour == "white") ? "black" : "white";
    int row = (colour == "white") ? 7 : 0;
    if (r1 != row || c1 != 4 || r2 != row)
        return false;
    bool king_side = (c2 == 6);
    bool queen_side = (c2 == 2);
    if (!king_side && !queen_side)
        return false;
    int rook_col = king_side ? 7 : 0;
    Piece *rook = game.TempBoard[row][rook_col];
    if (rook == NULL || rook->colour != colour ||
        (rook->symbol != "♜" && rook->symbol != "♖") ||
        !rook->castle_flag)
        return false;
    int start = king_side ? 5 : 1;
    int end = king_side ? 6 : 3;
    for (int c = start; c <= end; c++)
        if (game.TempBoard[row][c] != NULL)
            return false;
    if (game.is_square_attacked(row, 4, opponent))
        return false;
    game.TempBoard[row][4] = NULL;
    game.TempBoard[row][king_side ? 5 : 3] = this;
    bool attacked = game.is_square_attacked(row, king_side ? 5 : 3, opponent);
    game.TempBoard[row][king_side ? 5 : 3] = NULL;
    game.TempBoard[row][4] = this;
    game.TempBoard[row][king_side ? 6 : 2] = this;
    attacked = attacked || game.is_square_attacked(row, king_side ? 6 : 2, opponent);
    game.TempBoard[row][king_side ? 6 : 2] = NULL;
    game.TempBoard[row][4] = this;
    return !attacked;
}
