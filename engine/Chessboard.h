/*
 * Copyright (c) 2026 Dabbiru Rakshith Sai.
 * All rights reserved.
 */

#pragma once
#include <string>
using namespace std;

class Piece;
class Pawn;
class Knight;
class Bishop;
class Rook;
class King;
class Queen;

class ChessBoard
{
private:
    class Piece *PointerBoard[8][8];
    string CharacterBoard[8][8];
    class Piece *TempBoard[8][8];
    int move_count;
    string turn;
    bool game_over;
    int fifty_move_rule_count;
    int full_move_count;
    int enpassant_i;
    int enpassant_j;
    int enpassant_flag;
    string player_1;
    string player_2;
    string winner;
    string ui_message;
    bool promotion_pending;
    int promotion_row;
    int promotion_col;
    string promotion_colour;

public:
    ~ChessBoard() = default;
    ChessBoard();
    void set_board();
    void display_board();
    string get_turn();
    int get_fifty_move_rule_count();
    bool is_game_over();
    void set_player_1(string name);
    void set_player_2(string name);
    string get_player_1();
    string get_player_2();
    string get_winner();
    void move_piece(int r1, int c1, int r2, int c2);
    bool is_check(string colour, int r1 = -1, int c1 = -1, int r2 = -1, int c2 = -1);
    bool is_checkmate(string colour);
    bool is_stalemate(string colour);
    bool is_square_attacked(int r1, int c1, string opponent);
    void set_TempBoard(int r1 = -1, int c1 = -1, int r2 = -1, int c2 = -1);
    bool is_available_square(int r1, int c1, int r2, int c2);
    friend bool basic_validation(int r1, int c1, int r2, int c2, ChessBoard &game);
    friend class Pawn;
    friend class Knight;
    friend class Bishop;
    friend class Rook;
    friend class King;
    friend class Queen;
    string get_piece_symbol(int row, int col);
    void set_message(string message);
    string get_message();
    void clear_message();
    string get_piece_color(int row, int col);
    void finish_move();
    bool is_promotion_pending();
    void complete_promotion(string piece_type);
};

bool basic_validation(int r1, int c1, int r2, int c2, ChessBoard &game);
