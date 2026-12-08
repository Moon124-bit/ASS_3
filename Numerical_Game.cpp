#include "Numerical_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
NumericalBoard::NumericalBoard()
    : bgf::Board<int>(3, 3, BLANK) {
}
bool NumericalBoard::number_used(int n) const {
    for (const auto& row : board)
        for (int cell : row)
            if (cell == n) return true;
    return false;
}
bool NumericalBoard::update_board(const bgf::Move<int>&move) {
    int x = move.get_x();
    int y = move.get_y();
    int n = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (n < 1 || n > 9) return false;
    if (number_used(n)) return false;

    int required_parity = (n_moves % 2 == 0) ? 1 : 0;
    if (n % 2 != required_parity) return false;

    board[x][y] = n;
    history.push_back(n);
    ++n_moves;
    return true;
}

bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK || board[x][y] != move.get_symbol()) return false;

    board[x][y] = BLANK;
    history.pop_back();
    --n_moves;
    return true;
}

bool NumericalBoard::has_line_sum_15() const {
    auto line = [&](int r1, int c1, int r2, int c2, int r3, int c3) {
        int a = board[r1][c1], b = board[r2][c2], c = board[r3][c3];
        return a != BLANK && b != BLANK && c != BLANK && a + b + c == TARGET;
        };

    for (int i = 0; i < 3; ++i) {
        if (line(i, 0, i, 1, i, 2)) return true;
        if (line(0, i, 1, i, 2, i)) return true;
    }
    return line(0, 0, 1, 1, 2, 2) || line(0, 2, 1, 1, 2, 0);
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    if (history.empty()) return false;
    if (history.back() % 2 != player.get_symbol() % 2) return false;
    return has_line_sum_15();
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
      return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return std::make_unique<NumericalBoard>( *this);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    int parity= symbol % 2;

    for (int n = 1; n <= 9; ++n) {
        if (n % 2 != parity || number_used(n)) continue;
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < columns; ++j )
                if (board[i][j] == BLANK)
                    moves.emplace_back(i, j, n);
    }
    return moves;
}
NumericalMinimaxPlayer::NumericalMinimaxPlayer(std::string name, int symbol)
    : bgf::Player<int>(std::move(name), symbol, bgf::PlayerType::AI) {
}

int NumericalMinimaxPlayer::opponent_symbol() const {
    return (symbol == 1) ? 2 : 1;
}

int NumericalMinimaxPlayer::minimax(bgf::Board<int>& sim, int depth, bool maximizing, int alpha, int beta) const {
    bgf::Player<int> self_probe(name, symbol, bgf::PlayerType::AI);
    bgf::Player<int> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim.is_win(self_probe)) return 10 - depth;
    if (sim.is_win(opp_probe)) return depth - 10;
    if (sim.is_draw(self_probe)) return 0;

    int who = maximizing ? symbol : opponent_symbol();
    int best = maximizing ? std::numeric_limits<int>::min() : std::numeric_limits<int>::max();

    for (const auto& move : sim.get_valid_moves(who)) {
        sim.update_board(move);
        int score = minimax(sim, depth + 1, !maximizing, alpha, beta);
        sim.undo_move(move);

        if (maximizing) { best = std::max(best, score); alpha = std::max(alpha, best); }
        else            { best = std::min(best, score); beta = std::min(beta, best); }
        if (beta <= alpha) break;
    }
    return best;
}

std::optional<bgf::Move<int>> NumericalMinimaxPlayer::choose_move() {
    const bgf::Board<int>* board = get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<int>> sim = board->clone();
    if (!sim) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<int>> best_move = std::nullopt;

    for (const auto& move : sim->get_valid_moves(symbol)) {
        sim->update_board(move);
        int score = minimax(*sim, 1, false,
            std::numeric_limits<int>::min(), std::numeric_limits<int>::max());
        sim->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3) {
}

void NumericalConsoleUI::display_board_matrix(const std::vector<std::vector<int>>& matrix) const {
    std::cout << "\n     0   1   2\n   -------------\n";
    for (int i = 0; i < 3; ++i) {
        std::cout << " " << i << " |";
        for (int j = 0; j < 3; ++j) {
            if (matrix[i][j] == 0) std::cout << "   |";
            else std::cout << " " << matrix[i][j] << " |";
        }
        std::cout << "\n   -------------\n";
    }
    std::cout << std::endl;
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<NumericalMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player 1 (odd numbers)", 1),
        create_player("Player 2 (even numbers)", 2)
    };
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    std::vector<bool> used(10, false);
    if (const auto* b = player.get_board_ptr()) {
        for (const auto& row : b->get_board_matrix())
            for (int cell : row)
                if (cell >= 1 && cell <= 9) used[cell] = true;
    }

    std::cout << "\n" << player.get_name() << ", your available numbers:";
    for (int n = 1; n <= 9; ++n)
        if (n % 2 == player.get_symbol() % 2 && !used[n]) std::cout << " " << n;
    std::cout << "\nEnter row, column, number: ";

    int x, y, n;
    while (!(std::cin >> x >> y >> n)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter three integers (row col number): ";
    }

    return bgf::Move<int>(x, y, n);
}