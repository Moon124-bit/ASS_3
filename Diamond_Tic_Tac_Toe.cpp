#include "Diamond_Tic_Tac_Toe.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <cmath>

namespace {
constexpr int MAX_SEARCH_DEPTH = 4;

int evaluate_diamond_position(const bgf::Board<char>& board, char player, char opponent) {
    using Position = std::pair<int, int>;
    using Window = std::vector<Position>;

    static const std::vector<Window> windows = [] {
        std::vector<Window> result;
        const int directions[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};

        for (int row = 0; row < 7; ++row) {
            for (int col = 0; col < 7; ++col) {
                for (const auto& direction : directions) {
                    for (int length : {3, 4}) {
                        Window window;
                        for (int offset = 0; offset < length; ++offset) {
                            const int next_row = row + direction[0] * offset;
                            const int next_col = col + direction[1] * offset;
                            if (next_row < 0 || next_row >= 7 ||
                                next_col < 0 || next_col >= 7 ||
                                std::abs(next_row - 3) + std::abs(next_col - 3) > 3) {
                                window.clear();
                                break;
                            }
                            window.emplace_back(next_row, next_col);
                        }
                        if (!window.empty()) result.push_back(std::move(window));
                    }
                }
            }
        }
        return result;
    }();

    constexpr int scores3[] = {0, 2, 12, 100};
    constexpr int scores4[] = {0, 1, 5, 30, 200};
    int score = 0;

    for (const auto& window : windows) {
        int player_marks = 0;
        int opponent_marks = 0;
        for (const auto& position : window) {
            const char cell = board.get_cell(position.first, position.second);
            player_marks += cell == player;
            opponent_marks += cell == opponent;
        }

        if (opponent_marks == 0) {
            score += window.size() == 3 ? scores3[player_marks] : scores4[player_marks];
        }
        if (player_marks == 0) {
            score -= window.size() == 3 ? scores3[opponent_marks] : scores4[opponent_marks];
        }
    }

    return score;
}
}

//class________Diamond_Tice_Tac_Toe_board______

Diamond_Tic_Tac_Toe_board::Diamond_Tic_Tac_Toe_board(): bgf::Board<char>(7, 7,EMPTY) {

}//constractor
bool Diamond_Tic_Tac_Toe_board::is_in_diamond(int r, int c) const {
    int center=3;
    int radius_of_diamond=3;
    bool within_diamond = (std::abs(r - center) + std::abs(c - center)) <= radius_of_diamond;
    return in_bounds(r,c) && within_diamond;
}

    bool Diamond_Tic_Tac_Toe_board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != EMPTY||!is_in_diamond(x,y)) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}
bool Diamond_Tic_Tac_Toe_board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == EMPTY||!is_in_diamond(x,y)) {
        return false;
    }

    board[x][y] = EMPTY;
    --n_moves;
    return true;
}
int Diamond_Tic_Tac_Toe_board::count_shared_cells(
    const std::vector<std::pair<int, int>>& line1,
    const std::vector<std::pair<int, int>>& line2) const {
    int intersection = 0;
    for (const auto& cell1 : line1) {
        for (const auto& cell2 : line2) {
            if (cell1 == cell2) {
                ++intersection;
            }
        }
    }
    return intersection;
}

bool Diamond_Tic_Tac_Toe_board::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    std::vector<lineUnit> lines;
    const int directions[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}}; // right, down, diagonal down-right, diagonal down-left
    for (int r = 0; r < rows; ++r){
        for (int c = 0; c < columns; ++c){
            if (!is_in_diamond(r,c)|| board[r][c]!=s) {
                continue;
            }
        for (int dir =0; dir < 4; ++dir){
            int prev_r = r - directions[dir][0];
            int prev_c = c - directions[dir][1];
            if(is_in_diamond(prev_r,prev_c)&&board[prev_r][prev_c]==s){
                continue;
            }
            std::vector<std::pair<int,int>> current_line;
            int curr_r = r;            
            int curr_c=c;
            while(is_in_diamond(curr_r,curr_c)&&board[curr_r][curr_c]==s){
                current_line.emplace_back(curr_r,curr_c);
                curr_r+=directions[dir][0];
                curr_c+=directions[dir][1];
            }
            if( static_cast<int>(current_line.size()>=3)){
                lines.push_back({dir,current_line});
            
        }

        }
    }
 }
 for(int i=0;i<static_cast<int>(lines.size());++i){
    for(int j=0;j<static_cast<int>(lines.size());++j){
        if(i==j)continue;
        if(lines[i].dir_of_line==lines[j].dir_of_line)continue;
        int len_i=static_cast<int>(lines[i].cells.size());
        int len_j=static_cast<int>(lines[j].cells.size());
        bool valid_length=(len_i>=3&&len_j>=4)||(len_i>=4&&len_j>=3); // to chek the true leght to win
        if(!valid_length){
            continue;
        }
        int shared_cells=count_shared_cells(lines[i].cells,lines[j].cells); // to check one only cell is shared
        if(shared_cells<=1){
            return true;
        }
    }
}
return false;

}
bool Diamond_Tic_Tac_Toe_board::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 25 && !is_win(player);
}
std::unique_ptr<bgf::Board<char>> Diamond_Tic_Tac_Toe_board::clone() const {
    return std::make_unique<Diamond_Tic_Tac_Toe_board>(*this);
}
std::vector<bgf::Move<char>> Diamond_Tic_Tac_Toe_board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == EMPTY&& is_in_diamond(i,j)) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
//class________Diamond_Tic_Tac_Toe_MinimaxPlayer______
Diamond_Tic_Tac_Toe_MinimaxPlayer::Diamond_Tic_Tac_Toe_MinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
    }
    
char Diamond_Tic_Tac_Toe_MinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int Diamond_Tic_Tac_Toe_MinimaxPlayer::minimax(
    bgf::Board<char>& sim_board,
    int depth,
    bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 26 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 26;
    if (sim_board.is_draw(self_probe)) return 0;
    if (depth >= MAX_SEARCH_DEPTH) {
        return evaluate_diamond_position(sim_board, this->symbol, opponent_symbol());
    }

    auto moves = sim_board.get_valid_moves(is_maximizing ? this->symbol : opponent_symbol());

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : moves) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : moves) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}
 
std::optional<bgf::Move<char>> Diamond_Tic_Tac_Toe_MinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 1, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}
//class________Diamond_Tic_Tac_Toe_ConsoleUI______
Diamond_Tic_Tac_Toe_ConsoleUI::Diamond_Tic_Tac_Toe_ConsoleUI() : bgf::ConsoleUI<char>(5) {
}
std::array<std::shared_ptr<bgf::Player<char>>, 2> Diamond_Tic_Tac_Toe_ConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<Diamond_Tic_Tac_Toe_MinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> Diamond_Tic_Tac_Toe_ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
    << "), enter row and column (0 to 6): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid coordinates. Enter row and column numbers from 0 to 6: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}