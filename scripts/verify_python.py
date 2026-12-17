import random
import subprocess
import sys

SEED = 25110008
NUM_CASES = 100
EXE_PATH = "tests/test_bigint.exe"


def rand_bigint(rng: random.Random, bits: int, allow_neg: bool = True) -> int:
    val = rng.getrandbits(bits)
    if allow_neg and rng.random() < 0.3:
        val = -val
    return val


def trunc_divmod(a: int, b: int) -> tuple[int, int]:
    """Truncated division toward zero, matching C++ div_mod semantics."""
    sign_q = -1 if (a < 0) ^ (b < 0) else 1
    q = (abs(a) // abs(b)) * sign_q
    r = a - q * b
    return q, r


def main() -> int:
    rng = random.Random(SEED)
    queries = []
    expected = []

    bit_sizes = [64, 256, 512, 1024]
    for i in range(NUM_CASES):
        bits = bit_sizes[i % len(bit_sizes)]
        a = rand_bigint(rng, bits)
        b = rand_bigint(rng, bits)

        # add
        queries.append(f"add {a} {b}")
        expected.append(str(a + b))

        # sub
        queries.append(f"sub {a} {b}")
        expected.append(str(a - b))

        # mul
        queries.append(f"mul {a} {b}")
        expected.append(str(a * b))

        # div_mod (non-zero divisor)
        d = rand_bigint(rng, max(32, bits // 2))
        if d == 0:
            d = 1
        q, r = trunc_divmod(a, d)
        queries.append(f"div_mod {a} {d}")
        expected.append(f"{q} {r}")

        # modpow (non-negative exp, positive mod, including >64-bit exp)
        base = rand_bigint(rng, bits)
        exp = rng.getrandbits(bits)
        mod = rng.getrandbits(bits) | 1
        if mod <= 1:
            mod = 3
        queries.append(f"modpow {base} {exp} {mod}")
        expected.append(str(pow(base, exp, mod)))

    proc = subprocess.run(
        [EXE_PATH, "--eval"],
        input="\n".join(queries) + "\n",
        text=True,
        capture_output=True,
        check=True,
    )
    actual = proc.stdout.strip().splitlines()
    if len(actual) != len(expected):
        print(f"ERROR: expected {len(expected)} lines, got {len(actual)}")
        return 1

    mismatches = 0
    for idx, (exp_line, act_line) in enumerate(zip(expected, actual)):
        if exp_line != act_line:
            print(f"MISMATCH at query {idx} ({queries[idx]}): expected {exp_line}, got {act_line}")
            mismatches += 1
            if mismatches >= 5:
                break

    print(f"Python Cross-Validation (seed={SEED}): {len(expected)} operations checked, {mismatches} mismatches.")
    return 0 if mismatches == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
