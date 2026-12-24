# Báo cáo Tuần 3/4 - Đề tài: Multiple Precision Division and Modular Exponentiation

Sinh viên: Nguyễn Tuấn Anh - MSSV: 25110008
Giảng viên hướng dẫn: Huynh Xuan Phung

---

## 1. Công việc đã làm và phân rã thời gian (~12 giờ)

- **Tối ưu hóa `BigInt` / `is_prime_miller_rabin` (2.5 giờ):** Thêm sàng chia thử các số nguyên tố nhỏ (<= 97) trước khi chạy Miller-Rabin, đo hiệu năng trước/sau trên 200 ứng viên 128-bit.
- **Số học & kiểm tra nguyên tố (`src/number_theory.h`, `src/number_theory.cpp`) (3.0 giờ):** Cài đặt `gcd`, `extended_gcd`, `modinv`, `random_bigint_bits`, `generate_prime_bits`, và `is_prime_miller_rabin` (>= 20 vòng ngẫu nhiên + 12 cơ số nhỏ xác định `{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}`).
- **Demo RSA 256/512-bit & ứng dụng phi-RSA (`tests/rsa_demo.cpp`) (2.5 giờ):** Sinh khóa, mã hóa/giải mã khứ hồi 10 thông điệp ngẫu nhiên (100% pass), gắn nhãn `"educational - NOT for production"`, và tính `2^100000`.
- **Cross-validation 1.050+ ca & Benchmark (`scripts/verify_python.py`, `scripts/benchmark.py`) (2.0 giờ):** Nâng cấp script đối chiếu 256/1024/2048 bit (3.150 phép toán) và viết script đo median >= 5 lần chạy ở 512/1024/2048 bit.
- **Đọc bài báo RSA 1978, TAOCP Vol. 2 & viết báo cáo (2.0 giờ).**

---

## 2. Link repo GitHub, các commit Tuần 3 và minh chứng

- Link repo GitHub: https://github.com/fltuananhqi-create/DSA-finals
- Các link commit Tuần 3:
  - Commit 1 (`src/number_theory.h`, `src/number_theory.cpp`): <DAN_LINK_COMMIT_1_VAO_DAY>
  - Commit 2 (`tests/test_number_theory.cpp`, `tests/rsa_demo.cpp`): <DAN_LINK_COMMIT_2_VAO_DAY>
  - Commit 3 (`scripts/verify_python.py`, `scripts/benchmark.py`, `evidence/week3_*.txt`): <DAN_LINK_COMMIT_3_VAO_DAY>
  - Commit 4 (`reports/week3_report.md`): <DAN_LINK_COMMIT_4_VAO_DAY>
- Minh chứng trong `evidence/`:
  - Unit test số học, Miller-Rabin, Carmichael & tối ưu hóa: https://github.com/fltuananhqi-create/DSA-finals/blob/main/evidence/week3_test_output.txt
  - Demo RSA 256/512-bit & ứng dụng phi-RSA (`2^100000`): https://github.com/fltuananhqi-create/DSA-finals/blob/main/evidence/week3_rsa_demo.txt
  - Đối chiếu Python 1.050+ ca: https://github.com/fltuananhqi-create/DSA-finals/blob/main/evidence/week3_python_verify.txt
  - Benchmark C++ vs Python: https://github.com/fltuananhqi-create/DSA-finals/blob/main/evidence/week3_benchmark.txt

---

## 3. Kết quả đo đạc & kiểm chứng

### 3.1. Kiểm chứng Miller-Rabin & ca biên / đối kháng
- Seed: `25110008`, Base schedule: `{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}` + 20 vòng ngẫu nhiên.
- Thời gian chạy toàn bộ nhóm ca biên & đối kháng: **13.4417 ms**.

| Nhóm kiểm thử | Đầu vào tiêu biểu | Kết quả kỳ vọng | Kết quả thực tế |
|---|---|---|---|
| Ca biên | `-7, 0, 1, 4, 100` | Hợp số (false) | PASS (false) |
| Số nguyên tố nhỏ | `2, 3` | Nguyên tố (true) | PASS (true) |
| Số Carmichael | `561, 1105, 1729, 2465` | Hợp số (false) | PASS (false) |
| Số nguyên tố lớn (Mersenne) | `2^61-1, 2^89-1, 2^107-1` | Nguyên tố (true) | PASS (true) |

### 3.2. Tối ưu hóa trước/sau (Sàng chia thử số nguyên tố nhỏ <= 97)
Đo trên 200 ứng viên lẻ ngẫu nhiên 128-bit (`seed = 25110008`):
- Trước tối ưu (không sàng): **63.3201 ms**
- Sau tối ưu (có sàng <= 97): **43.0098 ms**
- Hệ số tăng tốc: **1.47x** -> **Giữ lại** tối ưu hóa này vì loại bỏ nhanh phần lớn hợp số trước khi chạy `modpow`.

