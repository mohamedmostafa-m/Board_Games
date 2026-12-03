#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Numerical Tic-Tac-Toe.h"
#include "Memory Tic-Tac-Toe.h"
#include <iostream>
#include <limits>
using namespace std;


void play_xo() {
    auto ui = make_shared<XOConsoleUI>();
    auto board = make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}


void play_numerical_xo() {
    auto ui = make_shared<NumericalUI>();
    auto board = make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}


int main() {
    while (true) {
        cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Classic X-O (3x3)\n"
            << "2. Numerical Tic-Tac-Toe (3x3)\n"
             << "3. Memory Tic-Tac-Toe (3x3)\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:
            play_xo();
            break;
        case 2:
            play_numerical_xo();
            break;
        case 3:
            run_memory_game();
            break;
        default:
            cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}