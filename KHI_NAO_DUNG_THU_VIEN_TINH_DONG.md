# Khi Nào Cần Thư Viện Tĩnh, Thư Viện Động, Hay Không Cần Cả Hai

## Phần 1 — Trường hợp KHÔNG cần thư viện tĩnh hay động

**Bối cảnh câu hỏi:** Code trên máy host, tạo 1 folder tên `test_prj`, trong đó có 1 file `sum.h` chứa prototype hàm tính tổng 2 số, 1 file `sum.c` implement hàm đó, 1 file `main.c` `#include <stdio.h>` và `"sum.h"`, cho phép nhập 2 số từ bàn phím, gọi hàm tính tổng, in kết quả ra terminal, và 1 `Makefile` để tạo file thực thi. Vậy trường hợp này cần biên dịch bằng thư viện tĩnh hay thư viện động?

**Trả lời:** Với đúng cấu trúc này, **không cần dùng thư viện tĩnh hay động cả**.

### Vấn đề cốt lõi: đây chưa phải là "thư viện"

Thư viện tĩnh (`.a`) hay thư viện động (`.so`) chỉ đặt ra khi bạn **chủ động đóng gói** code thành 1 sản phẩm độc lập, để:

- dùng lại ở **nhiều project khác nhau** mà không cần chép lại source, hoặc
- phân phối cho người khác dùng mà **không đưa source code** (chỉ đưa file `.h` + file `.a`/`.so` đã biên dịch sẵn).

Trong project `test_prj`, `sum.c`/`sum.h` chỉ là 1 phần **nội bộ** của chính project đó — viết ra, dùng ngay trong `main.c` của cùng project, không có ý định tách ra dùng ở đâu khác. Trường hợp này, cách làm chuẩn (và cũng chính là cách đã học ở bài `03_makefile_don_gian.md` với `lib.c`/`lib.h`) là: biên dịch `sum.c` thành file object `sum.o`, rồi **link trực tiếp** `sum.o` với `main.o` thành file thực thi — không đóng gói qua `.a` hay `.so` gì cả.

### Cấu trúc thư mục cụ thể

```text
test_prj/
├── sum.h        # khai bao prototype ham tinh tong
├── sum.c        # dinh nghia (implement) ham tinh tong
├── main.c       # nhap 2 so, goi ham tinh tong, in ket qua
└── Makefile     # tu dong hoa bien dich
```

### Nội dung từng file

```c
// sum.h
#ifndef SUM_H
#define SUM_H

int sum(int a, int b);   // prototype - chi khai bao "chu ky" ham, chua co than ham

#endif
```

```c
// sum.c
#include "sum.h"

int sum(int a, int b) {
    return a + b;
}
```

```c
// main.c
#include <stdio.h>
#include "sum.h"

int main(void) {
    int a, b;

    printf("Nhap so thu nhat: ");
    scanf("%d", &a);

    printf("Nhap so thu hai: ");
    scanf("%d", &b);

    int ketQua = sum(a, b);
    printf("Tong cua %d va %d la: %d\n", a, b, ketQua);

    return 0;
}
```

Giải thích nhanh vai trò từng file, để thấy rõ vì sao đây chỉ là 1 project bình thường chứ chưa phải "thư viện":

- `sum.h`: chỉ chứa **khai báo** (prototype) — giống như 1 "bản hợp đồng" nói cho `main.c` biết "có 1 hàm tên `sum`, nhận 2 số `int`, trả về 1 số `int`", nhưng không nói hàm đó làm gì bên trong.
- `sum.c`: chứa **định nghĩa** thật sự (implementation) của hàm `sum`, tuân theo đúng "hợp đồng" đã khai báo ở `sum.h`.
- `main.c`: `#include "sum.h"` để biết "hợp đồng" đó tồn tại và dùng được, gọi hàm `sum(a, b)` mà **không cần quan tâm** bên trong `sum.c` viết như thế nào — đây chính là ý nghĩa của việc tách khai báo (`.h`) ra khỏi định nghĩa (`.c`), một thói quen tốt **dù có đóng gói thành thư viện hay không**.
- Vì cả 3 file này nằm chung 1 project, được biên dịch và link cùng lúc bởi cùng 1 `Makefile`, `sum.c` ở đây đóng vai trò y hệt như 1 "file nguồn phụ" — không khác gì việc bạn tách `main.c` thành nhiều file cho code gọn gàng, dễ đọc, dễ bảo trì (đúng tinh thần bài `02_build_nhieu_file.md`), chứ chưa phải là hành động "xây dựng thư viện".

