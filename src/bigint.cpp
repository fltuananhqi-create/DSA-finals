#include "bigint.h"

#include <algorithm>
#include <cctype>
#include <stdexcept>

namespace {

constexpr uint64_t BASE = 1ULL << 32;

// Adds magnitudes |a| + |b| assuming both are non-negative.
BigInt add_abs(const BigInt& a, const BigInt& b) {
    BigInt res;
    res.sign = 1;
    const size_t n = std::max(a.limbs.size(), b.limbs.size());
    res.limbs.resize(n, 0);

    uint64_t carry = 0;
    for (size_t i = 0; i < n; ++i) {
        uint64_t sum = carry;
        if (i < a.limbs.size()) sum += a.limbs[i];
        if (i < b.limbs.size()) sum += b.limbs[i];
        res.limbs[i] = static_cast<uint32_t>(sum & 0xFFFFFFFFULL);
        carry = sum >> 32;
    }
    if (carry > 0) {
        res.limbs.push_back(static_cast<uint32_t>(carry));
    }
    trim(res);
    return res;
}

// Subtracts magnitudes |a| - |b|, assuming |a| >= |b|.
BigInt sub_abs(const BigInt& a, const BigInt& b) {
    BigInt res;
    res.sign = 1;
    res.limbs.resize(a.limbs.size(), 0);

    int64_t borrow = 0;
    for (size_t i = 0; i < a.limbs.size(); ++i) {
        int64_t diff = static_cast<int64_t>(a.limbs[i]) - borrow;
        if (i < b.limbs.size()) {
            diff -= static_cast<int64_t>(b.limbs[i]);
        }
        if (diff < 0) {
            diff += static_cast<int64_t>(BASE);
            borrow = 1;
        } else {
            borrow = 0;
        }
        res.limbs[i] = static_cast<uint32_t>(diff);
    }
    trim(res);
    return res;
}

// Divides |a| by a single non-zero 32-bit limb d. Returns (quotient, remainder).
std::pair<BigInt, uint32_t> div_mod_limb(const BigInt& a, uint32_t d) {
    if (d == 0) {
        throw std::invalid_argument("Division by zero");
    }
    if (a.sign == 0) {
        return {BigInt{{}, 0}, 0};
    }

    BigInt q;
    q.sign = 1;
    q.limbs.resize(a.limbs.size(), 0);

    uint64_t rem = 0;
    for (size_t i = a.limbs.size(); i-- > 0;) {
        uint64_t cur = (rem << 32) | a.limbs[i];
        q.limbs[i] = static_cast<uint32_t>(cur / d);
        rem = cur % d;
    }
    trim(q);
    return {q, static_cast<uint32_t>(rem)};
}

// Multiplies |a| by a single 32-bit limb d.
BigInt mul_limb(const BigInt& a, uint32_t d) {
    if (a.sign == 0 || d == 0) {
        return BigInt{{}, 0};
    }
    BigInt res;
    res.sign = 1;
    res.limbs.resize(a.limbs.size(), 0);
    uint64_t carry = 0;
    for (size_t i = 0; i < a.limbs.size(); ++i) {
        uint64_t prod = static_cast<uint64_t>(a.limbs[i]) * d + carry;
        res.limbs[i] = static_cast<uint32_t>(prod & 0xFFFFFFFFULL);
        carry = prod >> 32;
    }
    if (carry > 0) {
        res.limbs.push_back(static_cast<uint32_t>(carry));
    }
    trim(res);
    return res;
}

// Shifts |a| left by `bits` (0 <= bits < 32).
BigInt shl_bits(const BigInt& a, int bits) {
    if (a.sign == 0 || bits == 0) {
        BigInt r = a;
        if (r.sign != 0) r.sign = 1;
        return r;
    }
    BigInt res;
    res.sign = 1;
    res.limbs.resize(a.limbs.size(), 0);
    uint32_t carry = 0;
    for (size_t i = 0; i < a.limbs.size(); ++i) {
        uint32_t cur = a.limbs[i];
        res.limbs[i] = (cur << bits) | carry;
        carry = cur >> (32 - bits);
    }
    if (carry > 0) {
        res.limbs.push_back(carry);
    }
    trim(res);
    return res;
}

// Shifts |a| right by `bits` (0 <= bits < 32).
BigInt shr_bits(const BigInt& a, int bits) {
    if (a.sign == 0 || bits == 0) {
        BigInt r = a;
        if (r.sign != 0) r.sign = 1;
        return r;
    }
    BigInt res;
    res.sign = 1;
    res.limbs.resize(a.limbs.size(), 0);
    uint32_t carry = 0;
    for (size_t i = a.limbs.size(); i-- > 0;) {
        uint32_t cur = a.limbs[i];
        res.limbs[i] = (cur >> bits) | carry;
        carry = cur << (32 - bits);
    }
    trim(res);
    return res;
}

// Counts leading zeros of a non-zero 32-bit unsigned integer.
int clz32(uint32_t x) {
    int n = 0;
    if ((x & 0xFFFF0000U) == 0) { n += 16; x <<= 16; }
    if ((x & 0xFF000000U) == 0) { n += 8;  x <<= 8;  }
    if ((x & 0xF0000000U) == 0) { n += 4;  x <<= 4;  }
    if ((x & 0xC0000000U) == 0) { n += 2;  x <<= 2;  }
    if ((x & 0x80000000U) == 0) { n += 1; }
    return n;
}

// Knuth's Algorithm D for non-negative |u| >= |v|, with v.limbs.size() >= 2.
std::pair<BigInt, BigInt> div_mod_knuth(const BigInt& u_in, const BigInt& v_in) {
    const size_t n = v_in.limbs.size();
    const size_t m = u_in.limbs.size() - n;

    // D1: Normalize so that the MSB of v[n-1] is 1.
    const int shift = clz32(v_in.limbs[n - 1]);
    BigInt u = shl_bits(u_in, shift);
    BigInt v = shl_bits(v_in, shift);
    if (u.limbs.size() <= m + n) {
        u.limbs.resize(m + n + 1, 0);
    }

    BigInt q;
    q.sign = 1;
    q.limbs.assign(m + 1, 0);

    const uint64_t v1 = v.limbs[n - 1];
    const uint64_t v2 = v.limbs[n - 2];

    // D2-D7: Main loop from j = m down to 0.
    for (size_t j = m + 1; j-- > 0;) {
        // D3: Estimate trial quotient qhat.
        uint64_t u_hi = (static_cast<uint64_t>(u.limbs[j + n]) << 32) | u.limbs[j + n - 1];
        uint64_t qhat = u_hi / v1;
        uint64_t rhat = u_hi % v1;

        while (qhat >= BASE || (qhat * v2 > (rhat << 32) + u.limbs[j + n - 2])) {
            --qhat;
            rhat += v1;
            if (rhat >= BASE) {
                break;
            }
        }

        // D4: Multiply and subtract: u[j..j+n] -= qhat * v[0..n-1].
        uint64_t borrow = 0;
        for (size_t i = 0; i < n; ++i) {
            uint64_t p = qhat * v.limbs[i];
            uint64_t sub_amt = (p & 0xFFFFFFFFULL) + borrow;
            uint64_t lo = sub_amt & 0xFFFFFFFFULL;
            uint64_t hi = sub_amt >> 32;
            uint64_t cur = static_cast<uint64_t>(u.limbs[j + i]);
            uint64_t extra_borrow = 0;
            if (cur < lo) {
                cur += BASE;
                extra_borrow = 1;
            }
            u.limbs[j + i] = static_cast<uint32_t>(cur - lo);
            borrow = (p >> 32) + hi + extra_borrow;
        }
        int64_t final_sub = static_cast<int64_t>(u.limbs[j + n]) - static_cast<int64_t>(borrow);
        u.limbs[j + n] = static_cast<uint32_t>(final_sub & 0xFFFFFFFFLL);

        // D5: Test remainder; if negative, qhat was 1 too large.
        q.limbs[j] = static_cast<uint32_t>(qhat);
        if (final_sub < 0) {
            // D6: Add back v[0..n-1] to u[j..j+n].
            --q.limbs[j];
            uint64_t carry = 0;
            for (size_t i = 0; i < n; ++i) {
                uint64_t sum = static_cast<uint64_t>(u.limbs[j + i]) + v.limbs[i] + carry;
                u.limbs[j + i] = static_cast<uint32_t>(sum & 0xFFFFFFFFULL);
                carry = sum >> 32;
            }
            u.limbs[j + n] = static_cast<uint32_t>(static_cast<uint64_t>(u.limbs[j + n]) + carry);
        }
    }

    // D8: Unnormalize remainder.
    u.limbs.resize(n);
    u.sign = 1;
    trim(u);
    BigInt rem = shr_bits(u, shift);
    trim(q);
    trim(rem);
    return {q, rem};
}

} // namespace

