#include "memory_XO.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <iomanip>
// ==================== memory_XOBoard ====================
memory_XOBoard::memory_XOBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool memory_XOBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool memory_XOBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}
bool memory_XOBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool memory_XOBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> memory_XOBoard::clone() const {
    return std::make_unique<memory_XOBoard>(*this);
}

std::vector<bgf::Move<char>> memory_XOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
//class memory_XOConsoleUI
memory_XOConsoleUI::memory_XOConsoleUI() : bgf::ConsoleUI<char>(3) {
}
std::array<std::shared_ptr<bgf::Player<char>>, 2> memory_XOConsoleUI::setup_players() {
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


void  memory_XOConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const  {
            if (matrix.empty() || matrix[0].empty()) return;

            int rows = static_cast<int>(matrix.size());
            int cols = static_cast<int>(matrix[0].size());

            std::cout << "\n    ";
            for (int j = 0; j < cols; ++j)
                std::cout << std::setw(cell_width + 1) << j;
            std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";

            for (int i = 0; i < rows; ++i) {
                std::cout << std::setw(2) << i << " |";
                for (int j = 0; j < cols; ++j){
                    char cell = (matrix[i][j] == ' ') ? ' ' : '*';
                    std::cout << std::setw(cell_width) << cell << " |";
                }
                std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";
            }
            std::cout << std::endl;
        }
    

std::optional<bgf::Move<char>> memory_XOConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}