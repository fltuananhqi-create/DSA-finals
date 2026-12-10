#ifndef BIGINT_H
#define BIGINT_H

#include <cstdint>
#include <utility>
#include <vector>

/**
 * Multiple-precision integer representation.
 * - limbs: digits in base 2^32, stored in little-endian order
 *          (limbs[0] holds the least significant 32 bits).
 * - sign : +1 for positive, -1 for negative, 0 for zero.
 */
struct BigInt {
    std::vector<uint32_t> limbs;
    int sign;
};

// Returns the sum a + b.
BigInt add(const BigInt& a, const BigInt& b);

// Returns the difference a - b.
BigInt sub(const BigInt& a, const BigInt& b);

// Returns the product a * b using classical O(n^2) multiplication.
BigInt mul(const BigInt& a, const BigInt& b);

// Divides a by b and returns the pair (quotient, remainder).
std::pair<BigInt, BigInt> div_mod(const BigInt& a, const BigInt& b);

// Computes (base^exp) mod mod using square-and-multiply.
BigInt modpow(const BigInt& base, const BigInt& exp, const BigInt& mod);

// Tests whether n is prime using Miller-Rabin with small deterministic bases and random rounds.
bool is_prime_miller_rabin(const BigInt& n, int rounds = 20);

#endif // BIGINT_H
