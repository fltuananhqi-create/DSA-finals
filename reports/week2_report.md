# Bao cao Tuan 2/4 - De tai: Multiple Precision Division and Modular Exponentiation

Sinh vien: Nguyen Tuan Anh - MSSV: 25110008
Giang vien huong dan: Huynh Xuan Phung

---

## 1. Cong viec da lam va so gio

Tong thoi gian thuc hien: ~12 gio.

Tiep noi tu ma nguon C cua vong truoc (`bigint_hoang.c`, `bigint_phuc.c` dung co so 10^4 va bi loi ep kieu `uint64_t` o `modexp`), trong tuan 2 em da nang cap va cai dat lai toan bo bang C++17 theo co so 2^32 little-endian (`std::vector<uint32_t> limbs`, `int sign`):
- Cac ham nen tang va chuyen doi trong `src/bigint.h` va `src/bigint.cpp`: `trim()`, `compare_abs()`, `from_uint64()`, `from_string()`, `to_string()`.
- So hoc co ban: `add()`, `sub()`, `mul()` (schoolbook O(n^2) dung bien trung gian `uint64_t` / `int64_t`).
- Phep chia `div_mod()`: ke thua thuat toan D cua Knuth tu `bigint_phuc.c`, cai dat lai trong co so 2^32 voi chia 1-limb (`div_mod_limb`), buoc chuan hoa D1 (`shl_bits`), uoc luong thuong D3, nhan-tru D4, hoan tra D6 va giai chuan hoa D8 (`shr_bits`).
- Luy thua modulo `modpow()`: cai dat square-and-multiply duyet truc tiep tung bit cua `BigInt` so mu tu bit cao nhat xuong bit 0, khac phuc triet de loi tran so mu 64-bit cua phien ban C cu.
- Viet bo kiem thu `tests/test_bigint.cpp` va script doi chieu `scripts/verify_python.py`; bien dich voi `g++ -std=c++17 -O2 -Wall -Wextra` (0 canh bao) va luu log vao `evidence/week2_test_output.txt`.

---

## 2. Link repo GitHub va cac link commit tuan 2

- Link repo GitHub: https://github.com/fltuananhqi-create/DSA-finals
- Cac link commit tuan 2:
  - Commit 1 (`src/bigint.h`, `src/bigint.cpp`, `.gitignore`): <DAN_LINK_COMMIT_1_VAO_DAY>
  - Commit 2 (`tests/test_bigint.cpp`, `scripts/verify_python.py`, `evidence/week2_test_output.txt`): <DAN_LINK_COMMIT_2_VAO_DAY>
  - Commit 3 (`reports/week2_report.md`): <DAN_LINK_COMMIT_3_VAO_DAY>

---

## 3. Ket qua / Minh chung

- Log ket qua chay bo kiem thu C++17 (7/7 nhom test PASS, bao gom test lai vi du tay tuan 1 `123456 / 78 = (1582, 60)`, `13^21 mod 53 = 36` va ca so mu > 64 bit `2^(2^100) mod 1000000007 = 41558481`):
  https://github.com/fltuananhqi-create/DSA-finals/blob/main/evidence/week2_test_output.txt

---

## 4. Individual Teach-Back & Phan tich do phuc tap nhap

### Giai thich tung doan ham `modpow(base, exp, mod)` (`src/bigint.cpp`)
- Kiem tra dieu kien bien: `mod <= 0` hoac `exp < 0` nem `std::invalid_argument`; `mod == 1` tra ve `0`; `exp == 0` tra ve `1`.
- Chuan hoa co so: `b = div_mod(base, mod).second`, neu `b < 0` thi cong them `mod` de dua ve mien `[0, mod - 1]`.
- Khoi tao `result = 1` va duyet tung limb cua `exp` tu limb cao nhat (`exp.limbs.size() - 1`) xuong `0`, trong moi limb duyet tung bit tu MSB (`31 - clz32(limb)` o limb dau tien, `31` o cac limb sau) xuong bit `0`:
  - Moi buoc luon binh phuong: `result = (result * result) mod mod`.
  - Neu bit hien tai cua `exp` bang 1: `result = (result * b) mod mod`.
- Bat bien vong lap (Loop Invariant): Truoc moi lan xu ly bit thu `t` (tinh tu MSB xuong), gia tri `result` luon bang `(b ^ prefix_bits) mod mod`, trong do `prefix_bits` la gia tri nhi phan tao boi cac bit da duyet tu MSB den bit `t + 1`. Khi duyet het bit `0`, `prefix_bits == exp` nen `result == (b ^ exp) mod mod`.

### Dan xuat do phuc tap nhap
Goi `n` la so limb cua toan hang lon nhat (`n = ceil(so_bit / 32)`):
- `add` / `sub`: duyet tuyen tinh qua tung limb -> `O(n)`.
- `mul`: hai vong lap long nhau qua `n` limb cua `a` va `m` limb cua `b` -> `O(n * m)` (hay `O(n^2)` khi `n == m`).
- `div_mod` (Knuth Algorithm D): voi `u` co `m + n` limb va `v` co `n` limb, vong lap ngoai chay `m + 1` lan, moi lan nhan-tru va co the cong bu `n` limb -> `O((m + 1) * n)` (hay `O(n^2)`).
- `modpow`: so mu `exp` co `k` bit; moi bit thuc hien 1 lan binh phuong + toi da 1 lan nhan, moi phep nhan + chia lay du ton `O(n^2)` -> tong `O(k * n^2)`.

### Anh xa Syllabus (Appendix A - Project #30)
- Arrays: bieu dien so nguyen da chinh xac bang mang dong `std::vector<uint32_t>` co so 2^32.
- Divide & conquer / Numerical algorithms: chia dai co dien (Knuth Algorithm D), luy thua nhi phan (repeated squaring), phan tich do phuc tap theo so chu so (limb) va so bit.

---

## 5. Phat hien sai sot cua AI va cach xu ly

1. **Sai sot o vi du tinh tay trong nhap Tuan 1:** Trong nhap text Tuan 1, AI ghi nhan nham ket qua `13^21 mod 53 = 38`. Khi dua vao `tests/test_bigint.cpp`, chuong trinh C++17 tra ve `36` va bao loi assertion. Em da tinh tay lai theo tung buoc binh phuong (`13^16 = 24`, `13^4 = 47`, `13^1 = 13` mod 53 -> `24 * 47 * 13 mod 53 = 36`), xac nhan ket qua `36` la dung va sua lai test case.
2. **Bieu thuc implementation-defined trong `div_mod_knuth`:** Trong `src/bigint.cpp`, dong `borrow = static_cast<int64_t>(p >> 32) - (sub >> 32)` thuc hien phep dich phai `>> 32` tren bien co dau `int64_t sub`. Theo chuan C++17, right-shift tren so am la implementation-defined (du tren GCC x86_64 van chay dung nhu arithmetic shift). Em da ghi chu lai de luu y chuyen sang phep chia/chuan hoa an toan hon neu port sang trinh bien dich khac.

---

## 6. Ke hoach Tuan 3

- Cai dat kiem tra so nguyen to `is_prime_miller_rabin` (it nhat 20 vong ngau nhien + cac co so nho xac dinh).
- Xay dung demo RSA 256-bit va 512-bit (sinh khoa, ma hoa/giai ma >= 10 thong diep ngau nhien, gan nhan bat buoc `"educational - NOT for production"`).
- Do hieu nang (benchmark) theo kich thuoc khoa 512 / 1024 / 2048 bit va phan tich bai bao RSA 1978.
