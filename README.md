# Multiple Precision Division and Modular Exponentiation

- **Course:** Data Structures & Algorithms (`DASA240179E_01FIE`)
- **Supervisor:** Huynh Xuan Phung
- **Student ID:** 25110008

## 1. Scope & Design
This project implements a multiple-precision integer library from scratch in **C++17** (without external bignum libraries, Karatsuba, or FFT), using classical algorithms aligned with the course curriculum:
- **Representation:** `std::vector<uint32_t>` in base $2^{32}$, stored in **little-endian** order (`limbs[0]` is the least significant 32-bit word).
- **Core Operations:** addition, subtraction, schoolbook multiplication ($O(n^2)$), division with remainder ($O(n^2)$), and modular exponentiation (`modpow` via square-and-multiply).
- **Final-Round Requirements:** Miller-Rabin primality testing, end-to-end RSA demonstration (256-bit and 512-bit), Python cross-validation, key-size benchmarks, analysis of the original RSA (1978) paper, and one non-RSA arithmetic application.

> **Note:** Every RSA output in this project is strictly `educational - NOT for production`.

## 2. Project Structure
```text
.
├── src/              # C++ source files (BigInt, RSA, Miller-Rabin, benchmark)
├── tests/            # Test suites (hand-traceable, large-scale, and edge cases)
├── scripts/          # Python scripts for cross-validation and benchmarking
├── docs/hand_trace/  # Hand-traced verification notes
└── reports/          # Weekly progress reports and final report
```

## 3. Build & Run Instructions
Requires a **C++17**-compatible compiler (`g++`).

```bash
g++ -std=c++17 -O2 -Wall -Wextra src/*.cpp -o bigint_app
./bigint_app
```

*(Week 1 project skeleton only; `.cpp` implementations will be added in subsequent milestones.)*
