#include "BoardGame_Framework.h"
#include "Infinity_Game.h"

#include <memory>

int main() {
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();

    return 0;
}
