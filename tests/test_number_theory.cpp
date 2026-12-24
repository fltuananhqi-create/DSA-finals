#include "../src/bigint.h"
#include "../src/number_theory.h"

#include <cassert>
#include <chrono>
#include <iostream>
#include <random>
#include <vector>

int main() {
    const uint64_t MR_SEED = 25110008ULL;
    const int MR_ROUNDS = 20;

    std::cout << "=== Week 3: Number Theory & Miller-Rabin Tests ===\n";
    std::cout << "Random Seed: " << MR_SEED << "\n";
    std::cout << "Base Schedule: deterministic {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37} + "
              << MR_ROUNDS << " random rounds\n\n";

    // 1. gcd, extended_gcd, modinv
    {
        assert(to_string(gcd(from_string("48"), from_string("18"))) == "6");
        assert(to_string(modinv(from_string("3"), from_string("11"))) == "4");
        assert(to_string(modinv(from_string("17"), from_string("3120"))) == "2753");
        std::cout << "[PASS] gcd, extended_gcd, modinv\n";
    }

    // 2. Edge & adversarial cases
    auto t0 = std::chrono::high_resolution_clock::now();
    {
        assert(!is_prime_miller_rabin(from_string("-7"), MR_ROUNDS, MR_SEED));
        assert(!is_prime_miller_rabin(from_string("0"), MR_ROUNDS, MR_SEED));
        assert(!is_prime_miller_rabin(from_string("1"), MR_ROUNDS, MR_SEED));
        assert(is_prime_miller_rabin(from_string("2"), MR_ROUNDS, MR_SEED));
        assert(is_prime_miller_rabin(from_string("3"), MR_ROUNDS, MR_SEED));
        assert(!is_prime_miller_rabin(from_string("4"), MR_ROUNDS, MR_SEED));
        assert(!is_prime_miller_rabin(from_string("100"), MR_ROUNDS, MR_SEED));

        // Carmichael numbers (pseudoprimes that fool Fermat's test)
        assert(!is_prime_miller_rabin(from_string("561"), MR_ROUNDS, MR_SEED));
        assert(!is_prime_miller_rabin(from_string("1105"), MR_ROUNDS, MR_SEED));
        assert(!is_prime_miller_rabin(from_string("1729"), MR_ROUNDS, MR_SEED));
        assert(!is_prime_miller_rabin(from_string("2465"), MR_ROUNDS, MR_SEED));

        // Known large primes (Mersenne M61 = 2^61 - 1, M89 = 2^89 - 1, M107 = 2^107 - 1)
        assert(is_prime_miller_rabin(from_string("2305843009213693951"), MR_ROUNDS, MR_SEED));
        assert(is_prime_miller_rabin(from_string("618970019642690137449562111"), MR_ROUNDS, MR_SEED));
        assert(is_prime_miller_rabin(from_string("162259276829213363391578010288127"), MR_ROUNDS, MR_SEED));
    }
    auto t1 = std::chrono::high_resolution_clock::now();
    double edge_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
    std::cout << "[PASS] Edge cases, Carmichael numbers (561, 1105, 1729, 2465), and Mersenne primes ("
              << edge_ms << " ms)\n\n";

    // 3. Optimization Benchmark: Small-prime trial division sieve (<= 97) vs No sieve
    const int NUM_CANDIDATES = 200;
    std::mt19937_64 rng_nosieve(MR_SEED);
    std::vector<BigInt> candidates;
    candidates.reserve(NUM_CANDIDATES);
    for (int i = 0; i < NUM_CANDIDATES; ++i) {
        BigInt c = random_bigint_bits(128, rng_nosieve);
        c.limbs[0] |= 1U;
        candidates.push_back(c);
    }

    auto b0 = std::chrono::high_resolution_clock::now();
    int primes_no_sieve = 0;
    for (const auto& c : candidates) {
        if (is_prime_miller_rabin(c, MR_ROUNDS, MR_SEED, false)) ++primes_no_sieve;
    }
    auto b1 = std::chrono::high_resolution_clock::now();
    double no_sieve_ms = std::chrono::duration<double, std::milli>(b1 - b0).count();

    auto s0 = std::chrono::high_resolution_clock::now();
    int primes_sieve = 0;
    for (const auto& c : candidates) {
        if (is_prime_miller_rabin(c, MR_ROUNDS, MR_SEED, true)) ++primes_sieve;
    }
    auto s1 = std::chrono::high_resolution_clock::now();
    double sieve_ms = std::chrono::duration<double, std::milli>(s1 - s0).count();

    assert(primes_no_sieve == primes_sieve);
    std::cout << "=== Optimization Comparison (200x 128-bit odd candidates) ===\n";
    std::cout << "Before (no small-prime sieve): " << no_sieve_ms << " ms\n";
    std::cout << "After  (small-prime sieve <=97): " << sieve_ms << " ms\n";
    std::cout << "Speedup: " << (no_sieve_ms / sieve_ms) << "x (KEPT)\n";

    return 0;
}