### Makefile tương ứng

```makefile
CC = gcc
CFLAGS = -Wall -Wextra
TARGET = main

$(TARGET): main.o sum.o
	$(CC) $(CFLAGS) -o $(TARGET) main.o sum.o

main.o: main.c sum.h
	$(CC) $(CFLAGS) -c main.c -o main.o

sum.o: sum.c sum.h
	$(CC) $(CFLAGS) -c sum.c -o sum.o

clean:
	rm -f $(TARGET) *.o
```

Chạy `make` → biên dịch `main.c` và `sum.c` thành `main.o`, `sum.o` → linker gộp thẳng 2 file object này lại thành 1 file thực thi `main` duy nhất. Đây gọi là **static linking ở cấp độ object file** — không phải "thư viện tĩnh" theo đúng nghĩa kỹ thuật (không có file `.a` nào được tạo ra), nhưng bản chất thì code của `sum.c` cũng **đã nằm hẳn trong file thực thi cuối cùng**, giống tinh thần của thư viện tĩnh.

### Biên dịch và chạy thử thực tế

```bash
cd test_prj
make
./main
```

Kết quả mẫu khi chạy:

```text
Nhap so thu nhat: 5
Nhap so thu hai: 3
Tong cua 5 va 3 la: 8
```

Kiểm chứng lại đúng như đã lập luận ở trên — file `main` chạy được **độc lập hoàn toàn**, không phụ thuộc file `.o`/`.c` nào khác nữa:

```bash
rm -f *.o sum.c sum.h main.c   # xoa het source va file object trung gian
./main                          # van chay OK, vi code cua sum.c da nam san trong file "main"
```

> Đây chính là điểm cần khắc sâu: dù không hề tạo ra `.a` hay `.so`, file thực thi `main` **vẫn tự chứa đủ mọi thứ cần thiết** để chạy — đúng bản chất "tĩnh" (self-contained), chỉ khác là không đi qua bước đóng gói `.a` chính thức vì không có nhu cầu tái sử dụng ở project khác.

### Vậy khi nào mới cần cân nhắc `.a` hay `.so` cho `sum.c`?

Chỉ khi có nhu cầu **tái sử dụng** thật sự, ví dụ:

| Tình huống | Nên làm gì |
| --- | --- |
| Chỉ dùng trong đúng 1 project như hiện tại | Biên dịch thẳng thành `.o`, link trực tiếp (như trên) — **không cần** `.a`/`.so` |
| Có 3-4 project C khác nhau đều cần dùng lại hàm `sum()` này | Đóng gói thành `libsum.a` (thư viện tĩnh) hoặc `libsum.so` (thư viện động), xem lại `HOC_NGON_NGU_LAP_TRINH_C_TREN_LINUX.md` mục 12 |
| Nếu đóng gói, chọn tĩnh hay động? | Với 1 hàm nhỏ như `sum()`, gần như chắc chắn nên chọn **tĩnh** (`.a`) — thư viện quá nhỏ để việc dùng chung `.so` giữa nhiều tiến trình mang lại lợi ích đáng kể (tiết kiệm RAM), trong khi lại phát sinh thêm rắc rối triển khai (`.so` phải có sẵn đúng chỗ, đúng version khi chạy — đúng vấn đề đã học ở bài Level 2.1 về sysroot) |

### Tóm lại

