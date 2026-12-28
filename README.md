# Multiple Precision Division and Modular Exponentiation (DSA Final Project #30)

> **Cảnh báo bảo mật / Disclaimer:** **educational - NOT for production**. Mã nguồn này được xây dựng phục vụ mục đích học thuật (môn Cấu trúc dữ liệu và Giải thuật), sử dụng các thuật toán cổ điển và không dùng cho môi trường thực tế (production).

- **Sinh viên thực hiện:** Nguyễn Tuấn Anh (MSSV: 25110008)
- **Giảng viên hướng dẫn:** Huynh Xuan Phung
- **Kế thừa & nâng cấp:** Đề tài tiếp nối ý tưởng từ mã nguồn C vòng 1 (cơ số 10^4, giới hạn số mũ 64-bit) và được thiết kế, nâng cấp độc lập lên **C++17** (cơ số 2^32 little-endian, hỗ trợ số mũ kích thước tùy ý, bổ sung Miller-Rabin và demo RSA 256/512-bit).

---

## Cấu trúc thư mục

- `src/` — Mã nguồn lõi C++17:
  - `bigint.h`, `bigint.cpp`: Số nguyên đa chính xác (`std::vector<uint32_t> limbs`, `int sign`), `add`, `sub`, `mul` O(n^2), `div_mod` (Knuth Algorithm D), `modpow` (square-and-multiply).
  - `number_theory.h`, `number_theory.cpp`: `gcd`, `extended_gcd`, `modinv`, `is_prime_miller_rabin` (12 cơ số nhỏ xác định + >= 20 vòng ngẫu nhiên + sàng chia thử `<= 97`), `generate_prime_bits`.
- `tests/` — Bộ kiểm thử và demo:
  - `test_bigint.cpp`: Unit test các phép toán cơ bản, ca tính tay, ca biên và số mũ > 64-bit.
  - `test_number_theory.cpp`: Kiểm chứng `gcd`/`modinv`, Miller-Rabin (ca biên, số Carmichael, số Mersenne) và đo tối ưu hóa sàng chia thử.
  - `rsa_demo.cpp`: Demo RSA 256-bit / 512-bit end-to-end (`educational - NOT for production`) và ứng dụng phi-RSA (`2^100000`).
- `scripts/` — Script Python đối chiếu và benchmark:
  - `verify_python.py`: Cross-validation 1.050+ test ngẫu nhiên (256 / 1024 / 2048 bit) với `int`/`pow` của Python.
  - `benchmark.py`: Đo median (>= 5 lần chạy) `modpow` ở 512 / 1024 / 2048 bit so với Python.
- `evidence/` — Log kết quả chạy test, benchmark và ảnh minh chứng.
- `reports/` — Báo cáo tiến độ hàng tuần (`week1_report.md`, `week2_report.md`, `week3_report.md`).

---

## Hướng dẫn biên dịch & chạy (C++17 & Python)

Yêu cầu trình biên dịch hỗ trợ C++17 (`g++`) và Python 3.

### 1. Biên dịch & chạy Unit Test BigInt
```bash
g++ -std=c++17 -O2 -Wall -Wextra src/bigint.cpp tests/test_bigint.cpp -o tests/test_bigint.exe
./tests/test_bigint.exe
```

### 2. Biên dịch & chạy Unit Test Số học & Miller-Rabin
```bash
g++ -std=c++17 -O2 -Wall -Wextra src/bigint.cpp src/number_theory.cpp tests/test_number_theory.cpp -o tests/test_number_theory.exe
./tests/test_number_theory.exe
```

### 3. Biên dịch & chạy Demo RSA 256/512-bit & 2^100000
```bash
g++ -std=c++17 -O2 -Wall -Wextra src/bigint.cpp src/number_theory.cpp tests/rsa_demo.cpp -o tests/rsa_demo.exe
./tests/rsa_demo.exe
```

### 4. Chạy Cross-validation & Benchmark bằng Python
```bash
python scripts/verify_python.py
python scripts/benchmark.py
```
