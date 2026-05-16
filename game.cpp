#include "game.h"

#include <algorithm>
#include <set>

GuessResult evaluate_guess(
    const int guess,
    const int answer,
    const int min,
    const int max,
    const std::set<int>& seen
) {
    if (seen.contains(guess)) {
        return Seen;
    }

    if (guess < min || guess > max) {
        return OutOfRange;
    }

    if (guess < answer) {
        return TooLow;
    }

    if (guess > answer) {
        return TooHigh;
    }

    return Correct;
}

void add_score(std::vector<ScoreEntry> &score_entries, const ScoreEntry entry) {
    score_entries.push_back(entry);
}

const ScoreEntry* best_score(const std::vector<ScoreEntry>& score_entries) {
    if (score_entries.empty()) {
        return nullptr;
    }

    return &*std::ranges::max_element(
        score_entries,
        [](const ScoreEntry& a, const ScoreEntry& b) {
            return a.score < b.score;
        }
    );
}
