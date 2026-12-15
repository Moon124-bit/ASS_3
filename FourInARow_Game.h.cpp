#include "FourInARow_Game.h"
#include <cctype>
#include <iostream>
#include <limits>
using namespace std;

FourInARowBoard::FourInARowBoard() : bgf::Board<char>(6, 7, BLANK) {}
int FourInARowBoard::find_available_row(int col) const {
    if (col < 0 || col >= columns) return -1;

    for (int r = rows - 1; r >= 0; --r) {
        if (board[r][col] == BLANK) {
            return r;
        }
    }
    return -1;
}
bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    char sym = static_cast<char>(toupper(static_cast<unsigned char>(move.get_symbol())));
    int target_row = find_available_row(col);
    if (target_row == -1) return false;
    if (sym != 'X' && sym != 'O') return false;
    board[target_row][col] = sym;
    ++n_moves;
    return true;
}

bool FourInARowBoard::has_four_from(int start_r, int start_c, int dr, int dc, char sym) const {
    for (int step = 0; step < 4; ++step) {
        int r = start_r + step * dr;
        int c = start_c + step * dc;
        if (!in_bounds(r, c)) return false;
        char cell = static_cast<char>(toupper(static_cast<unsigned char>(board[r][c])));
        if (cell != sym) return false;
    }
    return true;
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    char sym = static_cast<char>(toupper(static_cast<unsigned char>(player.get_symbol())));

    constexpr int dirs[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            for (int d = 0; d < 4; ++d) {
                if (has_four_from(r, c, dirs[d][0], dirs[d][1], sym)) {
                    return true;
                }
            }
        }
    }
    return false;
}
bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) return false;
    return n_moves >= rows * columns;
}

vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    for (int c = 0; c < columns; ++c) {
        int r = find_available_row(c);
        if (r != -1) {
            moves.emplace_back(r, c, symbol);
        }
    }
    return moves;
}

unique_ptr<bgf::Board<char>> FourInARowBoard::clone() const {
    return make_unique<FourInARowBoard>(*this);
}

int FourInARowBoard::score_window(const array<char, 4>& window, char ai_sym, char opp_sym) const {
    int ai_count = 0;
    int opp_count = 0;
    int blank_count = 0;

    for (char c : window) {
        char up = static_cast<char>(toupper(static_cast<unsigned char>(c)));
        if (up == ai_sym) ++ai_count;
        else if (up == opp_sym) ++opp_count;
        else ++blank_count;
    }
    if (ai_count == 4) return 10000;
    if (opp_count == 4) return -10000;
    int score = 0;
    if (ai_count == 3 && blank_count == 1) score += 50;
    else if (ai_count == 2 && blank_count == 2) score += 10;

    if (opp_count == 3 && blank_count == 1) score -= 60;

    return score;
}

int FourInARowBoard::evaluate_board(char ai_symbol) const {
    char ai_sym = static_cast<char>(toupper(static_cast<unsigned char>(ai_symbol)));
    char opp_sym = (ai_sym == 'X') ? 'O' : 'X';

    int total_score = 0;

    int center_col = columns / 2;
    int center_count = 0;
    for (int r = 0; r < rows; ++r) {
        char c = static_cast<char>(toupper(static_cast<unsigned char>(board[r][center_col])));
        if (c == ai_sym) ++center_count;
    }
    total_score += center_count * 6;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c <= columns - 4; ++c) {
            array<char, 4> w = { board[r][c], board[r][c + 1], board[r][c + 2], board[r][c + 3] };
            total_score += score_window(w, ai_sym, opp_sym);
        }
    }

    for (int c = 0; c < columns; ++c) {
        for (int r = 0; r <= rows - 4; ++r) {
            array<char, 4> w = { board[r][c], board[r + 1][c], board[r + 2][c], board[r + 3][c] };
            total_score += score_window(w, ai_sym, opp_sym);
        }
    }

    for (int r = 0; r <= rows - 4; ++r) {
        for (int c = 0; c <= columns - 4; ++c) {
            array<char, 4> w = { board[r][c], board[r + 1][c + 1], board[r + 2][c + 2], board[r + 3][c + 3] };
            total_score += score_window(w, ai_sym, opp_sym);
        }
    }

    for (int r = 0; r <= rows - 4; ++r) {
        for (int c = 3; c < columns; ++c) {
            array<char, 4> w = { board[r][c], board[r + 1][c - 1], board[r + 2][c - 2], board[r + 3][c - 3] };
            total_score += score_window(w, ai_sym, opp_sym);
        }
    }

    return total_score;
}

FourInARowAIPlayer::FourInARowAIPlayer(string name, char symbol, int depth)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI), max_depth(depth) {}

