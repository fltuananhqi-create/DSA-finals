#ifndef NUMBER_THEORY_H
#define NUMBER_THEORY_H

#include "bigint.h"
#include <cstdint>
#include <random>
#include <tuple>

// Computes greatest common divisor gcd(a, b) >= 0.
BigInt gcd(const BigInt& a, const BigInt& b);

// Extended Euclidean algorithm: returns (g, x, y) such that a*x + b*y = g = gcd(|a|, |b|).
std::tuple<BigInt, BigInt, BigInt> extended_gcd(const BigInt& a, const BigInt& b);

// Computes modular inverse of a modulo m, or throws std::invalid_argument if gcd(a, m) != 1.
BigInt modinv(const BigInt& a, const BigInt& m);

// Miller-Rabin primality test:
// - Deterministic small bases: {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}
// - Plus `random_rounds` random bases in [2, n - 2] seeded by `seed`.
// - `use_small_prime_sieve`: if true, performs trial division by small primes <= 97 first.
bool is_prime_miller_rabin(const BigInt& n,
                           int random_rounds = 20,
                           uint64_t seed = 25110008ULL,
                           bool use_small_prime_sieve = true);

// Generates a random non-negative BigInt with exact bit-length `bits` (MSB = 1).
BigInt random_bigint_bits(int bits, std::mt19937_64& rng);

// Generates a probable prime of `bits` bits using Miller-Rabin.
BigInt generate_prime_bits(int bits,
                           std::mt19937_64& rng,
                           int random_rounds = 20,
                           bool use_small_prime_sieve = true);

#endif // NUMBER_THEORY_H
