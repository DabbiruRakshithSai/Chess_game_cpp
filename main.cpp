/*
 * Copyright (c) 2026 Dabbiru Rakshith Sai.
 * All rights reserved.
 */

#include "engine/Chessboard.h"
#include "gui/ChessRenderer.h"
#include "raylib.h"
#include <cstdlib>
#include <sstream>
#include <vector>
using namespace std;

int main()
{
    system("chcp 65001 > nul");
    InitWindow(800, 830, "My Chess Game");
    SetTargetFPS(60);

    Font ui_font = LoadFontEx("C:/Windows/Fonts/arialbd.ttf", 32, NULL, 0);

    ChessBoard game;
    game.set_board();
    ChessRenderer renderer;

    int selected_row = -1;
    int selected_col = -1;
    int board_x = 80;
    int board_y = 80;
    int square = 80;

    bool board_flipped = false;
    bool auto_rotate = false;

    Rectangle rotate_button = {620, 20, 160, 40};
    Rectangle auto_rotate_button = {440, 20, 160, 40};

    Color button_green = {45, 83, 54, 255};
    Color button_hover = {62, 105, 66, 255};
    Color cream = {235, 236, 208, 255};
    Color border_green = {119, 149, 86, 255};

    Rectangle promotion_box = {220, 330, 360, 160};
    Rectangle queen_button = {240, 405, 75, 50};
    Rectangle rook_button = {325, 405, 75, 50};
    Rectangle bishop_button = {410, 405, 75, 50};
    Rectangle knight_button = {495, 405, 75, 50};

    while (!WindowShouldClose())
    {
        Vector2 mouse = GetMousePosition();

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            if (game.is_game_over())
            {
            }
            else if (game.is_promotion_pending())
            {
                if (CheckCollisionPointRec(mouse, queen_button))
                    game.complete_promotion("Queen");
                else if (CheckCollisionPointRec(mouse, rook_button))
                    game.complete_promotion("Rook");
                else if (CheckCollisionPointRec(mouse, bishop_button))
                    game.complete_promotion("Bishop");
                else if (CheckCollisionPointRec(mouse, knight_button))
                    game.complete_promotion("Knight");

                if (!game.is_promotion_pending())
                {
                    selected_row = -1;
                    selected_col = -1;

                    if (auto_rotate)
                        board_flipped = (game.get_turn() == "black");
                }
            }
            else if (CheckCollisionPointRec(mouse, rotate_button))
            {
                board_flipped = !board_flipped;
                selected_row = -1;
                selected_col = -1;
            }
            else if (CheckCollisionPointRec(mouse, auto_rotate_button))
            {
                auto_rotate = !auto_rotate;

                if (auto_rotate)
                    board_flipped = (game.get_turn() == "black");
            }
            else if (mouse.x >= board_x && mouse.x < board_x + 8 * square &&
                     mouse.y >= board_y && mouse.y < board_y + 8 * square)
            {
                int col = (mouse.x - board_x) / square;
                int row = (mouse.y - board_y) / square;

                if (board_flipped)
                {
                    row = 7 - row;
                    col = 7 - col;
                }

                if (selected_row == -1)
                {
                    selected_row = row;
                    selected_col = col;
                }
                else
                {
                    if (row != selected_row || col != selected_col)
                    {
                        game.move_piece(selected_row, selected_col, row, col);

                        if (auto_rotate && !game.is_promotion_pending())
                            board_flipped = (game.get_turn() == "black");
                    }

                    selected_row = -1;
                    selected_col = -1;
                }
            }
        }

        BeginDrawing();
        ClearBackground(cream);

        renderer.draw(game, selected_row, selected_col, board_flipped);

        DrawRectangleLinesEx(
            {(float)board_x, (float)board_y, (float)(8 * square), (float)(8 * square)},
            1.0f,
            BLACK);

        string message = game.get_message();

        if (!message.empty())
        {
            vector<string> lines;
            string word;
            string current_line;

            stringstream ss(message);

            while (ss >> word)
            {
                string test = current_line.empty() ? word : current_line + " " + word;

                if (MeasureTextEx(ui_font, test.c_str(), 24, 1).x > 600)
                {
                    lines.push_back(current_line);
                    current_line = word;
                }
                else
                {
                    current_line = test;
                }
            }

            if (!current_line.empty())
                lines.push_back(current_line);

            if (lines.size() > 2)
                lines.resize(2);

            float box_height = lines.size() == 1 ? 38 : 58;

            Rectangle message_box = {80, 800 - box_height - 10, 640, box_height};

            DrawRectangleRounded(message_box, 0.35f, 12, WHITE);

            DrawRectangleRoundedLinesEx(
                message_box,
                0.35f,
                12,
                2.5f,
                border_green);

            for (int i = 0; i < lines.size(); i++)
            {
                Vector2 text_size = MeasureTextEx(ui_font, lines[i].c_str(), 24, 1);

                DrawTextEx(
                    ui_font,
                    lines[i].c_str(),
                    {message_box.x + (message_box.width - text_size.x) / 2,
                     message_box.y + 5 + i * 23},
                    24,
                    1,
                    Color{45, 83, 54, 255});
            }
        }

        bool auto_hover = CheckCollisionPointRec(mouse, auto_rotate_button);
        bool rotate_hover = CheckCollisionPointRec(mouse, rotate_button);

        DrawRectangleRounded(
            auto_rotate_button,
            0.2f,
            8,
            auto_rotate ? (auto_hover ? button_hover : button_green) : DARKGRAY);

        DrawRectangleRoundedLinesEx(
            auto_rotate_button,
            0.2f,
            8,
            1.5f,
            border_green);

        const char *auto_text = auto_rotate ? "Auto Rotate: ON" : "Auto Rotate: OFF";
        Vector2 auto_size = MeasureTextEx(ui_font, auto_text, 16, 1);

        DrawTextEx(
            ui_font,
            auto_text,
            {auto_rotate_button.x + (auto_rotate_button.width - auto_size.x) / 2,
             auto_rotate_button.y + (auto_rotate_button.height - auto_size.y) / 2},
            16,
            1,
            cream);

        DrawRectangleRounded(
            rotate_button,
            0.2f,
            8,
            rotate_hover ? button_hover : button_green);

        DrawRectangleRoundedLinesEx(
            rotate_button,
            0.2f,
            8,
            1.5f,
            border_green);

        const char *rotate_text = "Rotate Board";
        Vector2 rotate_size = MeasureTextEx(ui_font, rotate_text, 18, 1);

        DrawTextEx(
            ui_font,
            rotate_text,
            {rotate_button.x + (rotate_button.width - rotate_size.x) / 2,
             rotate_button.y + (rotate_button.height - rotate_size.y) / 2},
            18,
            1,
            cream);

        if (game.is_promotion_pending())
        {
            DrawRectangle(0, 0, 800, 830, Fade(BLACK, 0.55f));

            DrawRectangleRounded(promotion_box, 0.12f, 10, WHITE);
            DrawRectangleRoundedLinesEx(promotion_box, 0.12f, 10, 3, border_green);

            const char *title = "PROMOTE YOUR PAWN";
            Vector2 title_size = MeasureTextEx(ui_font, title, 25, 1);

            DrawTextEx(ui_font, title,
                       {promotion_box.x + (promotion_box.width - title_size.x) / 2, 355},
                       25, 1, DARKGREEN);

            Rectangle buttons[4] = {
                queen_button, rook_button, bishop_button, knight_button};

            const char *labels[4] = {
                "QUEEN", "ROOK", "BISHOP", "KNIGHT"};

            for (int i = 0; i < 4; i++)
            {
                bool hover = CheckCollisionPointRec(mouse, buttons[i]);

                DrawRectangleRounded(buttons[i], 0.2f, 8,
                                     hover ? button_hover : button_green);

                DrawRectangleRoundedLinesEx(buttons[i], 0.2f, 8, 2, border_green);

                Vector2 size = MeasureTextEx(ui_font, labels[i], 13, 1);

                DrawTextEx(ui_font, labels[i],
                           {buttons[i].x + (buttons[i].width - size.x) / 2,
                            buttons[i].y + (buttons[i].height - size.y) / 2},
                           13, 1, WHITE);
            }
        }

        EndDrawing();
    }

    UnloadFont(ui_font);
    CloseWindow();
    return 0;
}