int FourInARowAIPlayer::minimax(FourInARowBoard& sim_board, int depth, bool is_maximizing, char ai_sym, char opp_sym) {
    bgf::Player<char> ai_dummy("AI", ai_sym, bgf::PlayerType::AI);
    bgf::Player<char> opp_dummy("OPP", opp_sym, bgf::PlayerType::HUMAN);

    if (sim_board.is_win(ai_dummy)) return 100000 + depth;
    if (sim_board.is_win(opp_dummy)) return -100000 - depth;
    if (sim_board.is_draw(ai_dummy) || depth == 0) {
        return sim_board.evaluate_board(ai_sym);
    }

    char active_sym = is_maximizing ? ai_sym : opp_sym;
    vector<bgf::Move<char>> moves = sim_board.get_valid_moves(active_sym);
    if (moves.empty()) {
        return sim_board.evaluate_board(ai_sym);
    }

    if (is_maximizing) {
        int best_val = -10000000;
        for (const auto& m : moves) {
            auto copied_ptr = sim_board.clone();
            FourInARowBoard* next_board = dynamic_cast<FourInARowBoard*>(copied_ptr.get());
            if (!next_board) continue;

            if (next_board->update_board(m)) {
                int val = minimax(*next_board, depth - 1, false, ai_sym, opp_sym);
                if (val > best_val) best_val = val;
            }
        }
        return best_val;
    } else {
        int best_val = 10000000;
        for (const auto& m : moves) {
            auto copied_ptr = sim_board.clone();
            FourInARowBoard* next_board = dynamic_cast<FourInARowBoard*>(copied_ptr.get());
            if (!next_board) continue;

            if (next_board->update_board(m)) {
                int val = minimax(*next_board, depth - 1, true, ai_sym, opp_sym);
                if (val < best_val) best_val = val;
            }
        }
        return best_val;
    }
}

optional<bgf::Move<char>> FourInARowAIPlayer::choose_move() {
    const bgf::Board<char>* base_board = get_board_ptr();
    const FourInARowBoard* f_board = dynamic_cast<const FourInARowBoard*>(base_board);
    if (!f_board) return nullopt;

    char ai_sym = static_cast<char>(toupper(static_cast<unsigned char>(get_symbol())));
    char opp_sym = (ai_sym == 'X') ? 'O' : 'X';

    vector<bgf::Move<char>> moves = f_board->get_valid_moves(ai_sym);
    if (moves.empty()) return nullopt;

    int best_score = -10000000;
    optional<bgf::Move<char>> best_move = nullopt;

    for (const auto& m : moves) {
        auto copied_ptr = f_board->clone();
        FourInARowBoard* sim_board = dynamic_cast<FourInARowBoard*>(copied_ptr.get());
        if (!sim_board) continue;

        if (sim_board->update_board(m)) {
            int score = minimax(*sim_board, max_depth - 1, false, ai_sym, opp_sym);
            if (!best_move.has_value() || score > best_score) {
                best_score = score;
                best_move = m;
            }
        }
    }

    return best_move;
}

FourInARowConsoleUI::FourInARowConsoleUI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players() {
    string name1 = prompt_player_name("Player 1 (X)");
    bgf::PlayerType type1 = prompt_player_type("Player 1");

    string name2 = prompt_player_name("Player 2 (O)");
    bgf::PlayerType type2 = prompt_player_type("Player 2");

    shared_ptr<bgf::Player<char>> p1;
    if (type1 == bgf::PlayerType::RANDOM) {
        p1 = make_shared<bgf::RandomPlayer<char>>(name1, 'X');
    } else if (type1 == bgf::PlayerType::AI) {
        p1 = make_shared<FourInARowAIPlayer>(name1, 'X', 5);
    } else {
        p1 = make_shared<bgf::Player<char>>(name1, 'X', bgf::PlayerType::HUMAN);
    }

    shared_ptr<bgf::Player<char>> p2;
    if (type2 == bgf::PlayerType::RANDOM) {
        p2 = make_shared<bgf::RandomPlayer<char>>(name2, 'O');
    } else if (type2 == bgf::PlayerType::AI) {
        p2 = make_shared<FourInARowAIPlayer>(name2, 'O', 5);
    } else {
        p2 = make_shared<bgf::Player<char>>(name2, 'O', bgf::PlayerType::HUMAN);
    }

    return { p1, p2 };
}

optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int col = -1;
    cout << player.get_name() << " (" << player.get_symbol() << ") choose column (0..6): ";
    if (!(cin >> col)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    return bgf::Move<char>(0, col, player.get_symbol());
}