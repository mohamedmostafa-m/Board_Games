#include "Four-in-a-row.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <iostream>

FourInARowBoard::FourInARowBoard() : bgf::Board<char>(6, 7, ' ') {}

// find lowest empty cell in a column
int FourInARowBoard::lowestRow(int col) const {
    if (col < 0 || col >= columns) return -1;
    for (int i = rows - 1; i >= 0; i--) {
        if (board[i][col] == ' ') return i;
    }
    return -1;
}

// check 4 in a row horizontally, vertically, or diagonally
bool FourInARowBoard::checkFour(char sym) const {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j <= columns - 4; j++) {
            if (board[i][j] == sym && board[i][j + 1] == sym &&
                board[i][j + 2] == sym && board[i][j + 3] == sym) return true;
        }
    }
    for (int i = 0; i <= rows - 4; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == sym && board[i + 1][j] == sym &&
                board[i + 2][j] == sym && board[i + 3][j] == sym) return true;
        }
    }
    for (int i = 0; i <= rows - 4; i++) {
        for (int j = 0; j <= columns - 4; j++) {
            if (board[i][j] == sym && board[i + 1][j + 1] == sym &&
                board[i + 2][j + 2] == sym && board[i + 3][j + 3] == sym) return true;
        }
    }
    for (int i = 3; i < rows; i++) {
        for (int j = 0; j <= columns - 4; j++) {
            if (board[i][j] == sym && board[i - 1][j + 1] == sym &&
                board[i - 2][j + 2] == sym && board[i - 3][j + 3] == sym) return true;
        }
    }
    return false;
}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    char sym = toupper(move.get_symbol());

    int row = lowestRow(col);
    if (row == -1 || (sym != 'X' && sym != 'O')) return false;

    board[row][col] = sym;
    n_moves++;
    return true;
}

// remove top piece from column (used by AI)
bool FourInARowBoard::undo_move(const bgf::Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col >= columns || n_moves <= 0) return false;

    for (int i = 0; i < rows; i++) {
        if (board[i][col] != ' ') {
            board[i][col] = ' ';
            n_moves--;
            return true;
        }
    }
    return false;
}

std::unique_ptr<bgf::Board<char>> FourInARowBoard::clone() const {
    return std::make_unique<FourInARowBoard>(*this);
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    char sym = toupper(player.get_symbol());
    return checkFour(sym);
}

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves >= rows * columns && !checkFour('X') && !checkFour('O');
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int j = 0; j < columns; j++) {
        int r = lowestRow(j);
        if (r != -1) moves.emplace_back(r, j, symbol);
    }
    return moves;
}

FourInARowUI::FourInARowUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char syms[2] = {'X', 'O'};

    for (int i = 0; i < 2; i++) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + syms[i] + ")";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(name);

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, syms[i]);
        } else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<FourInARowAIPlayer>(name, syms[i], 6);
        } else {
            players[i] = std::make_shared<bgf::Player<char>>(name, syms[i], bgf::PlayerType::HUMAN);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> FourInARowUI::get_human_move(const bgf::Player<char>& player) {
    int col;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter column (0-6): ";
    if (!(std::cin >> col)) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(0, col, player.get_symbol());
}

FourInARowAIPlayer::FourInARowAIPlayer(std::string name, char symbol, int depth)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI), maxDepth(depth) {}

// score a group of 4 cells
int FourInARowAIPlayer::scoreWindow(const std::array<char, 4>& window, char me, char opp) const {
    int myCount = 0, oppCount = 0, emptyCount = 0;
    for (char cell : window) {
        if (cell == me) myCount++;
        else if (cell == opp) oppCount++;
        else emptyCount++;
    }
    if (myCount == 4) return 10000;
    if (oppCount == 4) return -10000;
    if (myCount == 3 && emptyCount == 1) return 50;
    if (myCount == 2 && emptyCount == 2) return 10;
    if (oppCount == 3 && emptyCount == 1) return -80;
    if (oppCount == 2 && emptyCount == 2) return -10;
    return 0;
}

