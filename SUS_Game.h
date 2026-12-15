
#ifndef ASSIGNMENT_3_SUS_GAME_H
#define ASSIGNMENT_3_SUS_GAME_H
#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
using namespace std;

class SUSBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK ='.';
    int player_scores[2]= { 0, 0 };
    int current_player_idx = 0;
    array<bool, 8> line_scored{};
    int count_completed_sus_lines() const;

public:
    SUSBoard();
    void set_turn_context(int turn_idx);
    int get_player_score(int idx) const;
    int evaluate_board(char ai_symbol) const;
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    unique_ptr<bgf::Board<char>> clone() const override;
};

class SUSAIPlayer : public bgf::Player<char> {
private:
    int max_depth;
    int minimax(SUSBoard& sim_board, int depth, bool is_maximizing, char ai_sym, char opp_sym);

public:
    SUSAIPlayer(string name, char symbol, int depth = 4);
    optional<bgf::Move<char>> choose_move() override;
};

class SUSConsoleUI : public bgf::ConsoleUI<char> {
private:
    shared_ptr<SUSBoard> board_ptr;
    int turn = 0;
public:
    explicit SUSConsoleUI(shared_ptr<SUSBoard> b);
    void set_turn(int t);
    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
#endif
