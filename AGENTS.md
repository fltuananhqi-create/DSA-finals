# Project Rules & Architecture — DSA Final Project (DASA240179E_01FIE)

## 1. Project Identity & Scope
- **Topic:** Multiple Precision Division and Modular Exponentiation (Project #30).
- **Student:** Nguyen Tuan Anh — ID: 25110008.
- **Instructor:** Dr. Huynh Xuan Phung.
- **Language:** Standard C++17 (`g++ -std=c++17 -O2 -Wall -Wextra`). Python 3 is ONLY allowed in `scripts/` for cross-validation and benchmarking.

## 2. Strict Algorithmic Constraints (Stay Within DSA Syllabus)
- **NO external bignum libraries** (no GMP, Boost.Multiprecision, OpenSSL, etc.). All core arithmetic must be implemented from scratch.
- **NO beyond-syllabus optimizations:** Do NOT implement Karatsuba, Toom-Cook, FFT multiplication, or Montgomery reduction. Stick to classical textbook algorithms so every line can be hand-traced and explained in an oral defense:
  - `add` / `sub`: Linear schoolbook digit-by-digit with carry/borrow — $O(n)$.
  - `mul`: Classical nested-loop grade-school multiplication — $O(n^2)$.
  - `div_mod`: Classical base-$B$ long division (or bit-by-bit shift-subtract division) — $O(n^2)$.
  - `modpow`: Binary exponentiation (repeated squaring) — $O(k \cdot n^2)$ where $k$ is exponent bit-length.
  - `is_prime_miller_rabin`: At least 20 random rounds + deterministic small bases.

## 3. Core Data Structure (`src/bigint.h`)
- Represent `BigInt` using `std::vector<uint32_t> limbs` in **little-endian** order (`limbs[0]` is least significant 32-bit word, base $2^{32}$) and `int sign` (`1`, `-1`, or `0`).
- Use `uint64_t` for intermediate 64-bit products/sums to prevent overflow.
- Always normalize (`trim()`) leading zero limbs after every arithmetic operation; represent zero consistently (`limbs` empty or `{0}`, `sign = 0`).

## 4. Mandatory Output & Testing Rules
- **RSA Security Label:** Every RSA output printed or logged MUST include the exact label: `"educational - NOT for production"`.
- **Reproducibility:** Always log the exact PRNG random seeds and the Miller-Rabin base schedule in test/benchmark outputs.
- **End-to-End RSA:** Support 256-bit and 512-bit key generation, encrypt/decrypt round-trip on >= 10 random messages (100% pass rate), and report timing per stage (keygen, encrypt, decrypt).
- **Cross-Validation & Benchmarks:** Validate `mul`, `div_mod`, and `modpow` against Python built-in `int`/`pow` across 1,000+ random cases at 256 / 1024 / 2048 bits (0 mismatches). Report median timings of >= 5 runs at 512 / 1024 / 2048 bits with Python comparison ratios.

## 5. Workflow & Academic Integrity Guardrails
- Keep code modular, clean, and well-commented with loop invariants where helpful.
- Do not dump large monolithic changes at once; work incrementally week by week matching the 4-week schedule.

## 6. Formatting & AI Usage Logging Rules
- Plain Text Math in Markdown: Do NOT use LaTeX dollar signs ($...$ or $$...$$) in any .md files (reports, README, or notes). Write all math formulas and complexity notations in plain text (e.g., O(n^2), O(k * n^2), 2^32, a < b) so they render cleanly without raw dollar signs on standard markdown viewers.
- Plain Student Tone: Keep report prose natural, direct, and plain without excessive bolding or decorative formatting.
- AI Usage Framing: Whenever drafting or updating AI Usage Logs or reflection sections, explicitly highlight that the student independently designed, hand-traced, verified, and wrote the core algorithms, mathematical proofs, and key decisions, while AI tools were strictly used as a secondary assistant for scaffolding, boilerplate setup, cross-checking requirements, and debugging support. Always include concrete verification steps and student modifications for every logged entry.