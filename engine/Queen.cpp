/*
 * Copyright (c) 2026 Dabbiru Rakshith Sai.
 * All rights reserved.
 */

#include "Queen.h"
#include "ChessBoard.h"
#include <cstdlib>

Queen::Queen(string colour)
{
    if (colour == "white")
        symbol = "♛";
    else
        symbol = "♕";
    this->colour = colour;
    castle_flag = false;
}

bool Queen::is_valid_move(int r1, int c1, int r2, int c2, ChessBoard &game)
{
    set_available_squares(game);
    return available_squares[r2][c2];
}

void Queen::set_attacking_squares(ChessBoard &game)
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
    int row_moves_1[4] = {-1, -1, 1, 1};
    int col_moves_1[4] = {-1, 1, -1, 1};
    for (int i = 0; i < 4; i++)
    {
        int nr = r + row_moves_1[i];
        int nc = c + col_moves_1[i];
        while (nr >= 0 && nr < 8 && nc >= 0 && nc < 8)
        {
            Piece *opponent = game.TempBoard[nr][nc];
            if (opponent)
            {
                if (colour == "white" && opponent->colour == "black")
                {
                    attacking_squares[nr][nc] = true;
                    break;
                }
                if (colour == "black" && opponent->colour == "white")
                {
                    attacking_squares[nr][nc] = true;
                    break;
                }
                if (colour == "white" && opponent->colour == "white")
                    break;
                if (colour == "black" && opponent->colour == "black")
                    break;
            }
            nr += row_moves_1[i];
            nc += col_moves_1[i];
        }
    }
    int row_moves[4] = {-1, 1, 0, 0};
    int col_moves[4] = {0, 0, -1, 1};
    for (int i = 0; i < 4; i++)
    {
        int nr = r + row_moves[i];
        int nc = c + col_moves[i];
        while (nr >= 0 && nr < 8 && nc >= 0 && nc < 8)
        {
            Piece *opponent = game.TempBoard[nr][nc];
            if (opponent)
            {
                if (colour == "white" && opponent->colour == "black")
                {
                    attacking_squares[nr][nc] = true;
                    break;
                }
                if (colour == "black" && opponent->colour == "white")
                {
                    attacking_squares[nr][nc] = true;
                    break;
                }
                if (colour == "white" && opponent->colour == "white")
                    break;
                if (colour == "black" && opponent->colour == "black")
                    break;
            }
            nr += row_moves[i];
            nc += col_moves[i];
        }
    }
}

void Queen::set_available_squares(ChessBoard &game)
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
    string symbol = this->symbol;
    string colour = this->colour;
    int row_moves_1[4] = {-1, -1, 1, 1};
    int col_moves_1[4] = {-1, 1, -1, 1};
    for (int i = 0; i < 4; i++)
    {
        int nr = r + row_moves_1[i];
        int nc = c + col_moves_1[i];
        while (nr >= 0 && nr < 8 && nc >= 0 && nc < 8)
        {
            Piece *opponent = game.TempBoard[nr][nc];
            if (opponent)
            {
                if (colour == "white" && opponent->colour == "black")
                {
                    available_squares[nr][nc] = true;
                    break;
                }
                if (colour == "black" && opponent->colour == "white")
                {
                    available_squares[nr][nc] = true;
                    break;
                }
                if (colour == "white" && opponent->colour == "white")
                    break;
                if (colour == "black" && opponent->colour == "black")
                    break;
            }
            available_squares[nr][nc] = true;
            nr += row_moves_1[i];
            nc += col_moves_1[i];
        }
    }
    int row_moves[4] = {-1, 1, 0, 0};
    int col_moves[4] = {0, 0, -1, 1};
    for (int i = 0; i < 4; i++)
    {
        int nr = r + row_moves[i];
        int nc = c + col_moves[i];
        while (nr >= 0 && nr < 8 && nc >= 0 && nc < 8)
        {
            Piece *opponent = game.TempBoard[nr][nc];
            if (opponent)
            {
                if (colour == "white" && opponent->colour == "black")
                {
                    available_squares[nr][nc] = true;
                    break;
                }
                if (colour == "black" && opponent->colour == "white")
                {
                    available_squares[nr][nc] = true;
                    break;
                }
                if (colour == "white" && opponent->colour == "white")
                    break;
                if (colour == "black" && opponent->colour == "black")
                    break;
            }
            available_squares[nr][nc] = true;
            nr += row_moves[i];
            nc += col_moves[i];
        }
    }
}
