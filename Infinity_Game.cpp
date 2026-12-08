#include "Infinity_Game.h"

#include <iostream>
#include <limits>
#include <utility>

InfinityBoard::InfinityBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    const int row = move.get_x();
    const int col = move.get_y();
    const char symbol = move.get_symbol();

    // Reject invalid coordinates, symbols, or occupied cells.
    if (!in_bounds(row, col)) {
        return false;
    }

    if (symbol != 'X' && symbol != 'O') {
        return false;
    }

    // Once the board has six marks, the oldest mark disappears as part of
    // the next valid move. The player may therefore choose that same cell.
    // Validate this before changing the board so an invalid move never
    // removes a mark.
    if (moveHistory.size() == 6) {
        const auto oldestPosition = moveHistory.front();
        const bool choosingOldestCell =
            (row == oldestPosition.first && col == oldestPosition.second);

        if (board[row][col] != BLANK && !choosingOldestCell) {
            return false;
        }

        moveHistory.pop_front();
        board[oldestPosition.first][oldestPosition.second] = BLANK;
    }
    else if (board[row][col] != BLANK) {
        return false;
    }

    // Place the new mark and record its position as the newest move.
    board[row][col] = symbol;
    moveHistory.push_back({ row, col });

    ++n_moves;
    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    const char symbol = player.get_symbol();

    // Check all rows.
    for (int row = 0; row < 3; ++row) {
        if (board[row][0] == symbol &&
            board[row][1] == symbol &&
            board[row][2] == symbol) {
            return true;
        }
    }

    // Check all columns.
    for (int col = 0; col < 3; ++col) {
        if (board[0][col] == symbol &&
            board[1][col] == symbol &&
            board[2][col] == symbol) {
            return true;
        }
    }

    // Check the two diagonals.
    if (board[0][0] == symbol &&
        board[1][1] == symbol &&
        board[2][2] == symbol) {
        return true;
    }

    if (board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol) {
        return true;
    }

    return false;
}

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const {
    // The assignment describes this as an infinite game:
    // it ends when a player wins, not when the board fills up.
    (void)player;
    return false;
}

std::unique_ptr<bgf::Board<char>> InfinityBoard::clone() const {
    return std::make_unique<InfinityBoard>(*this);
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> validMoves;

    // Empty cells are always valid destinations.
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) {
            if (board[row][col] == BLANK) {
                validMoves.emplace_back(row, col, symbol);
            }
        }
    }

    // Once six marks are on the board, the oldest occupied cell is also
    // a legal destination because that mark is removed by the next move.
    if (moveHistory.size() == 6) {
        const auto oldestPosition = moveHistory.front();
        validMoves.emplace_back(
            oldestPosition.first, oldestPosition.second, symbol);
    }

    return validMoves;
}

InfinityConsoleUI::InfinityConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
InfinityConsoleUI::setup_players() {
    std::string playerXName;
    std::string playerOName;

    std::cout << "Enter Player X name: ";
    std::getline(std::cin >> std::ws, playerXName);

    std::cout << "Enter Player O name: ";
    std::getline(std::cin >> std::ws, playerOName);

    auto playerX = std::make_shared<bgf::Player<char>>(
        playerXName, 'X', bgf::PlayerType::HUMAN);

    auto playerO = std::make_shared<bgf::Player<char>>(
        playerOName, 'O', bgf::PlayerType::HUMAN);

    return { playerX, playerO };
}

std::optional<bgf::Move<char>> InfinityConsoleUI::get_human_move(
    const bgf::Player<char>& player) {
    int row;
    int col;

    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0-2): ";

    if (!(std::cin >> row >> col)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    return bgf::Move<char>(row, col, player.get_symbol());
}
