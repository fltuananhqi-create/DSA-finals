# Báo cáo Tổng kết Tuần 4/4 - Đề tài: Multiple Precision Division and Modular Exponentiation

Sinh viên: Nguyễn Tuấn Anh - MSSV: 25110008
Giảng viên hướng dẫn: Huynh Xuan Phung
Repo GitHub: https://github.com/fltuananhqi-create/DSA-finals

> **Cảnh báo bảo mật / Disclaimer:** **educational - NOT for production**. Mã nguồn phục vụ mục đích học thuật (môn Cấu trúc dữ liệu và Giải thuật), sử dụng thuật toán cổ điển và không dùng cho môi trường production.

> **Ghi chú kế thừa:** Tiếp nối ý tưởng và mã nguồn C vòng 1 (cơ số 10^4, giới hạn số mũ 64-bit) và được thiết kế, nâng cấp độc lập sang **C++17** (cơ số 2^32 little-endian, hỗ trợ số mũ kích thước tùy ý, bổ sung Miller-Rabin và demo RSA 256/512-bit) bởi Nguyễn Tuấn Anh (MSSV: 25110008).

---

## 1. Phân rã thời gian Tuần 4 (5 hạng mục = 12.0 giờ)

| STT | Hạng mục công việc | Thời gian | Ngày thực hiện |
|---|---|---|---|
| 1 | Dọn code (`div_mod_knuth` borrow portable C++17), sửa comment test cũ & chạy regression check | 2.5 giờ | 28/12 |
| 2 | Viết `README.md` (hướng dẫn build/run, cấu trúc repo, educational disclaimer) | 2.0 giờ | 28/12 |
| 3 | Chạy và lưu log regression check sau sửa lỗi (`evidence/week4_regression_check.txt`) | 2.0 giờ | 30/12 |
| 4 | Soạn 10 câu hỏi Q&A bảo vệ vấn đáp (`reports/qa_prep.md`) bám sát mã nguồn & số liệu | 2.5 giờ | 30/12 |
| 5 | Tổng hợp báo cáo cuối 4 tuần, đối chiếu rubric & rà soát repo (`reports/week4_report.md`) | 3.0 giờ | 31/12 |
| **Tổng** | **5 hạng mục** | **12.0 giờ** | **28/12 – 31/12** |

---

## 2. Lịch sử Commit Tuần 4 (rải đều qua 3 ngày)

- **Ngày 1 (28/12):**
  - `ed4963e`: `fix(bigint): make div_mod borrow portable in C++17 and fix stale test comment`
  - `835d10f`: `docs(readme): add build/run guide, repo layout, and educational disclaimer`
- **Ngày 2 (30/12):**
  - `f8ebb0f`: `test(week4): save regression check log after portable div_mod borrow fix`
  - `9a688e3`: `docs(qa): add 10 defense Q&A items grounded in repo code and benchmarks`
- **Ngày 3 (31/12):**
  - `(commit hiện tại của file reports/week4_report.md)`: `docs(report): add final Week 4 summary report`

---

## 3. Tổng hợp tiến độ 4 tuần

| Tuần | Mục tiêu chính | Kết quả đạt được | Minh chứng |
|---|---|---|---|
| **Tuần 1** | Tiếp nối lõi C vòng 1 (cơ số 10^4), thiết kế C++17 cơ số 2^32 little-endian | Phân tích thiết kế, tính tay kiểm chứng, 5 commit trong khung tuần | `reports/week1_report.md`, ảnh tính tay |
| **Tuần 2** | Cài lõi `BigInt` C++17 (`add/sub/mul`, `div_mod` Knuth D, `modpow`) | 7/7 nhóm test PASS, 0 cảnh báo, cross-check Python 500 ops (0 mismatch), 3 commit | `evidence/week2_test_output.txt`, `reports/week2_report.md` |
| **Tuần 3** | `is_prime_miller_rabin`, demo RSA 256/512-bit, benchmark, cross-check 1.050+ ca | Pass Carmichael & Mersenne, RSA 10/10 (100%), sàng <=97 tăng tốc 1.47x, cross-check 1.050 cases / 3.150 ops (0 mismatch), benchmark 512/1024/2048-bit | `evidence/week3_*.txt`, `reports/week3_report.md` |
| **Tuần 4** | Sửa lỗi tồn đọng, hoàn thiện `README.md`, regression check, 10 câu Q&A, báo cáo tổng kết | Sửa `borrow` portable C++17 (bỏ `sub >> 32`), 7/7 test + RSA 10/10 pass sau sửa, `README.md`, `qa_prep.md`, commit rải đều 3 ngày | `evidence/week4_regression_check.txt`, `reports/qa_prep.md`, `reports/week4_report.md` |

---

## 4. Kết quả kỹ thuật & thực nghiệm chính