void trim(BigInt& a) {
    while (!a.limbs.empty() && a.limbs.back() == 0) {
        a.limbs.pop_back();
    }
    if (a.limbs.empty()) {
        a.sign = 0;
    }
}

int compare_abs(const BigInt& a, const BigInt& b) {
    if (a.limbs.size() != b.limbs.size()) {
        return (a.limbs.size() < b.limbs.size()) ? -1 : 1;
    }
    for (size_t i = a.limbs.size(); i-- > 0;) {
        if (a.limbs[i] != b.limbs[i]) {
            return (a.limbs[i] < b.limbs[i]) ? -1 : 1;
        }
    }
    return 0;
}

BigInt from_uint64(uint64_t v) {
    if (v == 0) {
        return BigInt{{}, 0};
    }
    BigInt res;
    res.sign = 1;
    res.limbs.push_back(static_cast<uint32_t>(v & 0xFFFFFFFFULL));
    if (v >> 32) {
        res.limbs.push_back(static_cast<uint32_t>(v >> 32));
    }
    return res;
}

BigInt from_string(const std::string& s) {
    if (s.empty()) {
        throw std::invalid_argument("Empty string");
    }
    size_t idx = 0;
    int sign = 1;
    if (s[idx] == '-') {
        sign = -1;
        ++idx;
    } else if (s[idx] == '+') {
        ++idx;
    }
    if (idx >= s.size()) {
        throw std::invalid_argument("Invalid BigInt string");
    }

    BigInt res{{}, 0};
    // Process in chunks of 9 decimal digits (10^9 < 2^32) for efficiency.
    while (idx < s.size()) {
        uint32_t chunk = 0;
        uint32_t pow10 = 1;
        int count = 0;
        while (idx < s.size() && count < 9) {
            if (!std::isdigit(static_cast<unsigned char>(s[idx]))) {
                throw std::invalid_argument("Non-digit character in BigInt string");
            }
            chunk = chunk * 10 + static_cast<uint32_t>(s[idx] - '0');
            pow10 *= 10;
            ++idx;
            ++count;
        }
        res = mul_limb(res, pow10);
        if (chunk > 0) {
            res = add_abs(res, from_uint64(chunk));
        }
    }
    if (res.sign != 0) {
        res.sign = sign;
    }
    trim(res);
    return res;
}

