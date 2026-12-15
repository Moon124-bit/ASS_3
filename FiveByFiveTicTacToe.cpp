#include "FiveByFiveTicTacToe.h"
#include <algorithm>
#include <iostream>
#include <limits>
using namespace std;


// ==================== FiveByFiveTicTacToe Board ====================

int count_triples(
    const vector<vector<char>>& board,
    char symbol
) {
    int count = 0;

    int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {

            for (int d = 0; d < 4; d++) {

                int dx = directions[d][0];
                int dy = directions[d][1];

                int x2 = i + 2 * dx;
                int y2 = j + 2 * dy;

                if (x2 < 0 || x2 >= 5 ||
                    y2 < 0 || y2 >= 5) {
                    continue;
                }

                if (board[i][j] == symbol &&
                    board[i + dx][j + dy] == symbol &&
                    board[x2][y2] == symbol) {

                    count++;
                }
            }
        }
    }

    return count;
}


int evaluate_board(
    const bgf::Board<char>& board,
    char my_symbol,
    char opponent
) {
    const auto& matrix = board.get_board_matrix();

    int score = 0;

    int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {

            for (int d = 0; d < 4; d++) {

                int dx = directions[d][0];
                int dy = directions[d][1];

                int x2 = i + 2 * dx;
                int y2 = j + 2 * dy;

                if (x2 < 0 || x2 >= 5 ||
                    y2 < 0 || y2 >= 5) {
                    continue;
                }

                int mine = 0;
                int theirs = 0;
                int empty = 0;

                char cells[3] = {
                    matrix[i][j],
                    matrix[i + dx][j + dy],
                    matrix[x2][y2]
                };

                for (int k = 0; k < 3; k++) {

                    if (cells[k] == my_symbol) {
                        mine++;
                    }
                    else if (cells[k] == opponent) {
                        theirs++;
                    }
                    else {
                        empty++;
                    }
                }

                if (mine == 3) {
                    score += 1000;
                }
                else if (theirs == 3) {
                    score -= 1000;
                }
                else if (mine == 2 && empty == 1) {
                    score += 20;
                }
                else if (theirs == 2 && empty == 1) {
                    score -= 20;
                }
                else if (mine == 1 && empty == 2) {
                    score += 2;
                }
                else if (theirs == 1 && empty == 2) {
                    score -= 2;
                }
            }
        }
    }

    if (board.get_n_moves() >= 24) {

        int my_count = count_triples(matrix, my_symbol);
        int opponent_count = count_triples(matrix, opponent);

        if (my_count > opponent_count) {
            return 100000;
        }

        if (my_count < opponent_count) {
            return -100000;
        }

        return 0;
    }

    return score;
}

FiveByFiveTicTac::FiveByFiveTicTac()
    : bgf::Board<char>(5, 5, BLANK)
{
}

