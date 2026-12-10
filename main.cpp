#include "BoardGame_Framework.h"
#include "Numerical Tic-Tac-Toe.h"
#include "Memory Tic-Tac-Toe.h"
#include "5x5 Tic-Tac-Toe.h"
#include "Word Tic-Tac-Toe.h"
#include <iostream>
#include <limits>
using namespace std;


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
            << "1. Numerical Tic-Tac-Toe (3x3)\n"
            << "2. Memory Tic-Tac-Toe (3x3)\n"
            << "3. Game 3 (Coming soon)\n"
            << "4. Game 4 (Coming soon)\n"
            << "5. 5x5 Tic-Tac-Toe\n"
            << "6. Word Tic-Tac-Toe (3x3)\n"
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
            play_numerical_xo();
            break;
        case 2:
            run_memory_game();
            break;
        case 3:
        case 4:
            cout << "This game is not added yet.\n";
            break;
        case 5:
            run_5x5_game();
            break;
        case 6:
            run_word_game();
            break;
        default:
            cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}