Với đúng project `test_prj`: **không phải chọn giữa tĩnh và động** — câu hỏi đúng ra nên là "biên dịch từng file `.c` thành `.o` rồi link trực tiếp", và bản thân cách này về hiệu quả thì tương đương thư viện tĩnh (code nằm gọn trong 1 file thực thi, chạy độc lập, không phụ thuộc file ngoài). Chỉ khi nào `sum.c` "lớn lên" thành thứ muốn dùng lại ở nhiều nơi, câu hỏi tĩnh/động mới thực sự có ý nghĩa để cân nhắc.

---

## Phần 2 — Tình huống cụ thể khi nào dùng thư viện tĩnh, khi nào dùng thư viện động

Để trả lời tường minh, dựng **2 tình huống thực tế cụ thể**, có cấu trúc thư mục, code đầy đủ, lệnh chạy thật, và giải thích **vì sao** tình huống đó buộc phải chọn tĩnh hoặc động — thay vì chỉ nói lý thuyết suông.

### Thư viện dùng chung cho cả 2 ví dụ

Giả sử có 1 thư viện tính toán nhỏ `mathutils` (cộng, trừ), muốn **dùng lại ở nhiều project khác nhau** — đây chính là điều kiện tiên quyết để câu hỏi tĩnh/động có ý nghĩa (khác với ví dụ `sum.c` ở Phần 1, chỉ dùng nội bộ 1 project).

```text
mathutils/
├── mathutils.h
└── mathutils.c
```

```c
// mathutils.h
#ifndef MATHUTILS_H
#define MATHUTILS_H

int cong(int a, int b);
int tru(int a, int b);

#endif
```

```c
// mathutils.c
#include "mathutils.h"

int cong(int a, int b) { return a + b; }
int tru(int a, int b)  { return a - b; }
```

---

### Tình huống 1 — NÊN dùng thư viện TĨNH (`.a`)

**Bối cảnh cụ thể:** Có 2 project embedded độc lập, mỗi project sẽ được `scp` lên 2 board Raspberry Pi **khác nhau**, ở 2 thời điểm khác nhau, không ai đảm bảo 2 board đó có môi trường giống hệt nhau. Muốn mỗi file thực thi **tự chứa đủ mọi thứ**, cắm lên board là chạy ngay, không phải lo "board này có sẵn thư viện chưa".

```text
app1/
├── main.c
app2/
├── main.c
```

```c
// app1/main.c
#include <stdio.h>
#include "../mathutils/mathutils.h"

int main(void) {
    printf("Tong: %d\n", cong(5, 3));
    return 0;
}
```

#### Bước 1 — Đóng gói `mathutils` thành thư viện tĩnh

```bash
cd mathutils
gcc -c mathutils.c -o mathutils.o     # bien dich binh thuong, chua can co gi dac biet
ar rcs libmathutils.a mathutils.o     # dong goi file .o thanh thu vien tinh
```

- `ar` (archiver): công cụ gộp nhiều file `.o` thành 1 file `.a` — bản chất `libmathutils.a` chỉ là 1 "kho lưu trữ" chứa các file object bên trong, chưa phải chương trình chạy được.
- `rcs`: `r` (thêm file vào archive), `c` (tạo mới nếu chưa có), `s` (sinh sẵn bảng chỉ mục symbol để linker tìm hàm nhanh hơn).

#### Bước 2 — Link vào `app1`

```bash
cd ../app1
gcc main.c -I../mathutils -L../mathutils -lmathutils -o app1
```

- `-I../mathutils`: báo compiler tìm `mathutils.h` ở đâu (cần lúc biên dịch).
- `-L../mathutils`: báo linker tìm file thư viện (`libmathutils.a`) ở thư mục nào.
- `-lmathutils`: link với thư viện tên `mathutils` (linker tự thêm tiền tố `lib` và đuôi `.a`/`.so` — quy ước đặt tên bắt buộc phải là `lib<tên>.a`).

#### Kiểm chứng bằng số liệu thật

