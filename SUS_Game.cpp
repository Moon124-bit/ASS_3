#include "SUS_Game.h"
#include <cctype>
#include <iostream>
#include <limits>
using namespace std;
namespace {
    constexpr int SUS_LINES[8][6] = {
        {0, 0, 0, 1, 0, 2},
        {1, 0, 1, 1, 1, 2},
        {2, 0, 2, 1, 2, 2},
        {0, 0, 1, 0, 2, 0},
        {0, 1, 1, 1, 2, 1},
        {0, 2, 1, 2, 2, 2},
        {0, 0, 1, 1, 2, 2},
        {0, 2, 1, 1, 2, 0}
    };
}
SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, BLANK) {
    line_scored.fill(false);
}
void SUSBoard::set_turn_context(int turn_idx) {
    if (turn_idx == 0 || turn_idx == 1) {
        current_player_idx = turn_idx;
    }
}
int SUSBoard::get_player_score(int idx) const {
    if (idx == 0 || idx == 1) {
        return player_scores[idx];
    }
    return 0;
}

int SUSBoard::count_completed_sus_lines() const {
    int completed = 0;
    for (int i = 0; i < 8; ++i) {
        int x0 = SUS_LINES[i][0], y0 = SUS_LINES[i][1];
        int x1 = SUS_LINES[i][2], y1 = SUS_LINES[i][3];
        int x2 = SUS_LINES[i][4], y2 = SUS_LINES[i][5];

        char c0 = static_cast<char>(toupper(static_cast<unsigned char>(board[x0][y0])));
        char c1 = static_cast<char>(toupper(static_cast<unsigned char>(board[x1][y1])));
        char c2 = static_cast<char>(toupper(static_cast<unsigned char>(board[x2][y2])));

        if (c0 == 'S' && c1 == 'U' && c2 == 'S') {
            ++completed;
        }
    }
    return completed;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = static_cast<char>(toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(x, y)) return false;
    if (board[x][y] != BLANK) return false;
    if (sym != 'S' && sym != 'U') return false;

    int active_idx = (sym == 'S') ? 0 : 1;
    current_player_idx = active_idx;

    board[x][y] = sym;
    ++n_moves;
    int newly_formed = 0;
    for (int i = 0; i < 8; ++i) {
        if (!line_scored[i]) {
            int x0 = SUS_LINES[i][0], y0 = SUS_LINES[i][1];
            int x1 = SUS_LINES[i][2], y1 = SUS_LINES[i][3];
            int x2 = SUS_LINES[i][4], y2 = SUS_LINES[i][5];

            char c0 = static_cast<char>(toupper(static_cast<unsigned char>(board[x0][y0])));
            char c1 = static_cast<char>(toupper(static_cast<unsigned char>(board[x1][y1])));
            char c2 = static_cast<char>(toupper(static_cast<unsigned char>(board[x2][y2])));

            if (c0 == 'S' && c1 == 'U' && c2 == 'S') {
                line_scored[i] = true;
                ++newly_formed;
            }
        }
    }

    if (newly_formed > 0) {
        player_scores[active_idx] += newly_formed;
    }

    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;

    char p_sym = static_cast<char>(toupper(static_cast<unsigned char>(player.get_symbol())));
    int p_idx = (p_sym == 'S') ? 0 : 1;
    int other_idx = 1 - p_idx;

    return player_scores[p_idx] > player_scores[other_idx];
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;
    return !is_win(player) && (player_scores[0] == player_scores[1]);
}

vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return make_unique<SUSBoard>(*this);
}

int SUSBoard::evaluate_board(char ai_symbol) const {
    char ai_sym = static_cast<char>(toupper(static_cast<unsigned char>(ai_symbol)));
    int ai_idx = (ai_sym == 'S') ? 0 : 1;
    int opp_idx = 1 - ai_idx;

    int score_diff = (player_scores[ai_idx] - player_scores[opp_idx]) * 100;

    if (n_moves >= 9) {
        if (player_scores[ai_idx] > player_scores[opp_idx]) return 10000 + score_diff;
        if (player_scores[ai_idx] < player_scores[opp_idx]) return -10000 + score_diff;
        return 0;
    }

    return score_diff;
}

SUSAIPlayer::SUSAIPlayer(string name, char symbol, int depth)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI), max_depth(depth) {}

