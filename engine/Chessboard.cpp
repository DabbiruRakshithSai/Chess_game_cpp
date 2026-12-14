/*
 * Copyright (c) 2026 Dabbiru Rakshith Sai.
 * All rights reserved.
 */

#include "ChessBoard.h"
#include "Piece.h"
#include "Pawn.h"
#include "Knight.h"
#include "Bishop.h"
#include "Rook.h"
#include "King.h"
#include "Queen.h"
#include <iostream>
#include <cstdlib>

using namespace std;

string ChessBoard::get_turn()
{
    return turn;
}

int ChessBoard::get_fifty_move_rule_count()
{
    return fifty_move_rule_count;
}

ChessBoard::ChessBoard()
{
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
            PointerBoard[i][j] = NULL;
    }
    move_count = 0;
    full_move_count = 0;
    turn = "white";
    game_over = false;
    fifty_move_rule_count = 0;
    enpassant_i = -1;
    enpassant_j = -1;
    enpassant_flag = -1;
    player_1 = "None";
    player_2 = "none";
    promotion_pending = false;
    promotion_row = -1;
    promotion_col = -1;
    promotion_colour = "";
}

void ChessBoard::set_player_1(string name)
{
    player_1 = name;
}

void ChessBoard::set_player_2(string name)
{
    player_2 = name;
}

string ChessBoard::get_player_1()
{
    return player_1;
}

string ChessBoard::get_player_2()
{
    return player_2;
}

string ChessBoard::get_winner()
{
    return winner;
}

void ChessBoard::display_board()
{
    cout << "\nMove : " << full_move_count << "." << move_count % 2 << endl;
    cout << "\n     a    b    c    d    e    f    g    h\n";
    for (int i = 0; i < 8; i++)
    {
        cout << "  +----+----+----+----+----+----+----+----+\n";
        cout << 8 - i << " ";
        for (int j = 0; j < 8; j++)
        {
            cout << "| " << CharacterBoard[i][j] << "  ";
        }
        cout << "| " << 8 - i << "\n";
    }
    cout << "  +----+----+----+----+----+----+----+----+\n";
    cout << "     a    b    c    d    e    f    g    h\n";
}

bool ChessBoard::is_game_over()
{
    return game_over;
}

void ChessBoard::move_piece(int r1, int c1, int r2, int c2)
{
    if (promotion_pending || game_over)
        return;

    clear_message();

    if (!basic_validation(r1, c1, r2, c2, *this))
        return;

    Piece *piece = PointerBoard[r1][c1];
    string symbol = piece->symbol;

    set_TempBoard();

    if (!piece->is_valid_move(r1, c1, r2, c2, *this))
    {
        set_message("Invalid move. " + symbol + " can't move in the given manner");
        return;
    }

    if (symbol == "♙" || symbol == "♟" || PointerBoard[r2][c2] != NULL)
        fifty_move_rule_count = -1;

    if ((symbol == "♙" || symbol == "♟") &&
        PointerBoard[r2][c2] == NULL &&
        abs(r1 - r2) == 1 && abs(c1 - c2) == 1)
    {
        delete PointerBoard[r1][c2];
        PointerBoard[r1][c2] = NULL;
        CharacterBoard[r1][c2] = " ";
    }

    if ((symbol == "♙" || symbol == "♟") && abs(r2 - r1) == 2)
    {
        enpassant_flag = 2;
        enpassant_i = r2;
        enpassant_j = c2;
    }

    if (symbol == "♜" || symbol == "♖" || symbol == "♔" || symbol == "♚")
        piece->castle_flag = false;

    if ((symbol == "♚" || symbol == "♔") && abs(c2 - c1) == 2)
    {
        int row = r1;

        if (c2 == 6)
        {
            PointerBoard[row][5] = PointerBoard[row][7];
            PointerBoard[row][7] = NULL;
            CharacterBoard[row][5] = CharacterBoard[row][7];
            CharacterBoard[row][7] = " ";
        }
        else if (c2 == 2)
        {
            PointerBoard[row][3] = PointerBoard[row][0];
            PointerBoard[row][0] = NULL;
            CharacterBoard[row][3] = CharacterBoard[row][0];
            CharacterBoard[row][0] = " ";
        }
    }

    if (PointerBoard[r2][c2] != NULL)
        delete PointerBoard[r2][c2];

    PointerBoard[r2][c2] = piece;
    PointerBoard[r1][c1] = NULL;

    CharacterBoard[r2][c2] = symbol;
    CharacterBoard[r1][c1] = " ";

    if (symbol == "♙" && r2 == 7)
    {
        promotion_pending = true;
        promotion_row = r2;
        promotion_col = c2;
        promotion_colour = "black";
        set_message("Choose a piece to promote");
        return;
    }

    if (symbol == "♟" && r2 == 0)
    {
        promotion_pending = true;
        promotion_row = r2;
        promotion_col = c2;
        promotion_colour = "white";
        set_message("Choose a piece to promote");
        return;
    }

    finish_move();
}