std::string to_string(const BigInt& a) {
    if (a.sign == 0 || a.limbs.empty()) {
        return "0";
    }
    BigInt tmp = a;
    tmp.sign = 1;
    std::string digits;
    while (tmp.sign != 0) {
        auto [q, rem] = div_mod_limb(tmp, 1000000000U);
        tmp = q;
        std::string chunk = std::to_string(rem);
        if (tmp.sign != 0 && chunk.size() < 9) {
            chunk = std::string(9 - chunk.size(), '0') + chunk;
        }
        std::reverse(chunk.begin(), chunk.end());
        digits += chunk;
    }
    if (a.sign < 0) {
        digits.push_back('-');
    }
    std::reverse(digits.begin(), digits.end());
    return digits;
}

BigInt add(const BigInt& a, const BigInt& b) {
    if (a.sign == 0) return b;
    if (b.sign == 0) return a;

    if (a.sign == b.sign) {
        BigInt res = add_abs(a, b);
        res.sign = a.sign;
        return res;
    }

    int cmp = compare_abs(a, b);
    if (cmp == 0) {
        return BigInt{{}, 0};
    }
    if (cmp > 0) {
        BigInt res = sub_abs(a, b);
        res.sign = a.sign;
        return res;
    } else {
        BigInt res = sub_abs(b, a);
        res.sign = b.sign;
        return res;
    }
}

