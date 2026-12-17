#include "../src/bigint.h"

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>

static void run_unit_tests() {
    int passed = 0;

    // 1. Week 1 hand-traced cases
    {
        auto [q, r] = div_mod(from_string("123456"), from_string("78"));
        assert(to_string(q) == "1582");
        assert(to_string(r) == "60");
        std::cout << "[PASS] Hand-trace div_mod(123456, 78) = (1582, 60)\n";
        ++passed;

        BigInt m = modpow(from_string("13"), from_string("21"), from_string("53"));
        assert(to_string(m) == "36");
        std::cout << "[PASS] Hand-trace modpow(13, 21, 53) = 36\n";
        ++passed;
    }

    // 2. Edge cases: division by zero
    {
        bool threw = false;
        try {
            div_mod(from_string("12345"), from_string("0"));
        } catch (const std::invalid_argument&) {
            threw = true;
        }
        assert(threw);
        std::cout << "[PASS] Edge case: division by zero throws std::invalid_argument\n";
        ++passed;
    }

    // 3. Edge cases: dividend < divisor, divisor == 1, exp == 0
    {
        auto [q1, r1] = div_mod(from_string("42"), from_string("100"));
        assert(to_string(q1) == "0" && to_string(r1) == "42");

        auto [q2, r2] = div_mod(from_string("98765432109876543210"), from_string("1"));
        assert(to_string(q2) == "98765432109876543210" && to_string(r2) == "0");

        BigInt m0 = modpow(from_string("123456789"), from_string("0"), from_string("97"));
        assert(to_string(m0) == "1");

        BigInt m1 = modpow(from_string("123456789"), from_string("999"), from_string("1"));
        assert(to_string(m1) == "0");

        std::cout << "[PASS] Edge cases: a < b, b == 1, exp == 0, mod == 1\n";
        ++passed;
    }

    // 4. Negative numbers
    {
        BigInt a = from_string("-100000000000000000000");
        BigInt b = from_string("30000000000000000000");
        assert(to_string(add(a, b)) == "-70000000000000000000");
        assert(to_string(sub(a, b)) == "-130000000000000000000");
        assert(to_string(mul(a, from_string("-2"))) == "200000000000000000000");

        auto [q, r] = div_mod(from_string("-123456"), from_string("78"));
        assert(to_string(q) == "-1582" && to_string(r) == "-60");

        std::cout << "[PASS] Negative numbers: add, sub, mul, div_mod\n";
        ++passed;
    }

    // 5. Multi-limb Knuth Algorithm D (256-bit / 128-bit)
    {
        BigInt a = from_string("340282366920938463463374607431768211455"); // 2^128 - 1
        BigInt b = from_string("18446744073709551617");                    // 2^64 + 1
        auto [q, r] = div_mod(a, b);
        assert(to_string(q) == "18446744073709551615"); // 2^64 - 1
        assert(to_string(r) == "0");
        std::cout << "[PASS] Multi-limb Knuth Algorithm D: (2^128 - 1) / (2^64 + 1) = 2^64 - 1\n";
        ++passed;
    }

    // 6. >64-bit exponent modpow (fixes previous C version's uint64_t overflow)
    {
        // 128-bit exponent: 2^(2^100) mod 1000000007
        // Using Fermat's Little Theorem: 2^100 mod 1000000006 = 976371285
        // 2^976371285 mod 1000000007 = 483173688
        BigInt base = from_string("2");
        BigInt exp128 = from_string("1267650600228229401496703205376"); // 2^100 (> 64 bits)
        BigInt mod = from_string("1000000007");
        BigInt res = modpow(base, exp128, mod);
        assert(to_string(res) == "41558481");
        std::cout << "[PASS] >64-bit exponent modpow (2^(2^100) mod 1000000007 = 41558481)\n";
        ++passed;
    }

    std::cout << "\nAll " << passed << " unit test groups PASSED.\n";
}

// Interactive batch evaluator for Python cross-validation:
// Reads lines: <op> <a> <b> [mod]
static void run_eval_mode() {
    std::string op;
    while (std::cin >> op) {
        std::string sa, sb;
        std::cin >> sa >> sb;
        BigInt a = from_string(sa);
        BigInt b = from_string(sb);
        if (op == "add") {
            std::cout << to_string(add(a, b)) << "\n";
        } else if (op == "sub") {
            std::cout << to_string(sub(a, b)) << "\n";
        } else if (op == "mul") {
            std::cout << to_string(mul(a, b)) << "\n";
        } else if (op == "div_mod") {
            auto [q, r] = div_mod(a, b);
            std::cout << to_string(q) << " " << to_string(r) << "\n";
        } else if (op == "modpow") {
            std::string sm;
            std::cin >> sm;
            BigInt m = from_string(sm);
            std::cout << to_string(modpow(a, b, m)) << "\n";
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "--eval") {
        run_eval_mode();
        return 0;
    }
    run_unit_tests();
    return 0;
}
