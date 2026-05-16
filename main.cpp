#include <iostream>
#include <random>
#include <csignal>
#include <format>
#include <cerrno>
#include <poll.h>
#include <set>
#include <sstream>
#include <string>
#include <unistd.h>

#include "game.h"

volatile std::sig_atomic_t shutdown_requested = 0;

void handle_signal(int _) {
    shutdown_requested = 1;
}

int get_random_number(const int min, const int max) {
    static std::mt19937 rng{std::random_device{}()};
    std::uniform_int_distribution distribution(min, max);
    return distribution(rng);
}

void print_starting_message(const int min, const int max) {
    std::cout << std::format("What number am I thinking of, between {} and {}?", min, max) << std::endl;
}

enum class InputStatus {
    Guess,
    Invalid,
    Closed,
};

InputStatus read_guess(int& guess) {
    while (!shutdown_requested) {
        pollfd input{
            .fd = STDIN_FILENO,
            .events = POLLIN,
            .revents = 0,
        };

        const int result = poll(&input, 1, 250);

        if (result == -1) {
            if (errno == EINTR) {
                continue;
            }

            std::cerr << "Failed while waiting for input." << std::endl;
            return InputStatus::Closed;
        }

        if (result == 0) {
            continue;
        }

        if (input.revents & (POLLERR | POLLHUP | POLLNVAL)) {
            return InputStatus::Closed;
        }

        if (input.revents & POLLIN) {
            std::string line;
            if (!std::getline(std::cin, line)) {
                return InputStatus::Closed;
            }

            std::istringstream stream(line);
            if (stream >> guess) {
                return InputStatus::Guess;
            }

            return InputStatus::Invalid;
        }
    }

    return InputStatus::Closed;
}

int main() {
    std::signal(SIGINT, handle_signal);
    std::signal(SIGTERM, handle_signal);

    std::vector<ScoreEntry> high_scores;

    constexpr int min = 1;
    constexpr int max = 100;

    print_starting_message(min, max);

    auto [num, attempts, score] = GameState{get_random_number(min, max), 0, 0.0};
    std::set<int> seen;

    while (!shutdown_requested) {
        int guess = 0;
        bool correct = false;

        const InputStatus input_status = read_guess(guess);
        if (input_status == InputStatus::Closed) {
            break;
        }
        if (input_status == InputStatus::Invalid) {
            continue;
        }

        switch (evaluate_guess(guess, num, min, max, seen)) {
            case Seen:
                std::cout << std::format("You've already guessed {}, try something else!", guess) << std::endl;
                continue;
            case TooLow:
                std::cout << "Too low!" << std::endl;
                break;
            case TooHigh:
                std::cout << "Too high!" << std::endl;
                break;
            case OutOfRange:
                std::cout << std::format("Please enter a number between {} and {}.", min, max) << std::endl;
                continue;
            case Correct:
                correct = true;
                break;
        }

        seen.insert(guess);
        ++attempts;

        if (!correct) {
            continue;
        }

        if (attempts <= 5) {
            std::cout << "Number guessed in 5 attempts or fewer, nice job!" << std::endl;
            score += (6 - attempts) * 10.0;
        } else {
            std::cout << std::format("Number guessed after {} attempts.", attempts) << std::endl;
            score += 2.0;
        }
        
        add_score(high_scores, ScoreEntry{attempts, score});

        std::cout << std::format("You guessed it! The number was {}, Score: {} - Lets play again!", guess, score) << std::endl;

        auto* best = best_score(high_scores);

        std::cout << std::format("Best Score: {} - attempts: {}", best->score, best->attempts) << std::endl;

        num = get_random_number(min, max);
        attempts = 0;
        seen.clear();

        print_starting_message(min, max);
    }

    std::cout << "\nShutting down..." << std::endl;
    return 0;
}
