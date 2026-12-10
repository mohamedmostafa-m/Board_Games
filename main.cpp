#include "BoardGame_Framework.h"
#include "Numerical Tic-Tac-Toe.h"
#include "Memory Tic-Tac-Toe.h"
#include "Infinity Tic-Tac-Toe.h"
#include "Misere Tic-Tac-Toe.h"
#include "Diamond Tic-Tac-Toe.h"
#include "5x5 Tic-Tac-Toe.h"
#include "Word Tic-Tac-Toe.h"
#include "4x4 Tic-Tac-Toe.h"
#include "Pyramid Tic-Tac-Toe.h"
#include <iostream>
#include <limits>
using namespace std;

int main() {
    while (true) {
        cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Numerical Tic-Tac-Toe (3x3)\n"
            << "2. Memory Tic-Tac-Toe (3x3)\n"
            << "3. Infinity Tic-Tac-Toe (3x3)\n"
            << "4. Misere Tic-Tac-Toe (3x3)\n"
            << "5. Diamond Tic-Tac-Toe (5x5)\n"
            << "6. 5x5 Tic-Tac-Toe\n"
            << "7. Word Tic-Tac-Toe (3x3)\n"
            << "8. Game 8 (Coming soon)\n"
            << "9. 4x4 Tic-Tac-Toe\n"
            << "10. Pyramid Tic-Tac-Toe\n"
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
            play_infinity_xo();
            break;
        case 4:
            play_misere();
            break;
        case 5:
            play_diamond();
            break;
        case 6:
            run_5x5_game();
            break;
        case 7:
            run_word_game();
            break;
        case 8:
            cout << "This game is not added yet.\n";
            break;
        case 9:
            play_four_by_four();
            break;
        case 10:
            play_pyramid_xo();
            break;
        default:
            cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}