bool FiveByFiveTicTac::update_board(
    const bgf::Move<char>& move
) {
    int x = move.get_x();
    int y = move.get_y();

    char sym = move.get_symbol();

    if (!in_bounds(x, y) ||
        board[x][y] != BLANK ||
        n_moves >= 24) {

        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool FiveByFiveTicTac::undo_move(
    const bgf::Move<char>& move
) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) ||
        board[x][y] != move.get_symbol() ||
        n_moves <= 0) {

        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

int FiveByFiveTicTac::count_sequences(char symbol) const {

    return count_triples(board, symbol);
}

bool FiveByFiveTicTac::is_win(
    const bgf::Player<char>& player
) const {

    if (n_moves != 24) {
        return false;
    }

    char symbol = player.get_symbol();

    char opponent = (symbol == 'X') ? 'O' : 'X';

    return count_sequences(symbol) >
           count_sequences(opponent);
}

bool FiveByFiveTicTac::is_lose(
    const bgf::Player<char>& player
) const {

    if (n_moves != 24) {
        return false;
    }

    char symbol = player.get_symbol();

    char opponent = (symbol == 'X') ? 'O' : 'X';

    return count_sequences(symbol) <
           count_sequences(opponent);
}

bool FiveByFiveTicTac::is_draw(
    const bgf::Player<char>& player
) const {

    if (n_moves != 24) {
        return false;
    }

    char symbol = player.get_symbol();

    char opponent = (symbol == 'X') ? 'O' : 'X';

    return count_sequences(symbol) ==
           count_sequences(opponent);
}

unique_ptr<bgf::Board<char>>
FiveByFiveTicTac::clone() const {

    return make_unique<FiveByFiveTicTac>(*this);
}

vector<bgf::Move<char>>
FiveByFiveTicTac::get_valid_moves(char symbol) const {

    vector<bgf::Move<char>> moves;

    if (n_moves >= 24) {
        return moves;
    }

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {

            if (board[i][j] == BLANK) {

                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

FiveByFiveTicTacMinimaxPlayer::
FiveByFiveTicTacMinimaxPlayer(
    string name,
    char symbol
)
    : bgf::Player<char>(
        name,
        symbol,
        bgf::PlayerType::AI
    )
{
}

char FiveByFiveTicTacMinimaxPlayer::opponent_symbol() const {

    return (this->symbol == 'X') ? 'O' : 'X';
}

int FiveByFiveTicTacMinimaxPlayer::minimax(
    bgf::Board<char>& sim_board,
    int depth,
    bool is_maximizing
) const {

    if (depth == 0 || sim_board.get_n_moves() >= 24) {

        return evaluate_board(
            sim_board,
            this->symbol,
            opponent_symbol()
        );
    }

    char current_symbol =
        is_maximizing ? this->symbol : opponent_symbol();

    vector<bgf::Move<char>> moves =
        sim_board.get_valid_moves(current_symbol);

    if (moves.empty()) {

        return evaluate_board(
            sim_board,
            this->symbol,
            opponent_symbol()
        );
    }

    if (is_maximizing) {

        int best_score = numeric_limits<int>::min();

        for (const auto& move : moves) {

            if (!sim_board.update_board(move)) {
                continue;
            }

            int score = minimax(
                sim_board,
                depth - 1,
                false
            );

            sim_board.undo_move(move);

            best_score = max(best_score, score);
        }

        return best_score;
    }

    else {

        int best_score = numeric_limits<int>::max();

        for (const auto& move : moves) {

            if (!sim_board.update_board(move)) {
                continue;
            }

            int score = minimax(
                sim_board,
                depth - 1,
                true
            );

            sim_board.undo_move(move);

            best_score = min(best_score, score);
        }

        return best_score;
    }
}

optional<bgf::Move<char>>
FiveByFiveTicTacMinimaxPlayer::choose_move() {

    if (this->boardPtr == nullptr) {
        return nullopt;
    }

    unique_ptr<bgf::Board<char>> sim_board =
        this->boardPtr->clone();

    if (!sim_board) {
        return nullopt;
    }

    vector<bgf::Move<char>> moves =
        sim_board->get_valid_moves(this->symbol);

    if (moves.empty()) {
        return nullopt;
    }

    int best_score = numeric_limits<int>::min();

    optional<bgf::Move<char>> best_move = nullopt;

    for (const auto& move : moves) {

        if (!sim_board->update_board(move)) {
            continue;
        }

        int score = minimax(
            *sim_board,
            2,
            false
        );

        sim_board->undo_move(move);

        if (score > best_score) {

            best_score = score;

            best_move = move;
        }
    }

    return best_move;
}

FiveByFiveTicTacConsoleUI::
FiveByFiveTicTacConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

array<shared_ptr<bgf::Player<char>>, 2>
FiveByFiveTicTacConsoleUI::setup_players() {

    array<shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {

        string name;

        char symbol = (i == 0) ? 'X' : 'O';

        cout << "\nEnter Player " << i + 1 << " name: ";
        cin >> name;

        int choice;

        cout << "\nChoose player type:\n";
        cout << "1. Human\n";
        cout << "2. Random Computer\n";
        cout << "3. Smart AI\n";

        cout << "Your choice: ";

        while (!(cin >> choice) ||
               choice < 1 || choice > 3) {

            cout << "Invalid choice. Enter 1, 2, or 3: ";

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );
        }

        if (choice == 1) {

            players[i] = make_shared<bgf::Player<char>>(
                name,
                symbol,
                bgf::PlayerType::HUMAN
            );
        }

        else if (choice == 2) {

            players[i] = make_shared<bgf::RandomPlayer<char>>(
                name,
                symbol
            );
        }

        else {

            players[i] =
                make_shared<FiveByFiveTicTacMinimaxPlayer>(
                    name,
                    symbol
                );
        }
    }

    return players;
}

optional<bgf::Move<char>>
FiveByFiveTicTacConsoleUI::get_human_move(
    const bgf::Player<char>& player
) {

    int row, col;

    cout << "\n" << player.get_name()
         << " (" << player.get_symbol() << ")";

    cout << "\nEnter row and column (1-5): ";

    if (!(cin >> row >> col)) {

        cin.clear();

        cin.ignore(
            numeric_limits<streamsize>::max(),
            '\n'
        );

        return nullopt;
    }

    if (row < 1 || row > 5 ||
        col < 1 || col > 5) {

        cout << "Invalid position!\n";

        return nullopt;
    }

    return bgf::Move<char>(
        row - 1,
        col - 1,
        player.get_symbol()
    );
}