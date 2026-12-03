#include "Memory Tic-Tac-Toe.h"
#include <iostream>

using namespace std;
using namespace bgf;

MemoryBoard::MemoryBoard() : Board<char>(3, 3, ' ') {}

bool MemoryBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != ' ') {
        return false;
    }

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool MemoryBoard::is_win(const Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; i++) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s)
            return true;
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s)
            return true;
    }

    if (board[0][0] == s && board[1][1] == s && board[2][2] == s)
        return true;
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s)
        return true;

    return false;
}
bool MemoryBoard::is_draw(const Player<char>& player) const {
    return (n_moves == 9 && !is_win(player));
}

vector<Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == ' ') {
                moves.push_back(Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}

// Hide played cells with '?' on screen while keeping real symbols in board
vector<vector<char>> MemoryBoard::get_display_matrix() const {
    vector<vector<char>> hidden_board = board;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (hidden_board[i][j] != ' ') {
                hidden_board[i][j] = '?';
            }
        }
    }
    return hidden_board;
}

MemoryUI::MemoryUI() : ConsoleUI<char>(3) {}

array<shared_ptr<Player<char>>, 2> MemoryUI::setup_players() {
    array<shared_ptr<Player<char>>, 2> players;
    char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; i++) {
        string label = (i == 0) ? "Player 1 (X)" : "Player 2 (O)";
        string name = prompt_player_name(label);

        int type;
        cout << "Choose type for " << name << " (1: Human, 2: Random Computer): ";
        while (!(cin >> type) || (type != 1 && type != 2)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid choice. Enter 1 or 2: ";
        }

        if (type == 2) {
            players[i] = make_shared<RandomPlayer<char>>(name, symbols[i]);
        }
        else {
            players[i] = make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
        }
    }

    return players;
}

optional<Move<char>> MemoryUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << player.get_name() << " (" << player.get_symbol() << "), enter row and column (0-2): ";
    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Enter two numbers from 0 to 2: ";
    }
    return Move<char>(x, y, player.get_symbol());
}

void run_memory_game() {
    auto ui = make_shared<MemoryUI>();
    auto board = make_shared<MemoryBoard>();

    cout << "\n--- Memory Tic-Tac-Toe ---\n";
    cout << "Note: Every mark turns into '?' right after you play it!\n\n";

    auto players = ui->setup_players();
    GameEngine<char> engine(board, players, ui);
    engine.run();

    cout << "\nActual board at the end:\n";
    ui->display_board_matrix(board->get_board_matrix());
}