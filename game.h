#pragma once
#include <set>
#include <vector>

enum GuessResult {
    Seen,
    TooLow,
    TooHigh,
    Correct,
    OutOfRange,
};

GuessResult evaluate_guess(int guess, int answer, int min, int max, const std::set<int>& seen);

struct GameState {
    int num;
    int attempts;
    double score;
};

struct ScoreEntry {
    int attempts;
    double score;
};

void add_score(std::vector<ScoreEntry>& score_entries, ScoreEntry entry);

const ScoreEntry* best_score(const std::vector<ScoreEntry>& score_entries);
