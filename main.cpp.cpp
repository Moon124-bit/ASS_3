#include "BoardGame_Framework.h"
#include "Numerical_Game.h"
#include "Infinity_Game.h"
#include "memory_XO.h"
#include "inverse_XO.h"
#include "Diamond_Tic_Tac_Toe.h"
#include "XO_Game.h"
#include "FourXFour.h"
#include "Pyramid.h"
#include "SUS_Game.h"
#include "WordTicTacToe.h"
#include "FiveByFiveTicTacToe.h"
#include "FourInARow_Game.h"
#include <iostream>
#include <limits>
#include <memory>
using namespace std;

void play_numerical( ) {
    auto ui = make_shared<NumericalConsoleUI>();
    auto board = make_shared<NumericalBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}
void play_infinity() {
    auto ui =make_shared<InfinityConsoleUI>();
    auto board = make_shared<InfinityBoard>();
    auto players= ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run ();
}
void play_memory_XO(){
    auto ui = make_shared<memory_XOConsoleUI>();
    auto board = make_shared<memory_XOBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_inverse_XO(){
    auto ui = make_shared<invers_XoConsleUI>();
    auto board = make_shared<invers_XoBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_Diamond_Tic_Tac_Toe(){
    auto ui = make_shared<Diamond_Tic_Tac_Toe_ConsoleUI>();
    auto board = make_shared<Diamond_Tic_Tac_Toe_board>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_classic_xo() {
    auto ui = make_shared<XOConsoleUI>();
    auto board = make_shared<XOBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_by_four() {
    auto ui = make_shared<FourXFourUI>();
    auto board = make_shared<FourXFourBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid() {
    auto ui = make_shared<PyramidUI>();
    auto board = make_shared<PyramidBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


void play_sus() {
    auto board = make_shared<SUSBoard>();
    auto ui = make_shared<SUSConsoleUI>(board);
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word_tic_tac_toe() {
    auto ui = make_shared<WordTicTacToeUI>();
    auto board = make_shared<WordTicTacToe>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_five_by_five() {
    auto ui = make_shared<FiveByFiveTicTacConsoleUI>();
    auto board = make_shared<FiveByFiveTicTac>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_in_a_row() {
    auto ui = make_shared<FourInARowConsoleUI>();
    auto board = make_shared<FourInARowBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        cout << "\n==============================\n"
             << "   FCAI Board Games Menu\n"
             << "==============================\n"
             << "1. Numerical Tic-Tac-Toe\n"
             << "2. Infinity Tic-Tac-Toe\n"
             << "3. Memory Tic-Tac-Toe\n"
             << "4. Inverse Tic-Tac-Toe\n"
             << "5. Diamond Tic-Tac-Toe\n"
             << "6. Classic XO\n"
             << "7. Four-by-Four Tic-Tac-Toe\n"
             << "8. Pyramid Tic-Tac-Toe\n"
             << "9. SUS\n"
             << "10. Word Tic-Tac-Toe\n"
             << "11. Five-by-Five Tic-Tac-Toe\n"
             << "12. Four in a Row\n"
             << "0. Exit\n"
             << "Choose a game: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        if (choice==0) break;

        switch (choice) {
            case 1: play_numerical(); break;
            case 2: play_infinity(); break;
            case 3: play_memory_XO(); break;
            case 4: play_inverse_XO(); break;
            case 5: play_Diamond_Tic_Tac_Toe(); break;
            case 6: play_classic_xo(); break;
            case 7: play_four_by_four(); break;
            case 8: play_pyramid(); break;
            case 9: play_sus(); break;
            case 10: play_word_tic_tac_toe(); break;
            case 11: play_five_by_five(); break;
            case 12: play_four_in_a_row(); break;
            default: cout<< "Invalid choice. Try again.\n"; break;
        }
        
    }
    return 0;
}