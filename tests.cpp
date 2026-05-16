#include <cassert>
#include <vector>

#include "game.h"

void test_evaluate_guess_returns_too_low() {
    assert(evaluate_guess(40, 50, 1, 100, {}) == TooLow);
}

void test_evaluate_guess_returns_too_high() {
    assert(evaluate_guess(60, 50, 1, 100, {}) == TooHigh);
}

void test_evaluate_guess_returns_correct() {
    assert(evaluate_guess(50, 50, 1, 100, {}) == Correct);
}

void test_evaluate_guess_rejects_out_of_range_values() {
    assert(evaluate_guess(0, 50, 1, 100, {}) == OutOfRange);
    assert(evaluate_guess(101, 50, 1, 100, {}) == OutOfRange);
}

void test_evaluate_guess_returns_seen() {
    std::set<int> seen {1};
    assert(evaluate_guess(1, 50, 1, 100, seen) == Seen);
}

void test_add_score_appends_score_entry() {
    std::vector<ScoreEntry> scores;

    add_score(scores, ScoreEntry{3, 30.0});

    assert(scores.size() == 1);
    assert(scores[0].attempts == 3);
    assert(scores[0].score == 30.0);
}

void test_best_score_returns_null_when_scores_are_empty() {
    const std::vector<ScoreEntry> scores;

    assert(best_score(scores) == nullptr);
}

void test_best_score_returns_highest_score_entry() {
    const std::vector<ScoreEntry> scores{
        {5, 10.0},
        {2, 40.0},
        {8, 4.0},
    };

    const ScoreEntry* best = best_score(scores);
    assert(best != nullptr);
    assert(best->score == 40.0);
    assert(best->attempts == 2);
}

int main() {
    test_evaluate_guess_returns_too_low();
    test_evaluate_guess_returns_too_high();
    test_evaluate_guess_returns_correct();
    test_evaluate_guess_rejects_out_of_range_values();
    test_evaluate_guess_returns_seen();
    test_add_score_appends_score_entry();
    test_best_score_returns_null_when_scores_are_empty();
    test_best_score_returns_highest_score_entry();
}
