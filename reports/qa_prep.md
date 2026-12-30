# Tài liệu Chuẩn bị Vấn đáp (Q&A) - Đề tài #30

**Đề tài:** Multiple Precision Division and Modular Exponentiation  
**Sinh viên:** Nguyễn Tuấn Anh (MSSV: 25110008) — **GVHD:** Huynh Xuan Phung

---

### Câu 1: Tại sao chọn biểu diễn base 2^32 little-endian (`std::vector<uint32_t>`) thay vì base 10^4 hay 10^9?
- **Trả lời:** Cơ số 2^32 tận dụng tối đa 32 bit trên mỗi `uint32_t` (ít limb hơn so với 10^4 hay 10^9), giúp giảm số vòng lặp ở các phép toán `O(n^2)`. Khi nhân 2 limb 32-bit bằng `uint64_t`, tích tối đa 64-bit không bị tràn, tách carry/low chỉ bằng dịch bit `>> 32` và `& 0xFFFFFFFFULL` thay vì phép chia `/ 10^9` tốn kém. Thứ tự little-endian (`limbs[0]` là phần thấp nhất) giúp duyệt cộng/trừ/nhân thuận tự nhiên từ chỉ số `0` lên và dễ `push_back` khi có carry.

### Câu 2: Ý tưởng chính và bước chuẩn hóa (D1) + ước lượng `qhat` (D3) trong Knuth's Algorithm D (`div_mod_knuth`) là gì?
- **Trả lời:** Knuth Algorithm D chia số bị chia `u` (`m + n` limb) cho số chia `v` (`n` limb) theo từng limb thương từ cao xuống thấp. Bước **D1** dịch trái cả `u` và `v` sao cho bit cao nhất của `v[n-1]` bằng 1 (`v[n-1] >= 2^31`); điều này đảm bảo phép ước lượng thương thử `qhat = (u[j+n]*2^32 + u[j+n-1]) / v[n-1]` ở bước **D3** chỉ có thể sai lệch tối đa 2 đơn vị (và sau vòng kiểm tra với `v[n-2]` thì sai lệch tối đa 1 đơn vị, được sửa ở bước add-back D6).

### Câu 3: Lỗi dịch phải trên số âm `sub >> 32` trong C++17 đã được phát hiện và sửa bằng `uint64_t` như thế nào?
- **Trả lời:** Trong phiên bản Tuần 2 của `div_mod_knuth`, biểu thức `borrow = static_cast<int64_t>(p >> 32) - (sub >> 32)` thực hiện dịch phải `>> 32` trên biến có dấu `int64_t sub`. Theo chuẩn C++17, dịch phải số âm là *implementation-defined*. Ở Tuần 4, em đã sửa thành tính hoàn toàn bằng `uint64_t` không dấu: cộng phần thấp `(p & 0xFFFFFFFFULL) + borrow` vào `sub_amt`, so sánh `cur < (sub_amt & 0xFFFFFFFFULL)` để mượn `BASE` (`2^32`) tường minh, rồi cập nhật `borrow = (p >> 32) + (sub_amt >> 32) + extra_borrow`.

### Câu 4: Vì sao `modpow` bản C cũ bị giới hạn ở số mũ `uint64_t` và bản C++17 đã khắc phục ra sao?
- **Trả lời:** Bản C vòng trước ép kiểu số mũ về `uint64_t`, nên mọi số mũ > 64-bit đều bị tràn/cắt cụt (không thể dùng cho RSA 256/512-bit trở lên). Bản C++17 `modpow(base, exp, mod)` duyệt trực tiếp từng bit của đối tượng `BigInt exp` từ limb cao nhất xuống `0`, từ MSB (`31 - clz32(limb)`) xuống bit `0`, thực hiện bình phương và nhân modulo ở mỗi bit. Nhờ vậy hỗ trợ số mũ kích thước tùy ý (đã test thành công với `2^(2^100) mod 1000000007 = 41558481`).

### Câu 5: Vì sao `is_prime_miller_rabin` kết hợp cả 12 cơ số nhỏ xác định `{2..37}` lẫn >= 20 vòng ngẫu nhiên (liên hệ các số Carmichael)?
- **Trả lời:** Các số Carmichael (như `561, 1105, 1729, 2465`) là hợp số nhưng đánh lừa được phép thử Fermat với mọi cơ số nguyên tố cùng nhau. Miller-Rabin khắc phục điều này nhờ kiểm tra thêm căn bậc hai của 1 mod `n`. Kết hợp 12 cơ số nhỏ xác định `{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}` (đủ xác định chính xác cho mọi số < 3.317 * 10^24) cùng >= 20 vòng ngẫu nhiên giúp xác suất sai sót trên số lớn nhỏ hơn 4^(-20), và đã loại bỏ chính xác 100% các số Carmichael thử nghiệm.