BigInt sub(const BigInt& a, const BigInt& b) {
    if (b.sign == 0) return a;
    BigInt neg_b = b;
    neg_b.sign = -b.sign;
    return add(a, neg_b);
}

BigInt mul(const BigInt& a, const BigInt& b) {
    if (a.sign == 0 || b.sign == 0) {
        return BigInt{{}, 0};
    }
    BigInt res;
    res.sign = a.sign * b.sign;
    res.limbs.assign(a.limbs.size() + b.limbs.size(), 0);

    for (size_t i = 0; i < a.limbs.size(); ++i) {
        uint64_t carry = 0;
        for (size_t j = 0; j < b.limbs.size(); ++j) {
            uint64_t prod = static_cast<uint64_t>(a.limbs[i]) * b.limbs[j]
                          + res.limbs[i + j] + carry;
            res.limbs[i + j] = static_cast<uint32_t>(prod & 0xFFFFFFFFULL);
            carry = prod >> 32;
        }
        res.limbs[i + b.limbs.size()] += static_cast<uint32_t>(carry);
    }
    trim(res);
    return res;
}

std::pair<BigInt, BigInt> div_mod(const BigInt& a, const BigInt& b) {
    if (b.sign == 0 || b.limbs.empty()) {
        throw std::invalid_argument("Division by zero");
    }
    if (a.sign == 0 || a.limbs.empty()) {
        return {BigInt{{}, 0}, BigInt{{}, 0}};
    }

    int cmp = compare_abs(a, b);
    if (cmp < 0) {
        return {BigInt{{}, 0}, a};
    }
    if (cmp == 0) {
        return {BigInt{{1}, a.sign * b.sign}, BigInt{{}, 0}};
    }

    BigInt q, r;
    if (b.limbs.size() == 1) {
        auto [q_abs, r_limb] = div_mod_limb(a, b.limbs[0]);
        q = q_abs;
        r = (r_limb == 0) ? BigInt{{}, 0} : BigInt{{r_limb}, 1};
    } else {
        auto [q_abs, r_abs] = div_mod_knuth(a, b);
        q = q_abs;
        r = r_abs;
    }

    // Truncated division toward zero: a = q * b + r, sign(r) == sign(a).
    if (q.sign != 0) q.sign = a.sign * b.sign;
    if (r.sign != 0) r.sign = a.sign;
    trim(q);
    trim(r);
    return {q, r};
}

BigInt modpow(const BigInt& base, const BigInt& exp, const BigInt& mod) {
    if (mod.sign <= 0 || mod.limbs.empty()) {
        throw std::invalid_argument("Modulus must be positive");
    }
    if (exp.sign < 0) {
        throw std::invalid_argument("Negative exponent not supported in modpow");
    }
    if (mod.limbs.size() == 1 && mod.limbs[0] == 1) {
        return BigInt{{}, 0};
    }
    if (exp.sign == 0) {
        return BigInt{{1}, 1};
    }

    // Reduce base modulo mod (handle negative base cleanly).
    BigInt b = div_mod(base, mod).second;
    if (b.sign < 0) {
        b = add(b, mod);
    }

    BigInt result{{1}, 1};

    // Square-and-multiply scanning bits of exp from MSB to LSB.
    for (size_t i = exp.limbs.size(); i-- > 0;) {
        uint32_t limb = exp.limbs[i];
        int start_bit = (i == exp.limbs.size() - 1) ? (31 - clz32(limb)) : 31;
        for (int bit = start_bit; bit >= 0; --bit) {
            result = div_mod(mul(result, result), mod).second;
            if ((limb >> bit) & 1U) {
                result = div_mod(mul(result, b), mod).second;
            }
        }
    }
    trim(result);
    return result;
}