int SUSAIPlayer::minimax(SUSBoard& sim_board, int depth, bool is_maximizing, char ai_sym, char opp_sym) {
    if (sim_board.get_n_moves() >= 9 || depth == 0) {
        return sim_board.evaluate_board(ai_sym);
    }

    char active_sym = is_maximizing ? ai_sym : opp_sym;
    vector<bgf::Move<char>> moves = sim_board.get_valid_moves(active_sym);

    if (moves.empty()) {
        return sim_board.evaluate_board(ai_sym);
    }

    if (is_maximizing) {
        int best_val = -1000000;
        for (const auto& m : moves) {
            auto copied_ptr = sim_board.clone();
            SUSBoard* next_board = dynamic_cast<SUSBoard*>(copied_ptr.get());
            if (!next_board) continue;

            if (next_board->update_board(m)) {
                int val = minimax(*next_board, depth - 1, false, ai_sym, opp_sym);
                if (val > best_val) {
                    best_val = val;
                }
            }
        }
        return best_val;
    } else {
        int best_val = 1000000;
        for (const auto& m : moves) {
            auto copied_ptr = sim_board.clone();
            SUSBoard* next_board = dynamic_cast<SUSBoard*>(copied_ptr.get());
            if (!next_board) continue;
            if (next_board->update_board(m)) {
                int val = minimax(*next_board, depth - 1, true, ai_sym, opp_sym);
                if (val < best_val) {
                    best_val = val;
                }
            }
        }
        return best_val;
    }
}
optional<bgf::Move<char>> SUSAIPlayer::choose_move() {
    const bgf::Board<char>* base_board = get_board_ptr();
    const SUSBoard* sus_board = dynamic_cast<const SUSBoard*>(base_board);
    if (!sus_board) return nullopt;

    char ai_sym = static_cast<char>(toupper(static_cast<unsigned char>(get_symbol())));
    char opp_sym = (ai_sym == 'S') ? 'U' : 'S';

    vector<bgf::Move<char>> moves = sus_board->get_valid_moves(ai_sym);
    if (moves.empty()) return nullopt;

    int best_score = -1000000;
    optional<bgf::Move<char>> best_move = nullopt;

    for (const auto& m : moves) {
        auto copied_ptr = sus_board->clone();
        SUSBoard* sim_board = dynamic_cast<SUSBoard*>(copied_ptr.get());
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

SUSConsoleUI::SUSConsoleUI(shared_ptr<SUSBoard> b)
    : bgf::ConsoleUI<char>(3), board_ptr(b) {}

void SUSConsoleUI::set_turn(int t) {
    turn = t;
    if (board_ptr) {
        board_ptr->set_turn_context(t);
    }
}

array<shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    string name1 = prompt_player_name("Player 1 (S)");
    bgf::PlayerType type1 = prompt_player_type("Player 1");

    string name2 = prompt_player_name("Player 2 (U)");
    bgf::PlayerType type2 = prompt_player_type("Player 2");

    shared_ptr<bgf::Player<char>> p1;
    if (type1 == bgf::PlayerType::RANDOM) {
        p1 = make_shared<bgf::RandomPlayer<char>>(name1, 'S');
    } else if (type1 == bgf::PlayerType::AI) {
        p1 = make_shared<SUSAIPlayer>(name1, 'S', 4);
    } else {
        p1 = make_shared<bgf::Player<char>>(name1, 'S', bgf::PlayerType::HUMAN);
    }

    shared_ptr<bgf::Player<char>> p2;
    if (type2 == bgf::PlayerType::RANDOM) {
        p2 = make_shared<bgf::RandomPlayer<char>>(name2, 'U');
    } else if (type2 == bgf::PlayerType::AI) {
        p2 = make_shared<SUSAIPlayer>(name2, 'U', 4);
    } else {
        p2 = make_shared<bgf::Player<char>>(name2, 'U', bgf::PlayerType::HUMAN);
    }

    return { p1, p2 };
}

optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    if (board_ptr) {
        cout << "Scores -> Player 1 (S): " << board_ptr->get_player_score(0)
             << " | Player 2 (U): " << board_ptr->get_player_score(1) << "\n";
    }
    int x = -1, y = -1;
    cout << player.get_name() << " (" << player.get_symbol() << ") enter row and col (0..2): ";
    if (!(cin >> x >> y)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}
