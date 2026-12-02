#include "rng.h"

void InitializeRandom(RandomGenerator *rng, uint32_t seed)
{
    // Zero is an invalid state for xorshift32.
    // xorshift32 cannot use zero as its internal state, because zero would produce zero forever
    if (seed == 0)
    {
        seed = 1;
    }

    rng->state = seed;
}

uint32_t NextRandom(RandomGenerator *rng)
{
    uint32_t value = rng->state;

    // xorshift32: deterministic 32-bit state transition.
    // ^ — bitwise XOR  << — left bit shift  >> — right bit shift
    value = value ^ (value << 13);
    value = value ^ (value >> 17);
    value = value ^ (value << 5);

    rng->state = value;

    return value;
}