```bash
file app1
# ELF 64-bit LSB executable, ..., statically linked with...
ldd app1
# "not a dynamic executable" hoac khong lien quan gi toi libmathutils
```

`ldd` (liệt kê thư viện động 1 file thực thi cần) sẽ **không** thấy `libmathutils` xuất hiện — vì code của nó đã được **copy thẳng** vào bên trong `app1` lúc link. Xóa hẳn `libmathutils.a` đi, `app1` **vẫn chạy bình thường**:

```bash
rm ../mathutils/libmathutils.a
./app1        # Van chay OK, in ra "Tong: 8"
```

Đây chính là bằng chứng cụ thể nhất của thư viện tĩnh: **nó chỉ cần thiết lúc build, không cần thiết lúc chạy.**

> Đúng bối cảnh embedded (Level 2): khi build tĩnh, không cần lo sysroot phải khớp runtime với board — vì không có `.so` nào cần tìm lúc chạy nữa (đúng như bảng so sánh ở bài Level 2.1).

---

### Tình huống 2 — NÊN dùng thư viện ĐỘNG (`.so`)

**Bối cảnh cụ thể:** Ngược lại — có **5-6 chương trình khác nhau cùng chạy trên 1 board Pi duy nhất** (ví dụ: 1 service đọc cảm biến, 1 service điều khiển động cơ, 1 service ghi log ra file, đều dùng chung `mathutils` để tính toán). Cả 5-6 chương trình này **cùng nằm trên 1 thiết bị**, do chính người dùng build và triển khai đồng bộ, và muốn:

1. **Tiết kiệm dung lượng flash** trên board — thay vì mỗi binary đều mang theo 1 bản copy `mathutils` giống hệt nhau (lãng phí nếu thư viện lớn), chỉ giữ **1 bản `.so` duy nhất** dùng chung.
2. **Tiết kiệm RAM lúc chạy** — khi cả 5-6 tiến trình cùng chạy 1 lúc, kernel chỉ cần nạp **1 bản** code của `.so` vào RAM vật lý, các tiến trình cùng "trỏ" tới bản đó (cơ chế shared pages), thay vì mỗi tiến trình tự có 1 bản riêng trong RAM.
3. Khi sửa lỗi trong `mathutils` (ví dụ hàm `tru()` bị sai), muốn **chỉ build lại `.so`**, thay hẳn 1 file duy nhất trên board — **không cần build lại cả 5-6 chương trình**.

#### Bước 1 — Đóng gói `mathutils` thành thư viện động

```bash
cd mathutils
gcc -fPIC -c mathutils.c -o mathutils.o
gcc -shared -o libmathutils.so mathutils.o
```

- `-fPIC` (Position Independent Code): bắt buộc phải có khi build cho `.so`. Vì `.so` sẽ được nhiều tiến trình khác nhau nạp vào **những vị trí bộ nhớ khác nhau** (địa chỉ RAM lúc chạy không cố định trước), code bên trong phải được sinh ra theo kiểu "không phụ thuộc địa chỉ tuyệt đối" thì mới dùng chung được ở nhiều vị trí như vậy. Thư viện tĩnh không cần cờ này vì code của nó bị "nhúng cứng" vào 1 file thực thi cụ thể ngay lúc link, không cần linh hoạt vị trí.
- `-shared`: báo cho `gcc` biết đang tạo ra 1 thư viện động, không phải file thực thi thông thường.

#### Bước 2 — Link `app1`/`app2` với bản `.so` này

```bash
cd ../app1
gcc main.c -I../mathutils -L../mathutils -lmathutils -o app1
```

Lệnh link **giống hệt** tình huống tĩnh — điểm khác biệt nằm ở chỗ: nếu trong thư mục `../mathutils` **chỉ có** `libmathutils.so` (không có `.a`), `gcc` sẽ tự động chọn link động.

#### Kiểm chứng — điểm khác biệt cốt lõi

