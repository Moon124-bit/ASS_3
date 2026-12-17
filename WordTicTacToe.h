#pragma once
 
#include "BoardGame_Framework.h" 
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <unordered_set>

class WordTicTacToe : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    std::unordered_set<std::string> dictionary;

    void load_dictionary();
    bool is_valid_word(char a, char b, char c) const;
    bool has_word() const;

public:
    WordTicTacToe();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};


class WordTicTacToePlayer : public bgf::Player<char> {
public:
    WordTicTacToePlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};


class WordTicTacToeUI : public bgf::ConsoleUI<char> {
public:
    WordTicTacToeUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
    setup_players() override;

    std::optional<bgf::Move<char>>
    get_human_move(const bgf::Player<char>& player) override;
};

#endif

#ifndef WORD_TIC_TAC_TOE_H
#define WORD_TIC_TAC_TOE_H

#include "BoardGame_Framework.h"
#include <string>
#include <unordered_set>

class WordTicTacToe : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    std::unordered_set<std::string> dictionary;

    void load_dictionary();
    bool is_valid_word(char a, char b, char c) const;
    bool has_word() const;

public:
    WordTicTacToe();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};


class WordTicTacToePlayer : public bgf::Player<char> {
public:
    WordTicTacToePlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};


class WordTicTacToeUI : public bgf::ConsoleUI<char> {
public:
    WordTicTacToeUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
    setup_players() override;

    std::optional<bgf::Move<char>>
    get_human_move(const bgf::Player<char>& player) override;
};

#endif
