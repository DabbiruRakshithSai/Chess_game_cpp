/*
 * Copyright (c) 2026 Dabbiru Rakshith Sai.
 * All rights reserved.
 */

#include "ChessRenderer.h"

ChessRenderer::ChessRenderer()
{
    white_pieces[0] = LoadTexture("assets/pieces/white/king.png");
    white_pieces[1] = LoadTexture("assets/pieces/white/queen.png");
    white_pieces[2] = LoadTexture("assets/pieces/white/rook.png");
    white_pieces[3] = LoadTexture("assets/pieces/white/bishop.png");
    white_pieces[4] = LoadTexture("assets/pieces/white/knight.png");
    white_pieces[5] = LoadTexture("assets/pieces/white/pawn.png");

    black_pieces[0] = LoadTexture("assets/pieces/black/king.png");
    black_pieces[1] = LoadTexture("assets/pieces/black/queen.png");
    black_pieces[2] = LoadTexture("assets/pieces/black/rook.png");
    black_pieces[3] = LoadTexture("assets/pieces/black/bishop.png");
    black_pieces[4] = LoadTexture("assets/pieces/black/knight.png");
    black_pieces[5] = LoadTexture("assets/pieces/black/pawn.png");
}

ChessRenderer::~ChessRenderer()
{
    for (int i = 0; i < 6; i++)
    {
        UnloadTexture(white_pieces[i]);
        UnloadTexture(black_pieces[i]);
    }
}

void ChessRenderer::draw(ChessBoard &game, int selected_row, int selected_col, bool board_flipped)
{
    for (int row = 0; row < 8; row++)
    {
        for (int col = 0; col < 8; col++)
        {
            int display_row = board_flipped ? 7 - row : row;
            int display_col = board_flipped ? 7 - col : col;

            Color colour = (display_row + display_col) % 2 == 0
                               ? Color{235, 236, 208, 255}
                               : Color{119, 149, 86, 255};

            DrawRectangle(
                board_x + display_col * square,
                board_y + display_row * square,
                square,
                square,
                colour);

            if (row == selected_row && col == selected_col)
            {
                DrawRectangle(
                    board_x + display_col * square,
                    board_y + display_row * square,
                    square,
                    square,
                    Fade(YELLOW, 0.45f));
            }

            if (selected_row != -1 && selected_col != -1 &&
                game.get_piece_color(selected_row, selected_col) == game.get_turn() &&
                game.is_available_square(selected_row, selected_col, row, col))
            {
                DrawRectangle(
                    board_x + display_col * square,
                    board_y + display_row * square,
                    square,
                    square,
                    Fade(Color{129, 182, 76, 255}, 0.75f));
            }

            string symbol = game.get_piece_symbol(row, col);
            int index = -1;
            bool white = false;

            if (symbol == "♚")
            {
                index = 0;
                white = true;
            }
            else if (symbol == "♛")
            {
                index = 1;
                white = true;
            }
            else if (symbol == "♜")
            {
                index = 2;
                white = true;
            }
            else if (symbol == "♝")
            {
                index = 3;
                white = true;
            }
            else if (symbol == "♞")
            {
                index = 4;
                white = true;
            }
            else if (symbol == "♟")
            {
                index = 5;
                white = true;
            }
            else if (symbol == "♔")
                index = 0;
            else if (symbol == "♕")
                index = 1;
            else if (symbol == "♖")
                index = 2;
            else if (symbol == "♗")
                index = 3;
            else if (symbol == "♘")
                index = 4;
            else if (symbol == "♙")
                index = 5;

            if (index != -1)
            {
                Texture2D piece = white ? white_pieces[index] : black_pieces[index];

                Rectangle source = {0, 0, (float)piece.width, (float)piece.height};
                Rectangle destination = {
                    (float)(board_x + display_col * square + 5),
                    (float)(board_y + display_row * square + 5),
                    70,
                    70};

                DrawTexturePro(piece, source, destination, {0, 0}, 0, WHITE);
            }
        }
    }
}
