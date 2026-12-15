#ifndef ASSIGNMENT_3_FOURINAROW_GAME_H
#define ASSIGNMENT_3_FOURINAROW_GAME_H
#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
using namespace std;
class FourInARowBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = '.';
    bool has_four_from(int start_r, int start_c, int dr, int dc, char sym) const;
    int find_available_row(int col) const;
    int score_window(const array<char, 4>& window, char ai_sym, char opp_sym) const;
public:
    FourInARowBoard();
    int evaluate_board(char ai_symbol) const;
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    unique_ptr<bgf::Board<char>> clone() const override;
};

class FourInARowAIPlayer : public bgf::Player<char> {
private:
    int max_depth;
    int minimax(FourInARowBoard& sim_board, int depth, bool is_maximizing, char ai_sym, char opp_sym);
public:
    FourInARowAIPlayer(string name, char symbol, int depth = 5);

    optional<bgf::Move<char>> choose_move() override;
};

class FourInARowConsoleUI : public bgf::ConsoleUI<char> {
public:
    FourInARowConsoleUI();
    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
#endif
