#include "Word_Tic_Tac_Toe.h"
#include <iostream>
#include <fstream>
#include <cctype>
using namespace std;

// ============================= Word Tic Tac Toe Board =============================

WordTicTacToe::WordTicTacToe()
    : bgf::Board<char>(3, 3, BLANK)
{
    load_dictionary();
}


void WordTicTacToe::load_dictionary()
{
    ifstream file("dic.txt");

    if (!file.is_open()) {
        cerr << "Error: dic.txt could not be opened.\n";
        return;
    }

    string word;

    while (file >> word) {

        if (word.length() != 3)
            continue;

        for (char& letter : word) {
            letter = static_cast<char>(
                toupper(static_cast<unsigned char>(letter))
            );
        }

        dictionary.insert(word);
    }

    file.close();
}


bool WordTicTacToe::is_valid_word(char a, char b, char c) const
{
    string word;

    word += a;
    word += b;
    word += c;

    return dictionary.find(word) != dictionary.end();
}


bool WordTicTacToe::has_word() const
{
    for (int i = 0; i < 3; i++) {

        if (is_valid_word(
            board[i][0],
            board[i][1],
            board[i][2]
        )) {
            return true;
        }
    }


    for (int j = 0; j < 3; j++) {

        if (is_valid_word(
            board[0][j],
            board[1][j],
            board[2][j]
        )) {
            return true;
        }
    }


    if (is_valid_word(
        board[0][0],
        board[1][1],
        board[2][2]
    )) {
        return true;
    }


    if (is_valid_word(
        board[0][2],
        board[1][1],
        board[2][0]
    )) {
        return true;
    }

    return false;
}


bool WordTicTacToe::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();

    char letter = move.get_symbol();

    letter = static_cast<char>(
        toupper(static_cast<unsigned char>(letter))
    );

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != BLANK)
        return false;

    if (!isalpha(static_cast<unsigned char>(letter)))
        return false;

    board[x][y] = letter;

    n_moves++;

    return true;
}


bool WordTicTacToe::undo_move(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] == BLANK)
        return false;

    board[x][y] = BLANK;

    n_moves--;

    return true;
}

bool WordTicTacToe::is_win(const bgf::Player<char>& player) const
{
    return has_word();
}

bool WordTicTacToe::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 9 && !has_word();
}

std::unique_ptr<bgf::Board<char>> WordTicTacToe::clone() const
{
    return std::make_unique<WordTicTacToe>(*this);
}

std::vector<bgf::Move<char>>
WordTicTacToe::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; i++) {

        for (int j = 0; j < 3; j++) {

            if (board[i][j] == BLANK) {

                for (char letter = 'A'; letter <= 'Z'; letter++) {

                    moves.emplace_back(i, j, letter);
                }
            }
        }
    }

    return moves;
}

WordTicTacToePlayer::WordTicTacToePlayer(
    string name,
    char symbol
)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::HUMAN)
{
}


optional<bgf::Move<char>>
WordTicTacToePlayer::choose_move()
{
    return nullopt;
}


WordTicTacToeUI::WordTicTacToeUI()
    : bgf::ConsoleUI<char>(3)
{
}

array<shared_ptr<bgf::Player<char>>, 2>
WordTicTacToeUI::setup_players()
{
    string name1, name2;

    cout << "Enter Player 1 name: ";
    cin >> name1;

    cout << "Enter Player 2 name: ";
    cin >> name2;

    return {
        make_shared<WordTicTacToePlayer>(name1, '1'),
        make_shared<WordTicTacToePlayer>(name2, '2')
    };
}

optional<bgf::Move<char>>
WordTicTacToeUI::get_human_move(
    const bgf::Player<char>& player
)
{
    int row, col;
    char letter;

    cout << player.get_name() << "'s turn.\n";

    cout << "Enter row (1-3), column (1-3), and letter: ";

    if (!(cin >> row >> col >> letter)) {
        cin.clear();
        cin.ignore(10000, '\n');
        return nullopt;
    }

    if (row < 1 || row > 3 ||
        col < 1 || col > 3 ||
        !isalpha(static_cast<unsigned char>(letter))) {

        cout << "Invalid input. Try again.\n";

        return nullopt;
    }

    letter = static_cast<char>(
        toupper(static_cast<unsigned char>(letter))
    );

    return bgf::Move<char>(row - 1, col - 1, letter);
}