void ChessBoard::set_board()
{
    for (int i = 0; i < 8; i++)
    {
        PointerBoard[6][i] = new Pawn("white");
        PointerBoard[1][i] = new Pawn("black");
    }

    PointerBoard[7][0] = new Rook("white");
    PointerBoard[7][7] = new Rook("white");
    PointerBoard[0][0] = new Rook("black");
    PointerBoard[0][7] = new Rook("black");

    PointerBoard[7][1] = new Knight("white");
    PointerBoard[7][6] = new Knight("white");
    PointerBoard[0][1] = new Knight("black");
    PointerBoard[0][6] = new Knight("black");

    PointerBoard[7][2] = new Bishop("white");
    PointerBoard[7][5] = new Bishop("white");
    PointerBoard[0][2] = new Bishop("black");
    PointerBoard[0][5] = new Bishop("black");

    PointerBoard[7][4] = new King("white");
    PointerBoard[7][3] = new Queen("white");
    PointerBoard[0][4] = new King("black");
    PointerBoard[0][3] = new Queen("black");

    string board[8][8] = {
        {"♖", "♘", "♗", "♕", "♔", "♗", "♘", "♖"},
        {"♙", "♙", "♙", "♙", "♙", "♙", "♙", "♙"},
        {" ", " ", " ", " ", " ", " ", " ", " "},
        {" ", " ", " ", " ", " ", " ", " ", " "},
        {" ", " ", " ", " ", " ", " ", " ", " "},
        {" ", " ", " ", " ", " ", " ", " ", " "},
        {"♟", "♟", "♟", "♟", "♟", "♟", "♟", "♟"},
        {"♜", "♞", "♝", "♛", "♚", "♝", "♞", "♜"}};
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            CharacterBoard[i][j] = board[i][j];
        }
    }
}

void ChessBoard::set_TempBoard(int r1, int c1, int r2, int c2)
{
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            TempBoard[i][j] = PointerBoard[i][j];
        }
    }
    if (r1 != -1)
    {
        string symbol = TempBoard[r1][c1]->symbol;
        if ((symbol == "♙" || symbol == "♟") && abs(r1 - r2) == 1 && abs(c1 - c2) == 1 && TempBoard[r2][c2] == NULL)
        {
            TempBoard[r1][c2] = NULL;
            return;
        }
        TempBoard[r2][c2] = TempBoard[r1][c1];
        TempBoard[r1][c1] = NULL;
    }
}

bool ChessBoard::is_square_attacked(int r1, int c1, string opponent_colour)
{
    Piece *target = TempBoard[r1][c1];
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            Piece *piece = TempBoard[i][j];
            if (piece == NULL)
                continue;
            if (piece->colour == opponent_colour)
            {
                if (piece->symbol == "♙" || piece->symbol == "♟")
                {
                    piece->set_attacking_squares(*this);
                    if (piece->attacking_squares[r1][c1] == true)
                        return true;
                }
                if ((piece->symbol == "♔" || piece->symbol == "♚") && (target->symbol == "♔" || target->symbol == "♚"))
                    continue;
                else
                {
                    piece->set_available_squares(*this);
                    if (piece->available_squares[r1][c1] == true)
                        return true;
                }
            }
        }
    }
    return false;
}

bool ChessBoard::is_check(string colour, int r1, int c1, int r2, int c2)
{
    set_TempBoard(r1, c1, r2, c2);
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            Piece *piece = TempBoard[i][j];
            if (piece == NULL)
                continue;
            if (colour == "white" && piece->symbol == "♚")
            {
                bool condition = is_square_attacked(i, j, "black");
                if (condition)
                    set_message("CHECK!!!\n");
                return condition;
            }
            if (colour == "black" && piece->symbol == "♔")
            {
                bool condition = is_square_attacked(i, j, "white");
                if (condition)
                    set_message("CHECK!!!\n");
                return condition;
            }
        }
    }
    return false;
}

bool ChessBoard::is_checkmate(string colour)
{
    set_TempBoard();
    if (!is_check(colour))
        return false;
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            Piece *piece = TempBoard[i][j];
            if (piece == NULL)
                continue;
            if ((piece->colour == "white" && colour == "white") || (colour == "black" && piece->colour == "black"))
            {
                piece->set_available_squares(*this);
                for (int k = 0; k < 8; k++)
                {
                    for (int l = 0; l < 8; l++)
                    {
                        if (piece->available_squares[k][l])
                        {
                            if (!is_check(colour, i, j, k, l))
                                return false;
                            set_TempBoard();
                        }
                    }
                }
            }
        }
    }
    winner = (colour == "white") ? player_2 : player_1;
    game_over = true;
    set_message("CHECKMATE!!!\n");
    return true;
}

