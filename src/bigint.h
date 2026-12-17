#ifndef BIGINT_H
#define BIGINT_H

#include <cstdint>
#include <string>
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

// Removes leading zero limbs and normalizes zero to {limbs={}, sign=0}.
void trim(BigInt& a);

// Compares |a| and |b|: returns -1 if |a| < |b|, 0 if |a| == |b|, +1 if |a| > |b|.
int compare_abs(const BigInt& a, const BigInt& b);

// Converts a decimal string (with optional leading '-' or '+') to BigInt.
BigInt from_string(const std::string& s);

// Converts a BigInt to its decimal string representation.
std::string to_string(const BigInt& a);

// Converts an unsigned 64-bit integer to BigInt.
BigInt from_uint64(uint64_t v);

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
