#ifndef WITCH_RANDOM
#define WITCH_RANDOM

#include <random>

bool roll(int random, int chance_numerator, int chance_denominator);

bool roll(std::mt19937 &randomizer, int chance_numerator, int chance_denominator);

int chain_roll(std::mt19937 &randomizer, int chance_numerator, int chance_denominator);

int chain_roll(std::mt19937 &randomizer, int chance_numerator, int chance_denominator, int limit);

int int_range(int random, int min, int max);

int int_range(std::mt19937 &randomizer, int min, int max);

#endif