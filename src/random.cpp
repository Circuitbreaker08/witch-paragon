#include <random>

#include "../include/random.hpp"

bool roll(int random, int chance_numerator, int chance_denominator) {
    return (random % chance_denominator) < chance_numerator;
}

bool roll(std::mt19937 &randomizer, int chance_numerator, int chance_denominator) {
    return roll(randomizer(), chance_numerator, chance_denominator);
}

int chain_roll(std::mt19937 &randomizer, int chance_numerator, int chance_denominator) {
    int count = 0;
    while (true) {
        if(roll(randomizer(), chance_numerator, chance_denominator)) {
            count++;
        } else {
            return count;
        }
    }
}

int chain_roll(std::mt19937 &randomizer, int chance_numerator, int chance_denominator, int limit) {
    int count = 0;
    while (true) {
        if(roll(randomizer(), chance_numerator, chance_denominator)) {
            count++;
            if (count >= limit) {
                return count;
            }
        } else {
            return count;
        }
    }
}

int int_range(int random, int min, int max) {
    return (random % (max - min)) + min;
}

int int_range(std::mt19937 &randomizer, int min, int max) {
    return int_range(randomizer(), min, max);
}