### 3.3. Demo RSA 256-bit & 512-bit (`educational - NOT for production`)
| Kích thước khóa | Seed | Keygen (ms) | Encrypt avg (ms/msg) | Decrypt avg (ms/msg) | Tỉ lệ pass (10 msg) |
|---|---|---|---|---|---|
| 256-bit | `25110008` | 20.56 | 0.03163 | 0.67904 | 10/10 (100%) |
| 512-bit | `25110009` | 65.13 | 0.06766 | 2.70904 | 10/10 (100%) |

- Ứng dụng phi-RSA (`2^100000`, 3.126 limbs, 30.103 chữ số thập phân): thời gian lũy thừa **8.8221 ms**, chuyển đổi chuỗi thập phân **51.8588 ms**.

### 3.4. Benchmark C++17 vs Python (`modpow`, median của 5 lần chạy, `seed = 25110008`)

| Kích thước (bit) | C++ (ms) | Python (ms) | Ratio (C++/Py) | Growth vs prev (C++) |
|---|---|---|---|---|
| 512 | 24.927 | 0.9897 | 25.19 | - |
| 1024 | 28.178 | 4.8705 | 5.79 | 1.13x |
| 2048 | 62.247 | 37.3874 | 1.66 | 2.21x |

- **Đối chiếu lý thuyết `O(k * n^2)`:** Khi số bit tăng gấp đôi, lý thuyết kỳ vọng thời gian tăng ~8x (Python tăng đúng xu hướng này: ~4.9x rồi ~7.7x). Với C++, mức tăng từ 512 lên 1024 bit chỉ là 1.13x và lên 2048 bit là 2.21x do ở kích thước nhỏ thời gian bị chi phối bởi overhead khởi chạy tiến trình và I/O chuỗi (`subprocess`), còn lên 2048 bit phần tính toán `modpow` mới chiếm ưu thế rõ rệt.
- **Cross-validation:** `scripts/verify_python.py` kiểm tra 1050 cases (3150 phép toán) ở 256 / 1024 / 2048 bit -> **0 mismatches**.

---

## 4. Research & Security Caveats

Theo bài báo gốc *A Method for Obtaining Digital Signatures and Public-Key Cryptosystems* (Rivest, Shamir, Adleman, 1978) và *The Art of Computer Programming, Vol. 2* (Knuth), thuật toán RSA và số học đa chính xác cổ điển chỉ đóng vai trò nền tảng toán học. Dựa trên chính số liệu đo được, cài đặt này **KHÔNG** dùng cho môi trường production (`educational - NOT for production`) vì:
1. **Kích thước khóa nhỏ:** Demo 256/512-bit có thể bị phân tích thừa số nguyên tố dễ dàng bằng phần cứng hiện đại (chuẩn tối thiểu hiện nay >= 2048-bit).
2. **Tốc độ keygen/decrypt chậm:** Thuật toán cổ điển `O(n^2)` và `O(k * n^2)` chưa dùng Karatsuba hay Montgomery reduction nên decrypt 512-bit đã mất ~2.71 ms/thông điệp.
3. **Thiếu padding an toàn:** Không có OAEP hoặc PKCS#1 v1.5, dễ bị tấn công đồng cấu (homomorphic) hoặc thông điệp nhỏ.
4. **PRNG không an toàn mật mã:** Dùng `std::mt19937_64` với seed cố định để tái lập thí nghiệm, không phải CSPRNG (`/dev/urandom` hay `BCryptGenRandom`).
5. **Không chống timing side-channel:** Vòng lặp `modpow` rẽ nhánh theo bit `1`/`0` của số mũ bí mật `d`, có thể làm lộ khóa qua thời gian thực thi.

---

## 5. AI Transparency

- **Phần AI hỗ trợ:** Sinh khung boilerplate cho `number_theory.h/.cpp`, `rsa_demo.cpp` và nâng cấp script `verify_python.py`, `benchmark.py`.
- **Phần tự kiểm chứng:** Biên dịch `g++ -std=c++17 -O2 -Wall -Wextra` (0 cảnh báo), tự chạy và đối chiếu toàn bộ số liệu Miller-Rabin, Carmichael, RSA 256/512-bit, tối ưu hóa sàng chia thử, cross-check Python 1.050 ca (0 mismatches) và benchmark 512/1024/2048 bit.
- **Lỗi/điểm chưa chuẩn của AI đã kiểm soát:** Đảm bảo mọi output RSA đều gắn nhãn `"educational - NOT for production"` và log đầy đủ seed + base schedule theo đúng quy định đề tài.