bool ChessBoard::is_stalemate(string colour)
{
    set_TempBoard();
    if (is_check(colour))
        return false;
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            Piece *piece = TempBoard[i][j];
            if (piece == NULL)
                continue;
            if ((piece->colour == "white" && colour == "white") || (colour == "black" && piece->colour == "black"))
            {
                piece->set_available_squares(*this);
                for (int k = 0; k < 8; k++)
                {
                    for (int l = 0; l < 8; l++)
                    {
                        if (piece->available_squares[k][l])
                        {
                            if (!is_check(colour, i, j, k, l))
                                return false;
                            set_TempBoard();
                        }
                    }
                }
            }
        }
    }
    winner = "None";
    game_over = true;
    return true;
}

bool basic_validation(int r1, int c1, int r2, int c2, ChessBoard &game)
{
    if ((r1 == r2 && c1 == c2) || r1 > 7 || r2 > 7 || c1 > 7 || c2 > 7 || r1 < 0 || r2 < 0 || c1 < 0 || c2 < 0)
    {
        game.set_message("\nInvalid Input. Indexing error\n");
        return false;
    }
    if (game.CharacterBoard[r1][c1] == " ")
    {
        game.set_message("\nInvalid Input. Empty square\n");
        return false;
    }
    string colour = game.turn;
    string piece_colour = "black";
    string piece = game.CharacterBoard[r1][c1];
    if (piece == "♟" || piece == "♜" || piece == "♝" || piece == "♞" || piece == "♚" || piece == "♛")
        piece_colour = "white";
    if (piece_colour != colour)
    {
        game.set_message("\nInvalid Input. It's not your turn.\n");
        return false;
    }
    colour = (game.turn == "white") ? "white" : "black";
    if (game.is_check(colour, r1, c1, r2, c2))
    {
        game.set_message("\nInvalid Input. Leads to check\n");
        return false;
    }
    return true;
}

bool ChessBoard::is_available_square(int r1, int c1, int r2, int c2)
{
    if (r1 < 0 || r1 >= 8 || c1 < 0 || c1 >= 8 ||
        r2 < 0 || r2 >= 8 || c2 < 0 || c2 >= 8)
        return false;

    Piece *piece = PointerBoard[r1][c1];

    if (!piece)
        return false;

    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++)
            TempBoard[i][j] = PointerBoard[i][j];

    piece->set_available_squares(*this);

    return piece->available_squares[r2][c2];
}

string ChessBoard::get_piece_symbol(int row, int col)
{
    return CharacterBoard[row][col];
}

void ChessBoard::set_message(string message)
{
    ui_message = message;
}

string ChessBoard::get_message()
{
    return ui_message;
}

void ChessBoard::clear_message()
{
    ui_message = "";
}

string ChessBoard::get_piece_color(int row, int col)
{
    Piece *piece = PointerBoard[row][col];
    return piece->colour;
}

void ChessBoard::finish_move()
{
    move_count++;
    full_move_count = (move_count + 1) / 2;
    fifty_move_rule_count++;

    if (enpassant_flag == 2)
        enpassant_flag = 1;
    else
    {
        enpassant_flag = -1;
        enpassant_i = -1;
        enpassant_j = -1;
    }

    turn = (turn == "black") ? "white" : "black";

    if (is_checkmate(turn))
        return;

    if (is_check(turn))
        set_message("CHECK!!!");
    else
        clear_message();
}

bool ChessBoard::is_promotion_pending()
{
    return promotion_pending;
}

void ChessBoard::complete_promotion(string piece_type)
{
    if (!promotion_pending)
        return;

    Piece *old_piece = PointerBoard[promotion_row][promotion_col];
    delete old_piece;

    if (piece_type == "Queen")
    {
        PointerBoard[promotion_row][promotion_col] = new Queen(promotion_colour);
    }
    else if (piece_type == "Rook")
    {
        PointerBoard[promotion_row][promotion_col] = new Rook(promotion_colour);
    }
    else if (piece_type == "Bishop")
    {
        PointerBoard[promotion_row][promotion_col] = new Bishop(promotion_colour);
    }
    else if (piece_type == "Knight")
    {
        PointerBoard[promotion_row][promotion_col] = new Knight(promotion_colour);
    }
    else
    {
        PointerBoard[promotion_row][promotion_col] = new Queen(promotion_colour);
    }

    CharacterBoard[promotion_row][promotion_col] =
        PointerBoard[promotion_row][promotion_col]->symbol;

    promotion_pending = false;
    promotion_row = -1;
    promotion_col = -1;
    promotion_colour = "";

    finish_move();
}