#pragma once

#include "BoardGame_Framework.h"
#include <vector>
#include <string>
#include <array>
#include <memory>
#include <optional>
#include <unordered_set>

class WordBoard : public bgf::Board<char> {
private:
    std::unordered_set<std::string> dict;
    void load_dict(const std::string& filename);
    bool check_word(char a, char b, char c) const;

public:
    WordBoard(const std::string& dict_file = "dic.txt");

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool has_valid_word() const;
    const std::unordered_set<std::string>& get_dict() const { return dict; }

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class WordUI : public bgf::ConsoleUI<char> {
public:
    WordUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

void run_word_game();

// --- Smart AI (Bonus) ---
class WordAIPlayer : public bgf::Player<char> {
private:
    bool opponent_can_win(WordBoard& sim) const;
    int count_line_matches(const WordBoard& sim, char a, char b, char c) const;
    int score_move(const WordBoard& sim, int r, int c) const;

public:
    WordAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};