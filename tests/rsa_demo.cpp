#include "../src/bigint.h"
#include "../src/number_theory.h"

#include <cassert>
#include <chrono>
#include <iostream>
#include <random>
#include <vector>

static void run_rsa_demo(int key_bits, uint64_t seed, int mr_rounds, int num_messages) {
    std::cout << "\n=== RSA " << key_bits << "-bit Demo (educational - NOT for production) ===\n";
    std::cout << "PRNG Seed: " << seed << "\n";
    std::cout << "Miller-Rabin Base Schedule: {2,3,5,7,11,13,17,19,23,29,31,37} + "
              << mr_rounds << " random rounds\n";

    std::mt19937_64 rng(seed);
    int prime_bits = key_bits / 2;

    auto k0 = std::chrono::high_resolution_clock::now();
    BigInt p = generate_prime_bits(prime_bits, rng, mr_rounds, true);
    BigInt q = generate_prime_bits(prime_bits, rng, mr_rounds, true);
    while (compare_abs(p, q) == 0) {
        q = generate_prime_bits(prime_bits, rng, mr_rounds, true);
    }
    BigInt n = mul(p, q);
    BigInt phi = mul(sub(p, from_uint64(1)), sub(q, from_uint64(1)));
    BigInt e = from_uint64(65537);
    if (compare_abs(gcd(e, phi), from_uint64(1)) != 0) {
        e = from_uint64(3);
    }
    BigInt d = modinv(e, phi);
    auto k1 = std::chrono::high_resolution_clock::now();
    double keygen_ms = std::chrono::duration<double, std::milli>(k1 - k0).count();

    std::cout << "Keygen time: " << keygen_ms << " ms\n";

    double total_enc_ms = 0.0;
    double total_dec_ms = 0.0;
    int passed = 0;

    for (int i = 0; i < num_messages; ++i) {
        BigInt msg = div_mod(random_bigint_bits(key_bits - 16, rng), n).second;

        auto e0 = std::chrono::high_resolution_clock::now();
        BigInt cipher = modpow(msg, e, n);
        auto e1 = std::chrono::high_resolution_clock::now();
        total_enc_ms += std::chrono::duration<double, std::milli>(e1 - e0).count();

        auto d0 = std::chrono::high_resolution_clock::now();
        BigInt plain = modpow(cipher, d, n);
        auto d1 = std::chrono::high_resolution_clock::now();
        total_dec_ms += std::chrono::duration<double, std::milli>(d1 - d0).count();

        assert(compare_abs(msg, plain) == 0 && msg.sign == plain.sign);
        ++passed;
    }

    std::cout << "Round-trip messages: " << passed << "/" << num_messages
              << " PASSED (100%)\n";
    std::cout << "Encrypt total: " << total_enc_ms << " ms (avg "
              << (total_enc_ms / num_messages) << " ms/msg)\n";
    std::cout << "Decrypt total: " << total_dec_ms << " ms (avg "
              << (total_dec_ms / num_messages) << " ms/msg)\n";
    std::cout << "Label: educational - NOT for production\n";
}

static void run_non_rsa_app() {
    std::cout << "\n=== Non-RSA Application: Computing 2^100000 ===\n";
    auto t0 = std::chrono::high_resolution_clock::now();

    BigInt base = from_uint64(2);
    BigInt result = from_uint64(1);
    int exp = 100000;
    while (exp > 0) {
        if (exp & 1) {
            result = mul(result, base);
        }
        exp >>= 1;
        if (exp > 0) {
            base = mul(base, base);
        }
    }

    auto t1 = std::chrono::high_resolution_clock::now();
    double pow_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();

    auto s0 = std::chrono::high_resolution_clock::now();
    std::string dec = to_string(result);
    auto s1 = std::chrono::high_resolution_clock::now();
    double str_ms = std::chrono::duration<double, std::milli>(s1 - s0).count();

    std::cout << "2^100000 limbs: " << result.limbs.size() << " (decimal digits: " << dec.size() << ")\n";
    std::cout << "First 20 digits: " << dec.substr(0, 20) << "...\n";
    std::cout << "Last  20 digits: ..." << dec.substr(dec.size() - 20) << "\n";
    std::cout << "Exponentiation time: " << pow_ms << " ms\n";
    std::cout << "Decimal conversion time: " << str_ms << " ms\n";
}

int main() {
    run_rsa_demo(256, 25110008ULL, 20, 10);
    run_rsa_demo(512, 25110009ULL, 20, 10);
    run_non_rsa_app();
    return 0;
}
