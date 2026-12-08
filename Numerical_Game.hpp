//
// Created by LENOVO on 2026-12-07.
//

#ifndef ASSIGNMENT_3_NUMERICAL_GAME_HPP
#define ASSIGNMENT_3_NUMERICAL_GAME_HPP
#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class NumericalBoard : public bgf::Board<int> {
private:
    static constexpr int BLANK = 0;
    static constexpr int TARGET = 15;
    std::vector<int> history;
    bool number_used(int n) const;
    bool has_line_sum_15() const;

public:
    NumericalBoard();
    bool update_board(const bgf::Move<int>& move) override;
    bool undo_move(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;

    std::unique_ptr<bgf::Board<int>> clone() const override;
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};

class NumericalMinimaxPlayer : public bgf::Player<int> {
private:
    int opponent_symbol() const;
    int minimax(bgf::Board<int>& sim, int depth, bool maximizing, int alpha, int beta) const;

public:
    NumericalMinimaxPlayer(std::string name, int symbol);
    std::optional<bgf::Move<int>> choose_move() override;
};

class NumericalConsoleUI : public bgf::ConsoleUI<int> {
public:
    NumericalConsoleUI();
    void display_board_matrix(const std::vector<std::vector<int>>& matrix) const override;
    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};

#endif //ASSIGNMENT_3_NUMERICAL_GAME_HPP