// evaluate current board state for AI
int FourInARowAIPlayer::evaluate(const FourInARowBoard& b) const {
    char me = toupper(this->symbol);
    char opp = (me == 'X') ? 'O' : 'X';
    int score = 0;

    // prefer center column
    for (int i = 0; i < 6; i++) {
        if (b.get_cell(i, 3) == me) score += 6;
        else if (b.get_cell(i, 3) == opp) score -= 6;
    }

    for (int i = 0; i < 6; i++)
        for (int j = 0; j <= 3; j++)
            score += scoreWindow({b.get_cell(i, j), b.get_cell(i, j + 1), b.get_cell(i, j + 2), b.get_cell(i, j + 3)}, me, opp);

    for (int i = 0; i <= 2; i++)
        for (int j = 0; j < 7; j++)
            score += scoreWindow({b.get_cell(i, j), b.get_cell(i + 1, j), b.get_cell(i + 2, j), b.get_cell(i + 3, j)}, me, opp);

    for (int i = 0; i <= 2; i++)
        for (int j = 0; j <= 3; j++)
            score += scoreWindow({b.get_cell(i, j), b.get_cell(i + 1, j + 1), b.get_cell(i + 2, j + 2), b.get_cell(i + 3, j + 3)}, me, opp);

    for (int i = 3; i < 6; i++)
        for (int j = 0; j <= 3; j++)
            score += scoreWindow({b.get_cell(i, j), b.get_cell(i - 1, j + 1), b.get_cell(i - 2, j + 2), b.get_cell(i - 3, j + 3)}, me, opp);

    return score;
}

// minimax with alpha-beta pruning
int FourInARowAIPlayer::minimax(FourInARowBoard& b, int depth, int alpha, int beta, bool isMax) const {
    char me = toupper(this->symbol);
    char opp = (me == 'X') ? 'O' : 'X';

    bgf::Player<char> mePlayer("me", me, bgf::PlayerType::AI);
    bgf::Player<char> oppPlayer("opp", opp, bgf::PlayerType::AI);

    if (b.is_win(mePlayer)) return 100000 + depth;
    if (b.is_win(oppPlayer)) return -100000 - depth;
    if (b.get_n_moves() >= 42) return 0;
    if (depth == 0) return evaluate(b);

    char currentSym = isMax ? me : opp;
    std::vector<bgf::Move<char>> moves = b.get_valid_moves(currentSym);

    // check middle columns first for faster pruning
    std::sort(moves.begin(), moves.end(), [](const bgf::Move<char>& a, const bgf::Move<char>& c) {
        return std::abs(a.get_y() - 3) < std::abs(c.get_y() - 3);
    });

    if (isMax) {
        int best = -1000000;
        for (auto& m : moves) {
            b.update_board(m);
            int val = minimax(b, depth - 1, alpha, beta, false);
            b.undo_move(m);
            best = std::max(best, val);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    } else {
        int best = 1000000;
        for (auto& m : moves) {
            b.update_board(m);
            int val = minimax(b, depth - 1, alpha, beta, true);
            b.undo_move(m);
            best = std::min(best, val);
            beta = std::min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

// pick the best column for AI
std::optional<bgf::Move<char>> FourInARowAIPlayer::choose_move() {
    const FourInARowBoard* realBoard = dynamic_cast<const FourInARowBoard*>(this->get_board_ptr());
    if (!realBoard) return std::nullopt;

    std::vector<bgf::Move<char>> moves = realBoard->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    std::sort(moves.begin(), moves.end(), [](const bgf::Move<char>& a, const bgf::Move<char>& c) {
        return std::abs(a.get_y() - 3) < std::abs(c.get_y() - 3);
    });

    FourInARowBoard temp = *realBoard;
    int bestScore = -1000000;
    bgf::Move<char> bestMove = moves[0];

    for (auto& m : moves) {
        temp.update_board(m);
        int score = minimax(temp, maxDepth - 1, bestScore, 1000000, false);
        temp.undo_move(m);
        if (score > bestScore) {
            bestScore = score;
            bestMove = m;
        }
    }
    return bestMove;
}

void run_four_in_a_row_game() {
    std::cout << "\n--- Four-in-a-row (6x7) ---\n";
    auto board = std::make_shared<FourInARowBoard>();
    auto ui = std::make_shared<FourInARowUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}