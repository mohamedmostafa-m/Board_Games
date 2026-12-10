#include "5x5 Tic-Tac-Toe.h"
#include <iostream>
#include <cctype>
#include <cmath>
#include <algorithm>

FiveByFiveBoard::FiveByFiveBoard() : bgf::Board<char>(5, 5, ' ') {}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = toupper(move.get_symbol());

    if (!in_bounds(x, y) || board[x][y] != ' ' || n_moves >= 24) {
        return false;
    }

    board[x][y] = sym;
    n_moves++;
    return true;
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == ' ' || n_moves <= 0) {
        return false;
    }

    board[x][y] = ' ';
    n_moves--;
    return true;
}

int FiveByFiveBoard::count_three_in_a_row(char sym) const {
    int cnt = 0;

    // rows
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j <= 2; j++) {
            if (board[i][j] == sym && board[i][j + 1] == sym && board[i][j + 2] == sym)
                cnt++;
        }
    }

    // columns
    for (int i = 0; i <= 2; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] == sym && board[i + 1][j] == sym && board[i + 2][j] == sym)
                cnt++;
        }
    }

    // diagonals
    for (int i = 0; i <= 2; i++) {
        for (int j = 0; j <= 2; j++) {
            if (board[i][j] == sym && board[i + 1][j + 1] == sym && board[i + 2][j + 2] == sym)
                cnt++;
        }
        for (int j = 2; j < 5; j++) {
            if (board[i][j] == sym && board[i + 1][j - 1] == sym && board[i + 2][j - 2] == sym)
                cnt++;
        }
    }

    return cnt;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char me = player.get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';
    return count_three_in_a_row(me) > count_three_in_a_row(opp);
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char me = player.get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';
    return count_three_in_a_row(me) < count_three_in_a_row(opp);
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char me = player.get_symbol();
    char opp = (me == 'X') ? 'O' : 'X';
    return count_three_in_a_row(me) == count_three_in_a_row(opp);
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= 24) return moves;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] == ' ') {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }
    return moves;
}

FiveByFiveUI::FiveByFiveUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char syms[2] = { 'X', 'O' };

    for (int i = 0; i < 2; i++) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + syms[i] + ")";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(name);

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, syms[i]);
        }
        else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<FiveByFiveAIPlayer>(name, syms[i], 3);
        }
        else {
            players[i] = std::make_shared<bgf::Player<char>>(name, syms[i], bgf::PlayerType::HUMAN);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> FiveByFiveUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and column (0-4): ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}

void run_5x5_game() {
    std::cout << "\n--- 5x5 Tic-Tac-Toe ---\n";
    auto board = std::make_shared<FiveByFiveBoard>();
    auto ui = std::make_shared<FiveByFiveUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();

    std::cout << "Score -> " << players[0]->get_name() << ": " << board->count_three_in_a_row('X')
              << " | " << players[1]->get_name() << ": " << board->count_three_in_a_row('O') << "\n";
}

// --- Smart AI (Bonus) ---

FiveByFiveAIPlayer::FiveByFiveAIPlayer(std::string name, char symbol, int depth)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI), max_depth(depth) {}

int FiveByFiveAIPlayer::evaluate(const FiveByFiveBoard& b) const {
    char me = this->symbol;
    char opp = (me == 'X') ? 'O' : 'X';

    int score = (b.count_three_in_a_row(me) - b.count_three_in_a_row(opp)) * 100;

    // give higher priority to center cells
    int weights[5][5] = {
        {1, 2, 3, 2, 1},
        {2, 4, 6, 4, 2},
        {3, 6, 9, 6, 3},
        {2, 4, 6, 4, 2},
        {1, 2, 3, 2, 1}
    };

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (b.get_cell(i, j) == me) score += weights[i][j];
            else if (b.get_cell(i, j) == opp) score -= weights[i][j];
        }
    }
    return score;
}

int FiveByFiveAIPlayer::minimax(FiveByFiveBoard& b, int depth, int alpha, int beta, bool is_max) const {
    if (b.get_n_moves() >= 24 || depth == 0) {
        return evaluate(b);
    }

    char opp = (this->symbol == 'X') ? 'O' : 'X';
    char cur_sym = is_max ? this->symbol : opp;
    std::vector<bgf::Move<char>> moves = b.get_valid_moves(cur_sym);

    if (is_max) {
        int best = -1000000;
        for (int i = 0; i < (int)moves.size(); i++) {
            b.update_board(moves[i]);
            int val = minimax(b, depth - 1, alpha, beta, false);
            b.undo_move(moves[i]);

            best = std::max(best, val);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    }
    else {
        int best = 1000000;
        for (int i = 0; i < (int)moves.size(); i++) {
            b.update_board(moves[i]);
            int val = minimax(b, depth - 1, alpha, beta, true);
            b.undo_move(moves[i]);

            best = std::min(best, val);
            beta = std::min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

std::optional<bgf::Move<char>> FiveByFiveAIPlayer::choose_move() {
    const FiveByFiveBoard* real_board = dynamic_cast<const FiveByFiveBoard*>(this->get_board_ptr());
    if (!real_board) return std::nullopt;

    std::vector<bgf::Move<char>> moves = real_board->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    // check center moves first for faster pruning
    std::sort(moves.begin(), moves.end(), [](const bgf::Move<char>& a, const bgf::Move<char>& b) {
        int da = std::abs(a.get_x() - 2) + std::abs(a.get_y() - 2);
        int db = std::abs(b.get_x() - 2) + std::abs(b.get_y() - 2);
        return da < db;
    });

    FiveByFiveBoard sim = *real_board;
    int best_score = -1000000;
    bgf::Move<char> best_move = moves[0];

    for (int i = 0; i < (int)moves.size(); i++) {
        sim.update_board(moves[i]);
        int score = minimax(sim, max_depth - 1, -1000000, 1000000, false);
        sim.undo_move(moves[i]);

        if (score > best_score) {
            best_score = score;
            best_move = moves[i];
        }
    }

    return best_move;
}