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
#include "SUS.h"
#include "Four-in-a-row.h"
#include <iostream>
#include <limits>
using namespace std;

int main() {
    while (true) {
        cout << "\n===========================\n"
             << "   FCAI Board Games Menu\n"
             << "===========================\n"
             << "1. SUS\n"
             << "2. Four-in-a-row\n"
             << "3. 5x5 Tic-Tac-Toe\n"
             << "4. Word Tic-Tac-Toe (3x3)\n"
             << "5. Misere Tic-Tac-Toe (3x3)\n"
             << "6. Diamond Tic-Tac-Toe (5x5)\n"
             << "7. 4x4 Tic-Tac-Toe\n"
             << "8. Pyramid Tic-Tac-Toe\n"
             << "9. Numerical Tic-Tac-Toe (3x3)\n"
             << "10. Infinity Tic-Tac-Toe (3x3)\n"
             << "11. Memory Tic-Tac-Toe (3x3)\n"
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
            run_sus_game();
            break;
        case 2:
            run_four_in_a_row_game();
            break;
        case 3:
            run_5x5_game();
            break;
        case 4:
            run_word_game();
            break;
        case 5:
            play_misere();
            break;
        case 6:
            play_diamond();
            break;
        case 7:
            play_four_by_four();
            break;
        case 8:
            play_pyramid_xo();
            break;
        case 9:
            play_numerical_xo();
            break;
        case 10:
            play_infinity_xo();
            break;
        case 11:
            run_memory_game();
            break;
        default:
            cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}