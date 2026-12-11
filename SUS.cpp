#include "SUS.h"
#include <algorithm>
#include <cctype>
#include <iostream>

SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, ' ') {}

// count all "SUS" words on the board
int SUSBoard::countSUS() const {
    int count = 0;

    for (int i = 0; i < 3; i++) {
        if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S') {
            count++;
        }
    }

    for (int j = 0; j < 3; j++) {
        if (board[0][j] == 'S' && board[1][j] == 'U' && board[2][j] == 'S') {
            count++;
        }
    }

    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') count++;
    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') count++;

    return count;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = toupper(move.get_symbol());

    if (!in_bounds(x, y) || board[x][y] != ' ' || (sym != 'S' && sym != 'U')) {
        return false;
    }

    // calculate new points added by this move
    int oldCount = countSUS();
    board[x][y] = sym;
    n_moves++;
    int newCount = countSUS();

    int points = newCount - oldCount;
    if (sym == 'S') {
        scoreS += points;
    } else {
        scoreU += points;
    }

    history.push_back({sym, points});
    return true;
}

// undo last move (used by AI)
bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == ' ' || n_moves <= 0 || history.empty()) {
        return false;
    }

    auto last = history.back();
    history.pop_back();

    if (last.first == 'S') {
        scoreS -= last.second;
    } else {
        scoreU -= last.second;
    }

    board[x][y] = ' ';
    n_moves--;
    return true;
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

int SUSBoard::get_score(char symbol) const {
    if (toupper(symbol) == 'S') return scoreS;
    return scoreU;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;
    char me = toupper(player.get_symbol());
    char opp = (me == 'S') ? 'U' : 'S';
    return get_score(me) > get_score(opp);
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;
    char me = toupper(player.get_symbol());
    char opp = (me == 'S') ? 'U' : 'S';
    return get_score(me) < get_score(opp);
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;
    return scoreS == scoreU;
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == ' ') {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

SUSUI::SUSUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char syms[2] = {'S', 'U'};

    for (int i = 0; i < 2; i++) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + syms[i] + ")";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(name);

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, syms[i]);
        } else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<SUSAIPlayer>(name, syms[i]);
        } else {
            players[i] = std::make_shared<bgf::Player<char>>(name, syms[i], bgf::PlayerType::HUMAN);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> SUSUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and column (0-2): ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}

SUSAIPlayer::SUSAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

// minimax with alpha-beta pruning
int SUSAIPlayer::minimax(SUSBoard& b, bool isMax, int alpha, int beta) const {
    char me = toupper(this->symbol);
    char opp = (me == 'S') ? 'U' : 'S';

    if (b.get_n_moves() >= 9) {
        return b.get_score(me) - b.get_score(opp);
    }

    char currentSym = isMax ? me : opp;
    std::vector<bgf::Move<char>> moves = b.get_valid_moves(currentSym);

    if (isMax) {
        int best = -100000;
        for (auto& m : moves) {
            b.update_board(m);
            int val = minimax(b, false, alpha, beta);
            b.undo_move(m);
            best = std::max(best, val);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    } else {
        int best = 100000;
        for (auto& m : moves) {
            b.update_board(m);
            int val = minimax(b, true, alpha, beta);
            b.undo_move(m);
            best = std::min(best, val);
            beta = std::min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

// pick the best move for AI
std::optional<bgf::Move<char>> SUSAIPlayer::choose_move() {
    const SUSBoard* realBoard = dynamic_cast<const SUSBoard*>(this->get_board_ptr());
    if (!realBoard) return std::nullopt;

    std::vector<bgf::Move<char>> moves = realBoard->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    SUSBoard temp = *realBoard;
    int bestScore = -100000;
    bgf::Move<char> bestMove = moves[0];

    for (auto& m : moves) {
        temp.update_board(m);
        int score = minimax(temp, false, bestScore, 100000);
        temp.undo_move(m);
        if (score > bestScore) {
            bestScore = score;
            bestMove = m;
        }
    }
    return bestMove;
}

void run_sus_game() {
    std::cout << "\n--- SUS Game (3x3) ---\n";
    auto board = std::make_shared<SUSBoard>();
    auto ui = std::make_shared<SUSUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();

    std::cout << "Final Score -> "
              << players[0]->get_name() << " (S): " << board->get_score('S')
              << " | "
              << players[1]->get_name() << " (U): " << board->get_score('U') << "\n";
}