### Câu 6: Sàng chia thử số nguyên tố nhỏ `<= 97` giúp giảm thời gian kiểm tra như thế nào?
- **Trả lời:** Phần lớn hợp số ngẫu nhiên chia hết cho ít nhất một số nguyên tố nhỏ. Thay vì chạy ngay `modpow` tốn kém trong Miller-Rabin, hàm `is_prime_miller_rabin` chia thử `n` cho 25 số nguyên tố đầu tiên (`<= 97`) bằng `div_mod_limb` `O(n)`. Thực nghiệm Tuần 3 trên 200 ứng viên lẻ 128-bit cho thấy thời gian giảm từ **63.3201 ms** xuống **43.0098 ms** (tăng tốc **1.47x**).

### Câu 7: Giải thích độ lệch giữa tốc độ tăng trưởng thực tế của C++ (512 -> 1024 bit chỉ 1.13x; -> 2048 bit là 2.21x) so với lý thuyết `O(k * n^2)` (~8x) khi benchmark qua `subprocess`?
- **Trả lời:** Về lý thuyết, khi số bit tăng gấp đôi (`k` tăng 2x, `n` tăng 2x), `O(k * n^2)` tăng 2 * 2^2 = **8x**. Tuy nhiên, `scripts/benchmark.py` gọi binary C++ qua `subprocess.run` mỗi lần đo, nên thời gian đo được bao gồm cả chi phí cố định khởi tạo tiến trình OS (~15–25 ms). Ở mức 512–1024 bit, chi phí khởi tạo tiến trình lấn át thời gian tính toán thực của `modpow`, làm tỉ lệ tăng trưởng đo được chỉ khoảng 1.13x–2.21x.

### Câu 8: Vì sao demo RSA 256/512-bit trong repo PHẢI gắn nhãn `"educational - NOT for production"`?
- **Trả lời:** Có 5 lý do chính:
  1) **Kích thước khóa nhỏ:** 256/512-bit dễ bị phân tích thừa số nguyên tố (chuẩn hiện nay >= 2048-bit).
  2) **Tốc độ chậm:** Thuật toán cổ điển `O(n^2)` và `O(k * n^2)` chưa tối ưu.
  3) **Thiếu padding an toàn:** Không có OAEP hay PKCS#1 v1.5, dễ bị tấn công đồng cấu.
  4) **PRNG không an toàn mật mã:** Dùng `std::mt19937_64` với seed cố định để tái lập, không phải CSPRNG.
  5) **Không chống timing side-channel:** Vòng lặp `modpow` rẽ nhánh theo bit bí mật `d`.

### Câu 9: Ý nghĩa của việc cross-check 1.050 cases (3.150 phép toán) với Python `int`/`pow` đạt 0 mismatches là gì?
- **Trả lời:** Python hỗ trợ số nguyên lớn chính xác tùy ý (arbitrary-precision) làm chuẩn tham chiếu (oracle). Việc đối chiếu ngẫu nhiên 1.050 bộ test ở cả 3 mức 256, 1024 và 2048 bit (tổng 3.150 phép toán `mul`, `div_mod`, `modpow`) với 0 sai lệch chứng minh cài đặt C++17 cơ số 2^32 xử lý đúng hoàn toàn các trường hợp nhớ/mượn, chuẩn hóa Knuth Algorithm D và dấu trong phép chia cắt cụt.

### Câu 10: Nếu có thêm 2 tuần, sẽ ưu tiên cải thiện gì?
- **Trả lời:** Em sẽ ưu tiên 4 hướng:
  1) Thay benchmark qua `subprocess` bằng **benchmark in-process** trong C++ để đo chính xác đường cong `O(k * n^2)` không bị nhiễu bởi chi phí tạo tiến trình.
  2) Cài đặt **Montgomery reduction** cho `modpow` để tránh phép chia `div_mod` ở mỗi bước nhân modulo.
  3) Dùng **CSPRNG** của hệ điều hành và **constant-time `modpow`** (Montgomery ladder) để chống timing side-channel.
  4) Bổ sung **OAEP padding** cho demo RSA.
