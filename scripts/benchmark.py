import random
import statistics
import subprocess
import time

SEED = 25110008
RUNS = 5
BIT_SIZES = [512, 1024, 2048]
EXE_PATH = "tests/test_bigint.exe"


def bench_cpp(query: str) -> float:
    t0 = time.perf_counter()
    subprocess.run(
        [EXE_PATH, "--eval"],
        input=query + "\n",
        text=True,
        capture_output=True,
        check=True,
    )
    return (time.perf_counter() - t0) * 1000.0


def bench_python(a: int, e: int, m: int) -> float:
    t0 = time.perf_counter()
    _ = pow(a, e, m)
    return (time.perf_counter() - t0) * 1000.0


def main() -> None:
    rng = random.Random(SEED)
    print(f"=== modpow Benchmark (seed={SEED}, median of {RUNS} runs) ===")
    print(f"{'Bits':<8} {'C++ (ms)':<12} {'Python (ms)':<14} {'Ratio (C++/Py)':<16} {'Growth vs prev'}")

    prev_cpp = None
    for bits in BIT_SIZES:
        a = rng.getrandbits(bits)
        e = rng.getrandbits(bits) | (1 << (bits - 1))
        m = rng.getrandbits(bits) | (1 << (bits - 1)) | 1
        query = f"modpow {a} {e} {m}"

        cpp_times = [bench_cpp(query) for _ in range(RUNS)]
        py_times = [bench_python(a, e, m) for _ in range(RUNS)]

        med_cpp = statistics.median(cpp_times)
        med_py = statistics.median(py_times)
        ratio = med_cpp / med_py if med_py > 0 else float("inf")
        growth = f"{med_cpp / prev_cpp:.2f}x" if prev_cpp is not None else "-"
        prev_cpp = med_cpp

        print(f"{bits:<8} {med_cpp:<12.3f} {med_py:<14.4f} {ratio:<16.2f} {growth}")


if __name__ == "__main__":
    main()