```bash
file app1
# ELF 64-bit LSB executable, ..., dynamically linked, ...
ldd app1
# libmathutils.so => not found   <-- LỖI, vì .so chưa nằm ở nơi he thong tim thay
```

Đây chính là bản chất của thư viện động: `app1` giờ **cần** `libmathutils.so` phải có mặt lúc chạy. Chạy thẳng sẽ báo lỗi:

```bash
./app1
# error while loading shared libraries: libmathutils.so: cannot open shared object file
```

Sửa bằng 1 trong 2 cách (đã học ở bài thư viện động, Level 0):

```bash
export LD_LIBRARY_PATH=../mathutils:$LD_LIBRARY_PATH
./app1
# Tong: 8   <-- chay duoc
```

#### Minh chứng "sửa 1 chỗ, cả 2 chương trình cùng cập nhật" — điểm mạnh riêng biệt của thư viện động

```bash
# Gia su sua lai ham cong() trong mathutils.c, vi du them log:
# int cong(int a, int b) { printf("Dang cong...\n"); return a + b; }

cd mathutils
gcc -fPIC -c mathutils.c -o mathutils.o
gcc -shared -o libmathutils.so mathutils.o   # build lai .so

cd ../app1
./app1     # KHONG build lai app1, nhung hanh vi da thay doi vi .so vua duoc thay
```

`app1` và `app2` **không cần build lại** — cả 2 tự động dùng bản `.so` mới ngay khi file được thay. Đây là điều **không thể làm được** với thư viện tĩnh (muốn sửa `libmathutils.a` thì bắt buộc phải build lại từng chương trình đã link tĩnh với nó).

---

## Bảng đối chiếu quyết định — dựa trên đặc điểm cụ thể của bài toán

| Đặc điểm bài toán | Chọn |
| --- | --- |
| Thư viện chỉ dùng trong **1 project duy nhất**, không có ý định tái sử dụng | Không cần `.a`/`.so` gì cả — link `.o` trực tiếp (xem Phần 1) |
| Nhiều chương trình dùng chung thư viện, nhưng **mỗi chương trình triển khai độc lập**, ở **thời điểm/thiết bị khác nhau**, ưu tiên "cắm là chạy" | **Tĩnh** |
| Nhiều chương trình **cùng chạy trên 1 thiết bị, cùng lúc**, do tự quản lý đồng bộ, muốn tiết kiệm flash/RAM | **Động** |
| Cần khả năng **vá lỗi/cập nhật thư viện độc lập** mà không build lại toàn bộ hệ thống | **Động** |
| Thư viện rất nhỏ (như `mathutils` ở đây) | Xu hướng nghiêng về **tĩnh** — lợi ích tiết kiệm RAM/flash của `.so` không đáng kể với thư viện vài KB, trong khi rủi ro thiếu `.so` lúc chạy (`cannot open shared object file`) là có thật |
| Thư viện rất lớn (ví dụ OpenCV, Qt, `libcurl`) và có nhiều chương trình cùng dùng | **Động** — nếu build tĩnh, mỗi chương trình sẽ "cõng" thêm hàng chục MB giống hệt nhau, rất lãng phí |

## Vì sao đây là câu hỏi quan trọng riêng với embedded Linux

Trên máy tính thường (RAM/ổ cứng dư dả), sự khác biệt này ít bị để ý. Nhưng trên board như Raspberry Pi (RAM giới hạn, thẻ SD dung lượng có hạn), lựa chọn tĩnh/động **ảnh hưởng thật đến tài nguyên hệ thống** — và đây cũng chính là lý do vì sao bài Level 2.1 (Cross-Compile Toolchain và Sysroot) nhấn mạnh sysroot: **chỉ khi build động (Tình huống 2), sysroot mới thực sự "sống còn"** — vì lúc đó board bắt buộc phải có sẵn đúng bản `.so` khớp phiên bản, còn build tĩnh (Tình huống 1) thì hoàn toàn miễn nhiễm với vấn đề đó.