- **Khắc phục tồn đọng từ bản C cũ & Tuần 2:**
  - Bản C cũ ép kiểu số mũ về `uint64_t` -> bản C++17 `modpow` duyệt trực tiếp bit trên `BigInt exp`, hỗ trợ số mũ kích thước tùy ý (`2^(2^100) mod 1000000007 = 41558481`).
  - Tuần 2 còn phép dịch phải trên số có dấu `sub >> 32` trong `div_mod_knuth` -> Tuần 4 (commit `ed4963e`) đã thay bằng phép cộng/trừ `uint64_t` không dấu, portable chuẩn C++17.
  - Sửa comment cũ trong `tests/test_bigint.cpp` cho khớp đúng giá trị `assert` `41558481`.
- **Regression check sau khi sửa (`evidence/week4_regression_check.txt`):**
  - Biên dịch `g++ -std=c++17 -O2 -Wall -Wextra`: **0 cảnh báo**.
  - `test_bigint`: **7/7 nhóm test PASS**.
  - `test_number_theory`: PASS `gcd`/`extended_gcd`/`modinv`, ca biên, Carmichael (`561, 1105, 1729, 2465`), Mersenne (`M61, M89, M107`); tối ưu sàng <=97 đạt **1.6585x** (Tuần 3: **1.47x**, khác biệt nhỏ do tải máy).
  - `rsa_demo` (`educational - NOT for production`): RSA 256-bit & 512-bit đều đạt **10/10 (100%)**; `2^100000` (3.126 limbs, 30.103 chữ số thập phân) khớp 20 chữ số đầu/cuối.
- **Cross-validation & Benchmark Tuần 3:**
  - `scripts/verify_python.py`: **1.050 cases (3.150 phép toán)** trên `[256, 1024, 2048]` bit -> **0 mismatches**.
  - `scripts/benchmark.py` (median 5 lần chạy, `seed = 25110008`):
    - 512-bit: C++ **24.927 ms** | Python **0.9897 ms** (Ratio **25.19**)
    - 1024-bit: C++ **28.178 ms** | Python **4.8705 ms** (Ratio **5.79**, Growth C++ **1.13x**)
    - 2048-bit: C++ **62.247 ms** | Python **37.3874 ms** (Ratio **1.66**, Growth C++ **2.21x**)
    - Giải thích: Python tăng sát lý thuyết `O(k * n^2)` (~4.9x -> ~7.7x); C++ gọi qua `subprocess` nên ở 512/1024-bit chi phí khởi tạo tiến trình/I/O lấn át thời gian tính toán, lên 2048-bit tính toán `modpow` mới chiếm ưu thế.

---

## 5. Research & Security Caveats (`educational - NOT for production`)

Dựa trên bài báo RSA 1978 và TAOCP Vol. 2 (Knuth), cài đặt hiện tại **KHÔNG** dùng cho môi trường production vì 5 lý do:
1. Kích thước khóa nhỏ (256/512-bit), dễ bị phân tích thừa số (chuẩn hiện tại >= 2048-bit).
2. Thuật toán cổ điển `O(n^2)` / `O(k * n^2)` chưa tối ưu (chưa có Karatsuba/Montgomery reduction).
3. Thiếu padding an toàn (OAEP / PKCS#1 v1.5), dễ bị tấn công đồng cấu.
4. Dùng `std::mt19937_64` seed cố định để tái lập thí nghiệm, không phải CSPRNG.
5. Vòng lặp `modpow` rẽ nhánh theo bit `0`/`1` của số mũ bí mật `d`, lộ timing side-channel.

---

## 6. Tự đánh giá & Hướng phát triển (nếu có thêm 2 tuần)

- **Nếu có thêm 2 tuần**, sẽ ưu tiên: (1) chuyển sang benchmark **in-process** trong C++ để đo đúng đường cong `O(k * n^2)` không nhiễu `subprocess`; (2) cài **Montgomery reduction** cho `modpow`; (3) dùng **CSPRNG** của hệ điều hành và **constant-time `modpow`** (Montgomery ladder); (4) bổ sung **OAEP padding** cho demo RSA.
- Chi tiết 10 câu hỏi Q&A bảo vệ đã được chuẩn bị đầy đủ tại `reports/qa_prep.md`.

---

## 7. AI Transparency (3 phần)

- **Phần AI hỗ trợ:** Gợi ý refactor `borrow` không dấu trong `div_mod_knuth`, soạn khung `README.md`, nháp 10 câu `reports/qa_prep.md` và khung báo cáo tổng kết `reports/week4_report.md`.
- **Phần tự kiểm chứng:** Trực tiếp kiểm tra `git diff`, biên dịch lại `g++ -std=c++17 -O2 -Wall -Wextra` (0 cảnh báo), chạy regression check lưu vào `evidence/week4_regression_check.txt`, rà soát từng câu Q&A đối chiếu số liệu thật và thực hiện 5 commit rải đều qua 3 ngày (28/12, 30/12, 31/12).
- **Lỗi AI đã xử lý:** Kiểm soát không để Antigravity ghi đè log `evidence/week2_*.txt` / `evidence/week3_*.txt` cũ khi chạy regression check, giữ nguyên nhãn `"educational - NOT for production"` và giải thích rõ sai khác nhỏ giữa hệ số sàng chia thử Tuần 3 (`1.47x`) và Tuần 4 (`1.6585x`) do tải máy.
