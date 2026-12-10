# Week 1 Progress Report - Multiple Precision Division and Modular Exponentiation

- Course: Data Structures & Algorithms (DASA240179E_01FIE)
- Project Topic: Multiple Precision Division and Modular Exponentiation (Project #30)
- Student: Nguyen Tuan Anh - Student ID: 25110008
- Supervisor: Dr. Huynh Xuan Phung
- Date: 2026-12-10
- Milestone: Week 1 Progress Report (Due: 2026-12-11)

## 1. Objectives & Architectural Decisions

In Week 1, the primary goal was to establish a clean, curriculum-aligned foundation for the project before implementing the core arithmetic routines:

- Language & Toolchain: Standard C++17 compiled with `g++ -std=c++17 -O2 -Wall -Wextra`. Python 3 will be used exclusively in `scripts/` for cross-validation and benchmarking.
- Data Representation: Multiple-precision integers (`BigInt`) represented using `std::vector<uint32_t> limbs` in base 2^32, stored in little-endian order (`limbs[0]` is the least significant 32-bit word), together with `int sign` (+1, -1, or 0). Intermediate carries and products will use `uint64_t` to prevent 32-bit overflow.
- Algorithmic Scope: Classical textbook algorithms only (no external bignum libraries such as GMP/Boost, and no beyond-syllabus optimizations such as Karatsuba, FFT, or Montgomery reduction):
  - `add` / `sub`: Schoolbook digit-by-digit with carry/borrow — O(n)
  - `mul`: Classical nested-loop multiplication — O(n^2)
  - `div_mod`: Classical base-B long division — O(n^2)
  - `modpow`: Binary exponentiation (square-and-multiply) — O(k * n^2)
  - `is_prime_miller_rabin`: Deterministic small bases + at least 20 random rounds

## 2. Work Completed in Week 1

### 2.1 Project Directory Structure
Created the modular workspace layout:
- `src/` - C++ header and source files
- `tests/` - Unit tests, hand-traceable test cases, and edge cases
- `scripts/` - Python cross-validation and benchmark scripts
- `docs/hand_trace/` - Handwritten algorithm trace evidence
- `reports/` - Weekly and final project reports

### 2.2 Core Interface & Documentation
- Created [README.md](../README.md) with project metadata, scope, directory structure, build/run instructions, and the mandatory educational disclaimer (`educational - NOT for production` for all RSA outputs).
- Created [src/bigint.h](../src/bigint.h) defining `struct BigInt` and declaring the core function signatures (`add`, `sub`, `mul`, `div_mod`, `modpow`, `is_prime_miller_rabin`).

### 2.3 Hand-Traced Verification (`docs/hand_trace/`)
To ensure complete clarity before writing code, two small hand-traceable examples were worked out on paper and archived:
- [IMG20261210153057.jpg](../docs/hand_trace/IMG20261210153057.jpg)
- [IMG20261210153103.jpg](../docs/hand_trace/IMG20261210153103.jpg)
- [IMG20261210153107.jpg](../docs/hand_trace/IMG20261210153107.jpg)

#### Part 1: Multi-Digit Long Division (`div_mod` in base B = 10)
Using base 10 to illustrate little-endian limb storage (analogous to base 2^32 in C++):
- Dividend: A = 123456 -> little-endian limbs `[6, 5, 4, 3, 2, 1]`
- Divisor: B = 78 -> little-endian limbs `[8, 7]`

| Step | Current Slice | Trial Quotient q_i | Product q_i * 78 | Remainder | Accumulated Quotient Q |
|---:|---:|---:|---:|---:|---:|
| 1 | `123` | 1 | 78 | 45 | 1 |
| 2 | `454` (bring down 4) | 5 | 390 | 64 | 15 |
| 3 | `645` (bring down 5) | 8 | 624 | 21 | 158 |
| 4 | `216` (bring down 6) | 2 | 156 | 60 | 1582 |

- Result: Q = 1582 (little-endian `[2, 8, 5, 1]`), R = 60 (little-endian `[0, 6]`).
- Check: 78 * 1582 + 60 = 123396 + 60 = 123456 (Verified).

#### Part 2: Modular Exponentiation (`modpow` - Repeated Squaring)
Computing 13^21 mod 53 (a = 13, b = 21 = (10101)_2, m = 53), scanning exponent bits from LSB b_0 to MSB b_4:

| Iter i | Bit b_i | `res` (before) | Action on `res` | `res` (after) | `base` update (`base^2 mod 53`) |
|---:|---:|---:|---|---:|---|
| 0 | 1 | 1 | (1 * 13) mod 53 | 13 | 13^2 mod 53 = 169 mod 53 = 10 |
| 1 | 0 | 13 | Skip (b_1 = 0) | 13 | 10^2 mod 53 = 100 mod 53 = 47 |
| 2 | 1 | 13 | (13 * 47) mod 53 = 611 mod 53 | 28 | 47^2 mod 53 = 2209 mod 53 = 36 |
| 3 | 0 | 28 | Skip (b_3 = 0) | 28 | 36^2 mod 53 = 1296 mod 53 = 24 |
| 4 | 1 | 28 | (28 * 24) mod 53 = 672 mod 53 | 36 | Loop terminates |

- Final Output: 13^21 mod 53 = 36.

## 3. Four-Week Schedule

| Milestone | Target Date | Planned Deliverables |
|---|---|---|
| Week 1 | 2026-12-11 | Project skeleton, `BigInt` interface (`src/bigint.h`), `README.md`, hand-traced examples |
| Week 2 | 2026-12-18 | Implement `add`, `sub`, `mul`, `div_mod`, `modpow` in `src/bigint.cpp`; unit tests & Python cross-validation |
| Week 3 | 2026-12-25 | Implement Miller-Rabin primality testing, 256/512-bit end-to-end RSA demo, and non-RSA application |
| Week 4 | 2027-01-01 | 512/1024/2048-bit `modpow` benchmarks vs Python, RSA (1978) security analysis, complexity fitting, final report |

## 4. Next Steps (Week 2)
1. Implement `src/bigint.cpp` (`trim()`, comparisons, `add`, `sub`, `mul`, `div_mod`, `modpow`).
2. Write unit tests in `tests/` covering the hand-traced examples (`123456 / 78` and `13^21 mod 53`), edge cases (zero, division by 1, a < b), and large inputs.
3. Build a Python cross-validation script in `scripts/` to verify `mul`, `div_mod`, and `modpow` against Python's built-in `int` and `pow` across 1,000+ random cases.

## 5. Course Syllabus Mapping (Appendix A - Project #30)
- Arrays (std::vector): Dynamic contiguous storage of 32-bit limbs, index-based carry propagation, and normalization by removing leading zero limbs.
- Divide & Conquer: Halving the exponent at each step in repeated squaring (modpow) to reduce exponentiation from O(b) multiplications to O(log_2 b).
- Numerical Algorithms & Complexity: Multi-word long division, modular arithmetic invariants, probabilistic primality testing, and bit-complexity analysis.

## 6. Individual Teach-Back (Student ID: 25110008)
Storing limbs in little-endian order (with limbs[0] as the least significant word) makes addition, subtraction, and multiplication simpler because carry and borrow move forward from index 0 to n - 1. If an addition creates a new carry at the most significant end, I can just use push_back on std::vector<uint32_t> in O(1) amortized time without shifting any existing elements. For modular exponentiation, doing naive repeated multiplication for 13^21 mod 53 takes 20 multiplications, which would be way too slow for 2048-bit RSA keys. By writing the exponent in binary (21 = 10101_2) and squaring the base at each step, we only need 4 squarings and 3 multiplications (where the bits are 1), reducing the number of steps from O(b) to O(log_2 b). Before writing code, I traced both 123456 / 78 and 13^21 mod 53 by hand on paper to make sure I understood every intermediate step.

## 7. AI Usage Log (Week 1)
All core architectural choices, hand-traced examples, syllabus mapping, and explanations were independently worked out and verified by the student. AI tools were used strictly for secondary support:

| Date | Tool | Purpose & Prompt Summary | AI Output Summary | Student Verification & Modifications |
| :--- | :--- | :--- | :--- | :--- |
| 2026-12-10 | Gemini | Cross-checked Week 1 rubric criteria and course scope boundaries. | Summarized required Week 1 deliverables and confirmed keeping algorithms within classical O(n^2) bounds. | Verified directly against rubric.pdf (Sections 3.1-3.2, Appendix A); wrote the problem restatement, hand traces, and teach-back section independently. |
| 2026-12-10 | Antigravity | Scaffolded initial project folders, README.md, and src/bigint.h header signatures. | Created directory layout and empty BigInt struct/function declarations. | Reviewed every declaration against TAOCP Vol. 2 (Section 4.3.1); removed LaTeX formatting and added handwritten trace photos manually. |