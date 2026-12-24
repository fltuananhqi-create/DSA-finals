#include "number_theory.h"

#include <array>
#include <stdexcept>

namespace {

constexpr std::array<uint32_t, 12> DETERMINISTIC_BASES = {
    2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37
};

constexpr std::array<uint32_t, 25> SMALL_PRIMES = {
    2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41,
    43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97
};

BigInt abs_val(const BigInt& a) {
    BigInt r = a;
    if (r.sign < 0) r.sign = 1;
    return r;
}

bool is_even(const BigInt& a) {
    if (a.sign == 0 || a.limbs.empty()) return true;
    return (a.limbs[0] & 1U) == 0;
}

// Divides |a| by 2 in-place (right shift by 1 bit).
void div2_inplace(BigInt& a) {
    if (a.sign == 0 || a.limbs.empty()) return;
    uint32_t carry = 0;
    for (size_t i = a.limbs.size(); i-- > 0;) {
        uint32_t cur = a.limbs[i];
        a.limbs[i] = (cur >> 1) | (carry << 31);
        carry = cur & 1U;
    }
    trim(a);
}

// Generates a random BigInt in [2, n - 2] assuming n >= 5.
BigInt random_base_in_range(const BigInt& n, std::mt19937_64& rng) {
    const BigInt two = from_uint64(2);
    const BigInt n_minus_3 = sub(n, from_uint64(3)); // range size - 1
    const size_t num_limbs = n.limbs.size();

    while (true) {
        BigInt r;
        r.sign = 1;
        r.limbs.resize(num_limbs, 0);
        for (size_t i = 0; i < num_limbs; ++i) {
            r.limbs[i] = static_cast<uint32_t>(rng() & 0xFFFFFFFFULL);
        }
        trim(r);
        if (r.sign == 0) continue;
        // Reduce modulo (n - 3) and add 2 -> [2, n - 2]
        BigInt rem = div_mod(r, n_minus_3).second;
        return add(rem, two);
    }
}

bool miller_rabin_witness(const BigInt& a, const BigInt& n,
                          const BigInt& d, int s, const BigInt& n_minus_1) {
    BigInt x = modpow(a, d, n);
    const BigInt one = from_uint64(1);
    if (compare_abs(x, one) == 0 || compare_abs(x, n_minus_1) == 0) {
        return false; // not a witness (probably prime)
    }
    for (int r = 1; r < s; ++r) {
        x = div_mod(mul(x, x), n).second;
        if (compare_abs(x, n_minus_1) == 0) {
            return false; // not a witness
        }
    }
    return true; // composite witness
}

} // namespace

BigInt gcd(const BigInt& a, const BigInt& b) {
    BigInt x = abs_val(a);
    BigInt y = abs_val(b);
    while (y.sign != 0) {
        BigInt r = div_mod(x, y).second;
        x = y;
        y = r;
    }
    return x;
}

std::tuple<BigInt, BigInt, BigInt> extended_gcd(const BigInt& a, const BigInt& b) {
    BigInt old_r = abs_val(a);
    BigInt r = abs_val(b);
    BigInt old_s = from_uint64(1);
    BigInt s = from_uint64(0);
    BigInt old_t = from_uint64(0);
    BigInt t = from_uint64(1);

    while (r.sign != 0) {
        auto [q, rem] = div_mod(old_r, r);
        old_r = r;
        r = rem;

        BigInt next_s = sub(old_s, mul(q, s));
        old_s = s;
        s = next_s;

        BigInt next_t = sub(old_t, mul(q, t));
        old_t = t;
        t = next_t;
    }
    return {old_r, old_s, old_t};
}

BigInt modinv(const BigInt& a, const BigInt& m) {
    if (m.sign <= 0) {
        throw std::invalid_argument("Modulus must be positive in modinv");
    }
    BigInt a_mod = div_mod(a, m).second;
    if (a_mod.sign < 0) {
        a_mod = add(a_mod, m);
    }
    auto [g, x, _] = extended_gcd(a_mod, m);
    if (g.sign != 1 || g.limbs.size() != 1 || g.limbs[0] != 1) {
        throw std::invalid_argument("Modular inverse does not exist (gcd != 1)");
    }
    BigInt res = div_mod(x, m).second;
    if (res.sign < 0) {
        res = add(res, m);
    }
    return res;
}

bool is_prime_miller_rabin(const BigInt& n,
                           int random_rounds,
                           uint64_t seed,
                           bool use_small_prime_sieve) {
    if (n.sign <= 0) return false;
    if (n.limbs.size() == 1) {
        uint32_t v = n.limbs[0];
        if (v < 2) return false;
        if (v == 2 || v == 3) return true;
    }
    if (is_even(n)) return false;

    if (use_small_prime_sieve) {
        for (uint32_t p : SMALL_PRIMES) {
            BigInt bp = from_uint64(p);
            int cmp = compare_abs(n, bp);
            if (cmp == 0) return true;
            if (cmp < 0) break;
            if (div_mod(n, bp).second.sign == 0) {
                return false;
            }
        }
    }

    // Write n - 1 = 2^s * d with d odd.
    const BigInt one = from_uint64(1);
    const BigInt n_minus_1 = sub(n, one);
    BigInt d = n_minus_1;
    int s = 0;
    while (d.sign != 0 && is_even(d)) {
        div2_inplace(d);
        ++s;
    }

    // 1. Deterministic small bases
    for (uint32_t base_val : DETERMINISTIC_BASES) {
        BigInt a = from_uint64(base_val);
        if (compare_abs(a, n) >= 0) break;
        if (miller_rabin_witness(a, n, d, s, n_minus_1)) {
            return false;
        }
    }

    // 2. Random rounds
    if (compare_abs(n, from_uint64(4)) > 0) {
        std::mt19937_64 rng(seed);
        for (int i = 0; i < random_rounds; ++i) {
            BigInt a = random_base_in_range(n, rng);
            if (miller_rabin_witness(a, n, d, s, n_minus_1)) {
                return false;
            }
        }
    }

    return true;
}

BigInt random_bigint_bits(int bits, std::mt19937_64& rng) {
    if (bits <= 0) return BigInt{{}, 0};
    const size_t num_limbs = static_cast<size_t>((bits + 31) / 32);
    BigInt res;
    res.sign = 1;
    res.limbs.resize(num_limbs, 0);
    for (size_t i = 0; i < num_limbs; ++i) {
        res.limbs[i] = static_cast<uint32_t>(rng() & 0xFFFFFFFFULL);
    }
    int top_bits = bits % 32;
    if (top_bits == 0) top_bits = 32;
    uint32_t mask = (top_bits == 32) ? 0xFFFFFFFFU : ((1U << top_bits) - 1U);
    res.limbs.back() &= mask;
    res.limbs.back() |= (1U << (top_bits - 1)); // force exact bit length
    trim(res);
    return res;
}

BigInt generate_prime_bits(int bits,
                           std::mt19937_64& rng,
                           int random_rounds,
                           bool use_small_prime_sieve) {
    if (bits < 2) {
        throw std::invalid_argument("Prime bit length must be >= 2");
    }
    while (true) {
        BigInt cand = random_bigint_bits(bits, rng);
        cand.limbs[0] |= 1U; // force odd
        uint64_t mr_seed = rng();
        if (is_prime_miller_rabin(cand, random_rounds, mr_seed, use_small_prime_sieve)) {
            return cand;
        }
    }
}
