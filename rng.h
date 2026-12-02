
#ifndef RNG_H
#define RNG_H

#include <stdint.h>

// Stores the current state of the random number generator.
typedef struct
{
    uint32_t state;
} RandomGenerator;

void InitializeRandom(RandomGenerator *rng, uint32_t seed);
uint32_t NextRandom(RandomGenerator *rng);

#endif
