# LẬP TRÌNH C TRÊN UBUNTU (Fresher → Junior → Lập trình hệ thống Linux)

> Tài liệu này tổng hợp lại toàn bộ kiến thức C cần có khi làm việc trên Linux, từ cú pháp cơ bản (biến, kiểu dữ liệu, điều kiện, vòng lặp, mảng, chuỗi, con trỏ, struct, cấp phát bộ nhớ) đến các chủ đề gắn với môi trường Linux (biên dịch, thư viện tĩnh/động, Makefile, debug, cross-compile), và tiếp tục mở rộng sang **lập trình hệ thống Linux** (mục 16–24: thao tác bit, `mmap`, tiến trình, file descriptor/`ioctl`, I/O multiplexing, đa luồng, IPC, signal) — đây là nền tảng bắt buộc trước khi học viết kernel module/character device driver, định hướng cho người đang chuyển sang embedded Linux.

## Mục lục

1. Compiler với GCC và G++
2. Cấu trúc một chương trình C, kiểu dữ liệu, biến, toán tử
3. Xuất/nhập dữ liệu
4. Cấu trúc điều khiển (rẽ nhánh, vòng lặp)
5. Mảng (Array)
6. Chuỗi (String) trong C
7. Con trỏ (Pointer)
8. Truyền tham số và truyền đối số cho hàm
9. Cấp phát bộ nhớ động (Dynamic Memory)
10. Struct, Union, Enum, Typedef
11. Làm việc với File trong C
12. Liên kết tĩnh và liên kết động
13. Makefile cơ bản
14. Debug với `gdb` và kiểm tra lỗi bộ nhớ với `valgrind`
15. Cross-compile — biên dịch cho kiến trúc khác
16. Thao tác bit (Bitwise Operations) — nền tảng bắt buộc cho lập trình driver
17. Duyệt thư mục và lấy thông tin file (`stat`, `opendir`/`readdir`)
18. Cấp phát bộ nhớ nâng cao: `mmap`
19. Tiến trình (Process): `fork`, `exec`, `wait`, zombie process
20. I/O mức thấp: file descriptor và system call (nền tảng giao tiếp với driver)
21. I/O multiplexing: `poll`, `select`, `epoll`
22. Lập trình đa luồng (`pthread`): tạo, join, mutex, condition variable, race condition, deadlock
23. Giao tiếp liên tiến trình (IPC): Pipe, FIFO, Message Queue, Shared Memory, Semaphore
24. Xử lý tín hiệu (Signal Handling)

---

## 1. Compiler với GCC và G++

### 1.1. Chương trình trên Linux

- Dùng công cụ `gcc` cho các chương trình viết bằng `C`, dùng `g++` cho các chương trình viết bằng `C++`.
- Trình biên dịch `gcc` thường được đặt trong thư mục `/usr/bin` hoặc `/usr/local/bin`. Khi biên dịch, `gcc` cần đến nhiều tập tin hỗ trợ nằm trong những thư mục khác nhau:
  - Tập tin tiêu đề (header) của `C` thường nằm trong `/usr/include` hoặc `/usr/local/include`.
  - Tập tin thư viện liên kết thường được `gcc` tìm trong `/lib` hoặc `/usr/local/lib`.
  - Các thư viện chuẩn của `gcc` thường đặt trong `/usr/lib/gcc/<kiến_trúc>/<phiên_bản>/` (ví dụ `/usr/lib/gcc/x86_64-linux-gnu/13/`).

### 1.2. Các tập tin tiêu đề (header)

- Tập tin tiêu đề trong `C` định nghĩa hàm và khai báo cần thiết cho quá trình biên dịch. Hầu hết chương trình trên Linux sử dụng các header trong `/usr/include` hoặc thư mục con bên trong (ví dụ `/usr/include/sys`).
- Nếu có tập tin tiêu đề riêng nằm ở thư mục khác thư mục mặc định, có thể chỉ rõ đường dẫn khi biên dịch bằng tùy chọn `-I`:

```bash
gcc -I/usr/mypro/include test.c -o test
```

### 1.3. Quá trình biên dịch một file

Trước khi chạy chương trình, cần kiểm tra phiên bản `gcc`/`g++` (`gcc --version`), nếu chưa có thì cài đặt (`sudo apt install build-essential`).

Chương trình mẫu:

```c
#include <stdio.h>

int main() {
    printf("hello world!");
    return 0;
}
```

Các bước biên dịch:

```bash
# B1: Tạo ra file .o (object) — chỉ biên dịch, chưa liên kết
$ gcc -c hello.c

# B2: Liên kết các file cần thiết, tạo file thực thi
$ gcc -o hello.out hello.o

# B3: Thực thi chương trình
$ ./hello.out
```

Thu gọn quá trình biên dịch, không cần tạo ra file `.o` trung gian:

```bash
gcc -o hello_out hello.c
```

Có sửa code thì phải biên dịch lại (biên dịch không tự động).

> **Nên bật cảnh báo khi biên dịch:** ngay từ khi mới học nên tập thói quen biên dịch kèm `-Wall -Wextra` để trình biên dịch cảnh báo các lỗi tiềm ẩn (biến khai báo nhưng không dùng, so sánh nhầm kiểu dữ liệu, thiếu `return`...) — những lỗi này vẫn biên dịch được bình thường nhưng dễ gây bug khó tìm khi chạy.
>
> ```bash
> gcc -Wall -Wextra -o hello hello.c
> ```

### 1.4. Định dạng file thực thi trên Linux — ELF

File thực thi mà GCC sinh ra trên Linux (như `hello` ở ví dụ trên) không phải file `.exe` như Windows, mà theo định dạng **ELF (Executable and Linkable Format)** — định dạng chuẩn cho file thực thi, file object (`.o`), và thư viện chia sẻ (`.so`) trên Linux.

Có thể kiểm tra 1 file có đúng là ELF không, và ELF đó dành cho kiến trúc CPU nào, bằng lệnh `file`:

```bash
file hello
# hello: ELF 64-bit LSB pie executable, x86-64, ...
```

Thông tin này đặc biệt hữu ích khi làm việc với cross-compile (mục 15) — dùng để xác nhận file thực thi vừa biên dịch chéo có đúng kiến trúc CPU đích (ví dụ ARM) hay không, trước khi copy sang board thật.

---

## 2. Cấu trúc một chương trình C, kiểu dữ liệu, biến, toán tử

### 2.1. Cấu trúc chương trình C tối thiểu

```c
#include <stdio.h>   // chỉ thị tiền xử lý (preprocessor) — nhúng nội dung header vào trước khi biên dịch

int main(void) {      // hàm main: điểm bắt đầu thực thi của mọi chương trình C
    // thân hàm
    return 0;          // trả về 0 cho hệ điều hành = chương trình kết thúc thành công
}
```

- Mọi chương trình C phải có đúng 1 hàm `main`.
- `return 0;` ở cuối `main` báo cho hệ điều hành biết chương trình chạy thành công; giá trị khác 0 thường quy ước là có lỗi (có thể kiểm tra bằng `echo $?` trên shell sau khi chạy chương trình).

### 2.2. Kiểu dữ liệu cơ bản

| Kiểu | Ý nghĩa | Kích thước phổ biến (x86_64 Linux) |
| --- | --- | --- |
| `char` | ký tự / số nguyên rất nhỏ | 1 byte |
| `int` | số nguyên | 4 byte |
| `short` | số nguyên ngắn | 2 byte |
| `long` | số nguyên dài | 8 byte (Linux 64-bit) |
| `float` | số thực dấu chấm động | 4 byte |
| `double` | số thực độ chính xác cao hơn | 8 byte |
| `unsigned <kiểu>` | chỉ chứa giá trị không âm | tùy kiểu gốc |

- Kích thước thực tế phụ thuộc kiến trúc và trình biên dịch — muốn biết chính xác trên máy đang dùng, dùng toán tử `sizeof`:

```c
#include <stdio.h>

int main(void) {
    printf("sizeof(int) = %zu byte\n", sizeof(int));
    printf("sizeof(double) = %zu byte\n", sizeof(double));
    return 0;
}
```

> Lưu ý: `sizeof` trả về kiểu `size_t` (số nguyên không dấu), khi in bằng `printf` dùng định dạng `%zu`.

### 2.3. Biến và hằng số

```c
int a = 10;          // biến, có thể thay đổi giá trị
const int MAX = 100; // hằng số, không thể gán lại giá trị sau khi khởi tạo
#define PI 3.14159    // hằng số kiểu macro (tiền xử lý thay thế văn bản trước khi biên dịch)
```

- Nên ưu tiên `const` hơn `#define` cho hằng số có kiểu dữ liệu rõ ràng, vì `const` được trình biên dịch kiểm tra kiểu còn `#define` chỉ là thay thế văn bản thuần túy.

### 2.4. Toán tử

| Nhóm | Toán tử | Ví dụ |
| --- | --- | --- |
| Số học | `+ - * / %` | `a % b` (lấy dư, chỉ áp dụng cho số nguyên) |
| Gán | `= += -= *= /= %=` | `a += 5;` tương đương `a = a + 5;` |
| So sánh | `== != > < >= <=` | `if (a == b)` |
| Logic | `&& \|\| !` | `if (a > 0 && b > 0)` |
| Tăng/giảm | `++ --` | `i++` (hậu tố), `++i` (tiền tố) |
| Bit | `& \| ^ ~ << >>` | `flags \|= (1 << 3);` — thường gặp khi lập trình thanh ghi vi điều khiển |

> Với người có nền tảng vi điều khiển (ESP32/STM32), toán tử bit (`&`, `|`, `^`, `<<`, `>>`) sẽ rất quen thuộc vì hay dùng để set/clear/toggle từng bit trong thanh ghi. Bảng trên chỉ giới thiệu cú pháp — xem phân tích đầy đủ (set/clear/toggle/check bit, bitmask, bit-field trong struct) ở [Mục 16 — Thao tác bit (Bitwise Operations)](#16-thao-tác-bit-bitwise-operations--nền-tảng-bắt-buộc-cho-lập-trình-driver) ở phần sau tài liệu này.

---

## 3. Xuất/nhập dữ liệu

### 3.1. Xuất dữ liệu ra màn hình

Trong `C`, thường dùng các hàm sau để xuất dữ liệu ra màn hình (stdout).

- `printf`
  - Mục đích: in chuỗi có định dạng, biến, số, ký tự.
  - Cú pháp: `int printf(const char *format, ...);`
  - Ví dụ:

```c
#include <stdio.h>

int main(void) {
    int a = 10;
    double b = 3.14;
    printf("Gia tri a = %d, b = %.2f\n", a, b);
    return 0;
}
```

```bash
gcc -o out_printf example_printf.c
./out_printf
```

- `puts`
  - Mục đích: in một chuỗi kèm ký tự xuống dòng.
  - Cú pháp: `int puts(const char *s);`

```c
#include <stdio.h>

int main(void) {
    puts("Hello, Ubuntu C programming!");
    return 0;
}
```

- `putchar`
  - Mục đích: in một ký tự (`char`).
  - Cú pháp: `int putchar(int char);`

```c
#include <stdio.h>

int main(void) {
    const char *s = "ABC";
    while (*s) {
        putchar(*s++);
    }
    putchar('\n');
    return 0;
}
```

Ghi chú: luôn `#include <stdio.h>`. Dùng theo nhu cầu: `printf` cho in có định dạng, `puts` cho in nhanh 1 chuỗi kèm xuống dòng, `putchar` cho in ký tự.

### 3.2. Nhập dữ liệu từ bàn phím

- `scanf`
  - Mục đích: đọc dữ liệu có định dạng từ stdin và gán vào biến.
  - Cú pháp: `int scanf(const char *format, ...);`
  - Đọc số, ký tự, chuỗi không có khoảng trắng (chuỗi dừng ở khoảng trắng).
  - Trả về: số đối số thành công được đọc, hoặc `EOF`.
  - Lưu ý: luôn giới hạn độ dài khi đọc chuỗi (ví dụ `"%31s"`) để tránh tràn bộ đệm.

```c
#include <stdio.h>

int main(void) {
    int a;
    float b;
    char name[32];

    printf("Nhap so nguyen: ");
    if (scanf("%d", &a) != 1) { printf("Nhap khong hop le\n"); return 1; }

    printf("Nhap so thuc: ");
    if (scanf("%f", &b) != 1) { printf("Nhap khong hop le\n"); return 1; }

    printf("Nhap ten (khong khoang trang): ");
    if (scanf("%31s", name) != 1) { printf("Nhap khong hop le\n"); return 1; }

    printf("a=%d, b=%.2f, name=%s\n", a, b, name);
    return 0;
}
```

- `fgets`
  - Mục đích: đọc một dòng (bao gồm khoảng trắng) từ stdin, an toàn cho buffer.
  - Cú pháp: `char *fgets(char *s, int n, FILE *stream);`
  - Trả về: con trỏ tới `s`, hoặc `NULL` nếu lỗi/EOF.
  - Lưu ý: `fgets` giữ lại ký tự `'\n'` nếu còn chỗ; có thể loại bỏ bằng cách thay `'\n'` bằng `'\0'`.

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char line[128];

    printf("Nhap mot dong: ");
    if (fgets(line, sizeof(line), stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        printf("Ban da nhap: %s\n", line);
    }
    return 0;
}
```

- `getchar` / `putchar`
  - Mục đích: đọc/ghi ký tự đơn lẻ.
  - Cú pháp: `int getchar(void);`, `int putchar(int c);`

```c
#include <stdio.h>

int main(void) {
    int c;
    printf("Nhap cac ky tu (Ctrl+D de ket thuc):\n");
    while ((c = getchar()) != EOF) {
        putchar(c);
    }
    return 0;
}
```

- `sscanf`
  - Mục đích: phân tích cú pháp dữ liệu từ một chuỗi trong bộ nhớ (không phải từ stdin).
  - Cú pháp: `int sscanf(const char *str, const char *format, ...);`
  - Dùng khi đã đọc dòng bằng `fgets` và muốn tách giá trị.

```c
#include <stdio.h>

int main(void) {
    char buf[] = "10 3.14 Hello";
    int i; float f; char s[16];
    if (sscanf(buf, "%d %f %15s", &i, &f, s) == 3) {
        printf("i=%d, f=%.2f, s=%s\n", i, f, s);
    }
    return 0;
}
```

- `gets` (KHÔNG NÊN DÙNG): không an toàn do tràn bộ đệm, đã bị loại bỏ khỏi chuẩn C11. Dùng `fgets` thay thế.

Thực hành tốt:

- Luôn kiểm tra giá trị trả về của hàm nhập.
- Dùng `fgets` + `sscanf` để an toàn khi đọc dòng chứa khoảng trắng.
- Khi kết hợp `scanf` và `fgets` trong cùng chương trình, cần loại bỏ ký tự `'\n'` còn sót lại trong bộ đệm stdin trước khi gọi `fgets` (do `scanf` không tiêu thụ ký tự xuống dòng sau khi đọc số).

Ví dụ kết hợp an toàn (`fgets` + `sscanf`):

```c
#include <stdio.h>

int main(void) {
    char line[128];
    int a; float b;

    printf("Nhap du lieu (a b): ");
    if (fgets(line, sizeof(line), stdin) && sscanf(line, "%d %f", &a, &b) == 2) {
        printf("a=%d, b=%.2f\n", a, b);
    } else {
        printf("Nhap khong hop le\n");
    }
    return 0;
}
```

Kết luận: chọn `scanf` cho trường hợp đơn giản không có khoảng trắng; chọn `fgets` (kết hợp `sscanf`) để an toàn và xử lý dòng có khoảng trắng; dùng `getchar` khi cần xử lý từng ký tự.

---

## 4. Cấu trúc điều khiển (rẽ nhánh, vòng lặp)

### 4.1. Câu lệnh điều kiện `if / else if / else`

```c
#include <stdio.h>

int main(void) {
    int diem = 75;

    if (diem >= 90) {
        printf("Xep loai: Gioi\n");
    } else if (diem >= 70) {
        printf("Xep loai: Kha\n");
    } else if (diem >= 50) {
        printf("Xep loai: Trung binh\n");
    } else {
        printf("Xep loai: Yeu\n");
    }
    return 0;
}
```

### 4.2. Câu lệnh `switch`

- Dùng khi so sánh 1 biến với nhiều giá trị cụ thể (thường là số nguyên hoặc `char`), thay thế cho chuỗi `if/else if` dài.
- Mỗi nhánh `case` cần có `break;` để tránh "rơi" (fall-through) xuống case tiếp theo, trừ khi cố ý muốn nhiều case dùng chung 1 khối lệnh.

```c
#include <stdio.h>

int main(void) {
    int thu = 3;

    switch (thu) {
        case 1:
            printf("Thu Hai\n");
            break;
        case 2:
            printf("Thu Ba\n");
            break;
        case 3:
            printf("Thu Tu\n");
            break;
        default:
            printf("Ngay khac\n");
            break;
    }
    return 0;
}
```

### 4.3. Vòng lặp `for`

```c
#include <stdio.h>

int main(void) {
    for (int i = 1; i <= 5; i++) {
        printf("i = %d\n", i);
    }
    return 0;
}
```

### 4.4. Vòng lặp `while` và `do...while`

- `while`: kiểm tra điều kiện trước, có thể không chạy lần nào nếu điều kiện sai ngay từ đầu.
- `do...while`: chạy thân vòng lặp ít nhất 1 lần rồi mới kiểm tra điều kiện.

```c
#include <stdio.h>

int main(void) {
    int i = 1;
    while (i <= 5) {
        printf("while: i = %d\n", i);
        i++;
    }

    int j = 1;
    do {
        printf("do-while: j = %d\n", j);
        j++;
    } while (j <= 5);

    return 0;
}
```

### 4.5. `break` và `continue`

- `break`: thoát ngay khỏi vòng lặp (hoặc `switch`) đang chứa nó.
- `continue`: bỏ qua phần còn lại của lần lặp hiện tại, nhảy tới lần kiểm tra điều kiện tiếp theo.

```c
#include <stdio.h>

int main(void) {
    for (int i = 1; i <= 10; i++) {
        if (i == 6) break;             // dừng hẳn vòng lặp khi i = 6
        if (i % 2 == 0) continue;      // bỏ qua số chẵn
        printf("So le: %d\n", i);
    }
    return 0;
}
```

---

## 5. Mảng (Array)

### 5.1. Mảng một chiều

- Mảng là một dãy các phần tử **cùng kiểu dữ liệu**, được cấp phát liên tiếp nhau trong bộ nhớ.
- Chỉ số mảng trong C bắt đầu từ `0`.

```c
#include <stdio.h>

int main(void) {
    int arr[5] = {10, 20, 30, 40, 50};

    for (int i = 0; i < 5; i++) {
        printf("arr[%d] = %d\n", i, arr[i]);
    }

    // Lấy kích thước mảng (chỉ đúng khi mảng còn "sống" trong cùng phạm vi khai báo)
    int soPhanTu = sizeof(arr) / sizeof(arr[0]);
    printf("So phan tu: %d\n", soPhanTu);

    return 0;
}
```

> Lưu ý quan trọng: C **không kiểm tra tràn chỉ số mảng** (ví dụ truy cập `arr[10]` với mảng chỉ có 5 phần tử) — chương trình vẫn biên dịch và có thể chạy nhưng gây lỗi truy cập vùng nhớ ngoài phạm vi (undefined behavior), là một trong những lỗi phổ biến nhất khi mới học C. Dùng `valgrind` (xem mục 14) để phát hiện lỗi loại này.

### 5.2. Mảng nhiều chiều

```c
#include <stdio.h>

int main(void) {
    int matrix[2][3] = {
        {1, 2, 3},
        {4, 5, 6}
    };

    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
    return 0;
}
```

### 5.3. Mảng và hàm

- Khi truyền mảng cho hàm, thực chất C truyền **con trỏ tới phần tử đầu tiên** của mảng (không truyền bản sao toàn bộ mảng), nên hàm cần biết thêm số phần tử qua 1 tham số riêng.

```c
#include <stdio.h>

void inMang(int a[], int n) {   // a[] tương đương int *a
    for (int i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
}

int main(void) {
    int arr[4] = {1, 2, 3, 4};
    inMang(arr, 4);
    return 0;
}
```

---

## 6. Chuỗi (String) trong C

- C không có kiểu `string` riêng — chuỗi được biểu diễn bằng mảng `char` kết thúc bằng ký tự `'\0'` (null terminator).

```c
char s1[] = "Hello";        // mảng 6 phần tử: 'H','e','l','l','o','\0'
char s2[20] = "Hi";         // mảng 20 phần tử, chỉ 3 phần tử đầu được dùng
char *s3 = "Hello";         // con trỏ trỏ tới chuỗi hằng (string literal) — không nên sửa nội dung qua s3
```

### 6.1. Các hàm thường dùng trong `<string.h>`

| Hàm | Công dụng |
| --- | --- |
| `strlen(s)` | trả về độ dài chuỗi (không tính `'\0'`) |
| `strcpy(dest, src)` | sao chép chuỗi `src` vào `dest` (không kiểm tra kích thước `dest` — dễ tràn bộ đệm) |
| `strncpy(dest, src, n)` | sao chép tối đa `n` ký tự, an toàn hơn `strcpy` |
| `strcat(dest, src)` | nối chuỗi `src` vào cuối `dest` |
| `strcmp(s1, s2)` | so sánh 2 chuỗi, trả về `0` nếu bằng nhau |
| `strchr(s, c)` | tìm ký tự `c` đầu tiên trong chuỗi `s` |
| `strstr(s1, s2)` | tìm chuỗi con `s2` trong `s1` |

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char ho[20] = "Nguyen";
    char ten[] = " Van A";

    printf("Do dai ho: %zu\n", strlen(ho));

    strcat(ho, ten);   // noi chuoi, ho phai du lon de chua ket qua
    printf("Ho ten day du: %s\n", ho);

    char pass[20];
    printf("Nhap mat khau: ");
    scanf("%19s", pass);

    if (strcmp(pass, "123456") == 0) {
        printf("Mat khau dung\n");
    } else {
        printf("Mat khau sai\n");
    }

    return 0;
}
```

> Thực hành tốt: ưu tiên `strncpy`/`snprintf` thay cho `strcpy`/`sprintf` khi có thể, để tránh tràn bộ đệm khi dữ liệu đầu vào dài hơn dự kiến.

---

## 7. Con trỏ (Pointer)

Con trỏ là chủ đề quan trọng và khó nhất với người mới học C — nắm chắc con trỏ là nền tảng để hiểu cấp phát bộ nhớ động, truyền tham số theo địa chỉ, và làm việc với driver/thanh ghi phần cứng sau này trên Linux nhúng.

### 7.1. Khái niệm cơ bản

```c
#include <stdio.h>

int main(void) {
    int a = 10;
    int *p = &a;   // p là con trỏ, luu dia chi cua bien a

    printf("Gia tri a       = %d\n", a);
    printf("Dia chi cua a   = %p\n", (void *)&a);
    printf("Gia tri con tro p (chinh la dia chi a) = %p\n", (void *)p);
    printf("Gia tri tai dia chi p tro toi (*p)     = %d\n", *p);

    *p = 20;       // thay doi gia tri thong qua con tro
    printf("Sau khi *p = 20, a = %d\n", a);

    return 0;
}
```

- `&a` : lấy địa chỉ của biến `a`.
- `*p` : lấy giá trị tại địa chỉ mà `p` đang trỏ tới (dereference).
- Con trỏ luôn có kiểu dữ liệu tương ứng với kiểu của biến nó trỏ tới (`int *`, `float *`, `char *`,...) để trình biên dịch biết cách đọc/ghi đúng số byte.

### 7.2. Con trỏ `NULL` và con trỏ hoang (dangling pointer)

```c
int *p = NULL;     // con tro chua tro toi dau ca — nen khoi tao the nay neu chua dung ngay
if (p != NULL) {
    printf("%d\n", *p);
}
```

- Truy cập `*p` khi `p` là `NULL` hoặc chưa được khởi tạo (con trỏ "hoang", trỏ tới vùng nhớ không xác định) là lỗi runtime rất phổ biến, thường làm chương trình bị `Segmentation fault`.
- Luôn kiểm tra con trỏ khác `NULL` trước khi truy xuất, đặc biệt sau khi gọi các hàm có thể trả về `NULL` (như `malloc`, `fopen`,...).

### 7.3. Con trỏ và mảng

- Tên mảng, khi dùng trong biểu thức, tự động "phân rã" (decay) thành con trỏ tới phần tử đầu tiên.

```c
#include <stdio.h>

int main(void) {
    int arr[4] = {10, 20, 30, 40};
    int *p = arr;   // tuong duong p = &arr[0];

    for (int i = 0; i < 4; i++) {
        printf("arr[%d] = %d, *(p+%d) = %d\n", i, arr[i], i, *(p + i));
    }
    return 0;
}
```

### 7.4. Con trỏ tới con trỏ

```c
int a = 5;
int *p = &a;
int **pp = &p;   // pp luu dia chi cua p

printf("%d\n", **pp);  // in ra 5
```

- Thường gặp khi một hàm cần thay đổi giá trị của chính một con trỏ (ví dụ hàm cấp phát bộ nhớ và trả kết quả qua tham số).

### 7.5. Con trỏ hàm (function pointer)

- Con trỏ hàm lưu địa chỉ của một hàm, cho phép gọi hàm gián tiếp — nền tảng để cài đặt callback, bảng hàm xử lý sự kiện (rất hay gặp khi lập trình driver hoặc xử lý ngắt trên vi điều khiển/embedded Linux).

```c
#include <stdio.h>

int cong(int a, int b) { return a + b; }
int tru(int a, int b)  { return a - b; }

int main(void) {
    int (*phepTinh)(int, int);  // khai bao con tro ham nhan 2 tham so int, tra ve int

    phepTinh = cong;
    printf("Cong: %d\n", phepTinh(5, 3));

    phepTinh = tru;
    printf("Tru: %d\n", phepTinh(5, 3));

    return 0;
}
```

#### Callback thực sự — truyền con trỏ hàm làm tham số

Ví dụ trên mới chỉ gán con trỏ hàm vào 1 biến rồi gọi trực tiếp — đó chưa phải là "callback" đúng nghĩa. **Callback** là khi một hàm **A** nhận con trỏ hàm **B** làm tham số, và **A** sẽ tự gọi lại **B** vào đúng thời điểm nó cần (A không biết trước B làm gì bên trong, chỉ biết "chữ ký" — kiểu tham số/kiểu trả về). Đây là cơ chế lõi của rất nhiều API hệ thống và driver (ví dụ hàm chuẩn `qsort()` trong `<stdlib.h>` nhận một con trỏ hàm so sánh làm callback; trong driver, hàm xử lý ngắt (interrupt handler) cũng được đăng ký với kernel theo đúng cơ chế này).

```c
#include <stdio.h>

// Hàm tổng quát: duyệt mảng và GỌI LẠI (callback) hàm xu_ly cho từng phần tử
// -> ham nay khong can biet truoc xu_ly() lam gi, chi can dung "chu ky" ham
void duyet_mang(int arr[], int n, void (*xu_ly)(int)) {
    for (int i = 0; i < n; i++) {
        xu_ly(arr[i]);   // goi lai (callback) ham duoc truyen vao
    }
}

void in_so(int x) {
    printf("Gia tri: %d\n", x);
}

void in_binh_phuong(int x) {
    printf("Binh phuong: %d\n", x * x);
}

int main(void) {
    int arr[] = {1, 2, 3, 4, 5};

    duyet_mang(arr, 5, in_so);          // truyen ham in_so lam callback
    duyet_mang(arr, 5, in_binh_phuong); // doi callback khac ma khong sua duyet_mang()

    return 0;
}
```

> Ý nghĩa thực tiễn: `duyet_mang()` là code **tổng quát, viết 1 lần**; hành vi cụ thể (in ra gì) được **tiêm vào từ bên ngoài** thông qua con trỏ hàm, mà không cần sửa lại `duyet_mang()`. Đây chính xác là mô hình mà kernel Linux dùng để gọi vào hàm xử lý do driver đăng ký (ví dụ `struct file_operations` chứa các con trỏ hàm `.open`, `.read`, `.write`... mà driver tự cài đặt, kernel chỉ việc gọi lại đúng lúc cần).

### 7.6. Con trỏ `void *`

- `void *` là con trỏ tổng quát, không gắn với kiểu dữ liệu cụ thể — dùng khi cần viết hàm/thư viện tổng quát cho nhiều kiểu dữ liệu (ví dụ `malloc` trả về `void *`, hoặc hàm `memcpy`).
- Không thể dereference trực tiếp `void *` — phải ép kiểu (cast) về kiểu con trỏ cụ thể trước.

---

## 8. Truyền tham số và truyền đối số cho hàm

Trong `C`, truyền tham số và truyền đối số là 2 cơ chế khác nhau:

- **Truyền tham số**: khai báo các biến hình thức (formal parameters) trong hàm.
- **Truyền đối số**: cung cấp giá trị thực tế (actual arguments) khi gọi hàm.

### 8.1. Truyền tham số

- Mục đích: định nghĩa các biến sẽ được sử dụng bên trong hàm.
- Cú pháp: `kiểu_dữ_liệu tên_hàm(kiểu_tham_số1 tên_tham_số1, kiểu_tham_số2 tên_tham_số2, ...)`

```c
#include <stdio.h>

// Ham co 2 tham so: a, b
int add(int a, int b) {
    return a + b;
}

int main(void) {
    int result = add(5, 3);  // truyen doi so 5 va 3
    printf("Ket qua: %d\n", result);
    return 0;
}
```

### 8.2. Truyền đối số

Có 2 cách truyền đối số trong `C`:

#### 1. Truyền theo giá trị (pass by value)

- Hàm nhận một bản sao của giá trị. Thay đổi tham số bên trong hàm không ảnh hưởng đến biến gốc.

```c
#include <stdio.h>

void modifyValue(int x) {
    x = 100;  // chi thay doi ban sao
    printf("Trong ham: x = %d\n", x);
}

int main(void) {
    int a = 10;
    modifyValue(a);
    printf("Ngoai ham: a = %d\n", a);  // a van la 10
    return 0;
}
```

Kết quả:

```bash
Trong ham: x = 100
Ngoai ham: a = 10
```

#### 2. Truyền theo địa chỉ (pass by reference)

- Hàm nhận địa chỉ của biến (dùng con trỏ `*`). Thay đổi tham số bên trong hàm ảnh hưởng đến biến gốc.

```c
#include <stdio.h>

void modifyValue(int *x) {
    *x = 100;  // thay doi gia tri tai dia chi
    printf("Trong ham: *x = %d\n", *x);
}

int main(void) {
    int a = 10;
    modifyValue(&a);  // truyen dia chi cua a
    printf("Ngoai ham: a = %d\n", a);  // a = 100
    return 0;
}
```

Kết quả:

```bash
Trong ham: *x = 100
Ngoai ham: a = 100
```

#### 3. Truyền đối số từ command line

- `argc`: số lượng đối số truyền vào từ dòng lệnh (bao gồm tên chương trình).
- `argv`: mảng con trỏ kiểu chuỗi, chứa các đối số truyền vào.
- Cú pháp khi chạy chương trình: `./tên_file_thực_thi đối_số_1 đối_số_2 ...` (`argv[1]`, `argv[2]`... chỉ là tên biến dùng bên trong code C, không gõ trực tiếp trên terminal).

```c
#include <stdio.h>

int main(int argc, char *argv[]) {
    printf("So luong doi so: %d\n", argc);

    for (int i = 0; i < argc; i++) {
        printf("argv[%d] = %s\n", i, argv[i]);
    }

    return 0;
}
```

```bash
gcc -o args args.c
./args hello world 2024
```

```bash
So luong doi so: 4
argv[0] = ./args
argv[1] = hello
argv[2] = world
argv[3] = 2024
```

Ví dụ thực tế — chương trình nhân hai số từ command line:

```c
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Cach dung: %s <so1> <so2>\n", argv[0]);
        return 1;
    }

    int num1 = atoi(argv[1]);
    int num2 = atoi(argv[2]);
    int tich = num1 * num2;

    printf("%d * %d = %d\n", num1, num2, tich);

    return 0;
}
```

```bash
gcc -o multiply multiply.c
./multiply 5 7
```

```bash
5 * 7 = 35
```

Lưu ý:

- `argv[0]` luôn là tên chương trình.
- Dùng `atoi()` để chuyển chuỗi thành số nguyên, `atof()` để chuyển chuỗi thành số thực.
- Luôn kiểm tra `argc` trước khi truy cập `argv`.

### 8.3. So sánh hai cách truyền đối số

| Đặc điểm | Truyền giá trị | Truyền địa chỉ |
| --- | --- | --- |
| Bản sao được tạo | Có | Không |
| Thay đổi ảnh hưởng biến gốc | Không | Có |
| Bộ nhớ sử dụng | Nhiều (nếu dữ liệu lớn) | Ít (chỉ lưu địa chỉ) |
| Khi dùng | Truyền giá trị đơn giản | Cần thay đổi biến gốc |

Ví dụ thực tế — hàm hoán đổi giá trị:

```c
#include <stdio.h>

// Sai: truyen gia tri - khong hoan doi duoc
void swapWrong(int a, int b) {
    int temp = a;
    a = b;
    b = temp;
}

// Dung: truyen dia chi - hoan doi thanh cong
void swapCorrect(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main(void) {
    int x = 10, y = 20;

    printf("Truoc: x=%d, y=%d\n", x, y);

    swapWrong(x, y);
    printf("Sau swapWrong: x=%d, y=%d\n", x, y);  // khong thay doi

    swapCorrect(&x, &y);
    printf("Sau swapCorrect: x=%d, y=%d\n", x, y);  // hoan doi thanh cong

    return 0;
}
```

```bash
Truoc: x=10, y=20
Sau swapWrong: x=10, y=20
Sau swapCorrect: x=20, y=10
```

Thực hành tốt:

- Dùng truyền giá trị cho dữ liệu đơn giản (`int`, `float`, `char`).
- Dùng truyền địa chỉ khi cần thay đổi giá trị biến gốc hoặc xử lý dữ liệu lớn (tránh sao chép tốn bộ nhớ).
- Khi truyền con trỏ, cần kiểm tra con trỏ không phải `NULL`.
- Rõ ràng về ý định: nếu hàm sửa đổi tham số, sử dụng con trỏ; nếu chỉ đọc, cân nhắc dùng `const` (ví dụ `const int *x`) để báo hiệu và để trình biên dịch kiểm tra hàm không vô tình sửa dữ liệu gốc.

---

## 9. Cấp phát bộ nhớ động (Dynamic Memory)

### 9.1. Vì sao cần cấp phát động

- Mảng khai báo tĩnh (`int arr[10];`) có kích thước cố định ngay lúc biên dịch — không phù hợp khi kích thước dữ liệu chỉ biết được lúc chạy chương trình (ví dụ số lượng phần tử người dùng nhập vào).
- Bộ nhớ chương trình C chia thành các vùng: **Stack** (biến cục bộ, tự động giải phóng khi hàm kết thúc, kích thước hạn chế) và **Heap** (cấp phát động bằng `malloc`/`calloc`, người lập trình phải tự `free`, tồn tại cho tới khi được giải phóng hoặc chương trình kết thúc).

### 9.2. Các hàm trong `<stdlib.h>`

| Hàm | Công dụng |
| --- | --- |
| `malloc(size)` | cấp phát `size` byte, nội dung không được khởi tạo (giá trị rác) |
| `calloc(n, size)` | cấp phát `n` phần tử, mỗi phần tử `size` byte, tự động khởi tạo về 0 |
| `realloc(ptr, newSize)` | thay đổi kích thước vùng nhớ đã cấp phát trước đó |
| `free(ptr)` | giải phóng vùng nhớ đã cấp phát, bắt buộc gọi khi không dùng nữa |

```c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int n;
    printf("Nhap so luong phan tu: ");
    scanf("%d", &n);

    int *arr = malloc(n * sizeof(int));
    if (arr == NULL) {
        printf("Cap phat bo nho that bai\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        arr[i] = i * 10;
    }

    for (int i = 0; i < n; i++) {
        printf("arr[%d] = %d\n", i, arr[i]);
    }

    free(arr);   // giai phong bo nho khi khong con dung
    arr = NULL;  // tranh dangling pointer sau khi free

    return 0;
}
```

### 9.3. Các lỗi thường gặp với bộ nhớ động

| Lỗi | Nguyên nhân | Hậu quả |
| --- | --- | --- |
| Memory leak | `malloc`/`calloc` nhưng quên `free` | chương trình chạy lâu sẽ ngốn dần bộ nhớ, đặc biệt nghiêm trọng trên thiết bị nhúng RAM hạn chế |
| Dangling pointer | dùng con trỏ sau khi đã `free`, hoặc con trỏ trỏ tới biến cục bộ đã hết phạm vi | truy cập vùng nhớ không còn hợp lệ, hành vi khó lường |
| Double free | gọi `free` hai lần trên cùng một con trỏ | undefined behavior, có thể crash chương trình |
| Buffer overflow | ghi dữ liệu vượt quá kích thước đã cấp phát | ghi đè lên vùng nhớ khác, lỗi rất khó debug |

> Với các lỗi bộ nhớ dạng này, công cụ `valgrind` (xem mục 14) là trợ thủ gần như bắt buộc phải dùng khi học và làm việc với con trỏ/cấp phát động trong C.

---

## 10. Struct, Union, Enum, Typedef

### 10.1. Struct (cấu trúc)

- `struct` cho phép gom nhiều biến có kiểu dữ liệu khác nhau thành 1 kiểu dữ liệu mới — nền tảng để mô hình hóa dữ liệu thực tế (ví dụ 1 struct đại diện cho 1 cảm biến, 1 gói tin, 1 thanh ghi ngoại vi...).

```c
#include <stdio.h>
#include <string.h>

struct SinhVien {
    char ten[32];
    int tuoi;
    float diemTB;
};

int main(void) {
    struct SinhVien sv1;
    strcpy(sv1.ten, "Nguyen Van A");
    sv1.tuoi = 20;
    sv1.diemTB = 8.5;

    printf("Ten: %s, Tuoi: %d, Diem TB: %.2f\n", sv1.ten, sv1.tuoi, sv1.diemTB);

    // Khoi tao truc tiep luc khai bao
    struct SinhVien sv2 = {"Tran Thi B", 21, 9.0};
    printf("Ten: %s, Tuoi: %d, Diem TB: %.2f\n", sv2.ten, sv2.tuoi, sv2.diemTB);

    return 0;
}
```

### 10.2. Con trỏ tới struct

```c
struct SinhVien sv = {"Nguyen Van A", 20, 8.5};
struct SinhVien *p = &sv;

printf("%s\n", p->ten);   // toan tu -> dung khi truy cap thanh vien qua con tro
printf("%s\n", (*p).ten); // tuong duong, nhung it dung hon
```

- Toán tử `->` (dấu mũi tên) là cách viết gọn của `(*p).thanh_vien`, dùng khi truy cập thành viên struct thông qua con trỏ — rất phổ biến khi truyền struct cho hàm theo kiểu con trỏ để tránh sao chép dữ liệu lớn.

```c
void inSinhVien(const struct SinhVien *sv) {
    printf("Ten: %s, Tuoi: %d\n", sv->ten, sv->tuoi);
}
```

### 10.3. Typedef

- `typedef` giúp đặt tên ngắn gọn hơn cho một kiểu dữ liệu, thường dùng chung với `struct` để không phải gõ lại từ khóa `struct` mỗi lần khai báo biến.

```c
typedef struct {
    char ten[32];
    int tuoi;
} SinhVien;

int main(void) {
    SinhVien sv = {"Nguyen Van A", 20};   // khong can viet "struct SinhVien"
    printf("%s - %d\n", sv.ten, sv.tuoi);
    return 0;
}
```

### 10.4. Enum

- `enum` dùng để đặt tên cho một tập hợp các giá trị hằng số nguyên, giúp code dễ đọc hơn so với dùng số nguyên "ma thuật" (magic number).

```c
#include <stdio.h>

enum TrangThai { CHO_XU_LY, DANG_XU_LY, HOAN_THANH, LOI };

int main(void) {
    enum TrangThai tt = DANG_XU_LY;

    if (tt == DANG_XU_LY) {
        printf("Dang xu ly...\n");
    }
    printf("Gia tri so cua DANG_XU_LY = %d\n", tt);  // mac dinh: 0,1,2,3...
    return 0;
}
```

### 10.5. Union

- `union` cho phép nhiều thành viên **dùng chung 1 vùng nhớ** (kích thước của union = kích thước thành viên lớn nhất), khác với `struct` là mỗi thành viên có vùng nhớ riêng. Chỉ 1 thành viên có giá trị hợp lệ tại một thời điểm.
- Thường gặp khi lập trình nhúng để "nhìn" cùng 1 vùng nhớ dưới nhiều kiểu dữ liệu khác nhau (ví dụ tách 1 giá trị 32-bit thành 4 byte riêng lẻ).

```c
#include <stdio.h>

union Du_Lieu {
    int soNguyen;
    float soThuc;
    char kyTu;
};

int main(void) {
    union Du_Lieu d;
    d.soNguyen = 65;
    printf("soNguyen = %d\n", d.soNguyen);

    d.kyTu = 'A';   // ghi de len cung vung nho, soNguyen khong con dung nua
    printf("kyTu = %c\n", d.kyTu);

    printf("sizeof(union Du_Lieu) = %zu byte\n", sizeof(union Du_Lieu));
    return 0;
}
```

---

## 11. Làm việc với File trong C

Trên Linux, rất nhiều tác vụ hệ thống (đọc file cấu hình, đọc dữ liệu từ `/sys`, `/proc`, hoặc file trong `/dev` khi làm việc với driver) đều thông qua các thao tác file cơ bản của C.

### 11.1. Mở và đóng file

- `FILE *fopen(const char *đường_dẫn, const char *chế_độ);`
- `int fclose(FILE *fp);`

| Chế độ | Ý nghĩa |
| --- | --- |
| `"r"` | đọc (file phải tồn tại) |
| `"w"` | ghi, tạo mới hoặc xóa nội dung cũ nếu file đã tồn tại |
| `"a"` | ghi nối tiếp vào cuối file, tạo mới nếu chưa có |
| `"r+"` | đọc và ghi (file phải tồn tại) |
| `"rb"`, `"wb"`,... | tương tự nhưng ở chế độ nhị phân (binary) |

### 11.2. Ghi và đọc file văn bản

```c
#include <stdio.h>

int main(void) {
    // Ghi file
    FILE *fp = fopen("data.txt", "w");
    if (fp == NULL) {
        printf("Khong the mo file de ghi\n");
        return 1;
    }
    fprintf(fp, "Nhiet do: %d\n", 27);
    fprintf(fp, "Do am: %d\n", 65);
    fclose(fp);

    // Doc file
    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("Khong the mo file de doc\n");
        return 1;
    }

    char line[128];
    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("Doc duoc: %s", line);
    }
    fclose(fp);

    return 0;
}
```

### 11.3. Đọc/ghi file nhị phân — `fread` / `fwrite`

- Dùng khi lưu trực tiếp dữ liệu dạng nhị phân (ví dụ mảng struct), nhanh hơn ghi văn bản vì không cần chuyển đổi định dạng.

```c
#include <stdio.h>

struct DiemDo {
    int id;
    float giaTri;
};

int main(void) {
    struct DiemDo d1 = {1, 25.5};

    FILE *fp = fopen("diemdo.bin", "wb");
    fwrite(&d1, sizeof(struct DiemDo), 1, fp);
    fclose(fp);

    struct DiemDo d2;
    fp = fopen("diemdo.bin", "rb");
    fread(&d2, sizeof(struct DiemDo), 1, fp);
    fclose(fp);

    printf("id = %d, giaTri = %.2f\n", d2.id, d2.giaTri);
    return 0;
}
```

Thực hành tốt:

- Luôn kiểm tra `fopen` trả về khác `NULL` trước khi thao tác tiếp.
- Luôn `fclose` file sau khi dùng xong (tương tự nguyên tắc `malloc` đi kèm `free`).
- Với file cấu hình dạng text đơn giản, có thể đọc từng dòng bằng `fgets` rồi tách dữ liệu bằng `sscanf` (xem lại mục 3.2).

> **Lưu ý quan trọng:** `fopen/fread/fwrite/fclose` ở trên thuộc **thư viện chuẩn C** (`<stdio.h>`), có buffer riêng ở tầng thư viện và chạy được trên mọi hệ điều hành (Windows, Linux,...). Khi lập trình hệ thống trên Linux, còn có một tầng **thấp hơn** — các **system call** của chính Linux (`open/read/write/close`, `lseek`, `fcntl`, đặc biệt là `ioctl` để giao tiếp với driver) — chỉ chạy trên Unix/Linux nhưng là nền tảng bắt buộc phải nắm khi làm việc với device file (`/dev/...`). Xem chi tiết ở [Mục 20 — I/O mức thấp](#20-io-mức-thấp-file-descriptor-và-system-call-nền-tảng-giao-tiếp-với-driver). Việc duyệt thư mục và lấy thông tin file (khác với chỉ đọc nội dung file) dùng `stat`, `opendir`/`readdir` — xem [Mục 17](#17-duyệt-thư-mục-và-lấy-thông-tin-file-stat-opendirreaddir).

---

## 12. Liên kết tĩnh và liên kết động

### Các tập tin thư viện

- Các tập tin tiêu đề của `C` chỉ cần thiết để trình biên dịch bắt lỗi cú pháp, kiểm tra kiểu dữ liệu của chương trình và tạo ra các tập tin đối tượng.
- Trong Linux, các tập tin thư viện của `C` bắt đầu bằng tiếp đầu ngữ `lib` và có 2 dạng phần mở rộng chính:
  - **`.a`** (archive): thư viện **liên kết tĩnh** (static). Ví dụ `libc.a`.
  - **`.so`** (shared object): thư viện **liên kết động** (dynamic/shared). Ví dụ `libc.so`.
- Linux có 2 loại liên kết là liên kết tĩnh (static) và liên kết động (dynamic):
  - Có thể dùng lệnh `ls /usr/lib` hoặc `ls /lib` để xem các thư viện hệ thống đang có.
  - Khi biên dịch, trình liên kết (`ld`) thường tìm thư viện trong 2 thư mục chuẩn `/usr/lib` và `/lib`.

### Thư viện liên kết tĩnh (static library — `.a`)

Thư viện liên kết tĩnh là thư viện mà khi liên kết, trình biên dịch sẽ lấy toàn bộ mã thực thi của hàm trong thư viện, đưa vào chương trình chính. Khi nâng cấp, sửa đổi thư viện thì phải biên dịch lại chương trình dùng nó.

Đặc điểm:

- Là tập hợp của nhiều file object (`.o`) gộp thành 1 file lưu trữ (archive) duy nhất, đuôi `.a`.
- Khi chỉ định liên kết ứng dụng với 1 static library, `linker` sẽ tìm trong thư viện đó để trích những object cần thiết, sau đó liên kết trực tiếp các file object đó vào file thực thi.
- Ưu điểm: chương trình sau khi build chạy độc lập, không phụ thuộc thư viện ngoài lúc chạy (không sợ thiếu file `.so` trên máy đích).
- Nhược điểm: file thực thi nặng hơn (vì chứa cả code thư viện); nếu nhiều chương trình cùng dùng 1 thư viện tĩnh thì mỗi chương trình đều có 1 bản sao riêng (tốn ổ đĩa/RAM hơn); muốn cập nhật thư viện phải build lại từng chương trình.

#### Ví dụ đầy đủ: xây dựng và sử dụng thư viện tĩnh

Giả sử có 2 file `hello1.c` và `hello2.c`:

```c
// hello1.c
#include <stdio.h>

void hello1(int i) {
    printf("Hello parameter 1 = %d\n", i);
}
```

```c
// hello2.c
#include <stdio.h>

void hello2(int i) {
    printf("Hello parameter 2 = %d\n", i);
}
```

> Lưu ý: hai hàm phải có **tên khác nhau** (`hello1`, `hello2`). Nếu cả hai file cùng định nghĩa 1 hàm trùng tên rồi gộp vào chung 1 thư viện, `linker` sẽ báo lỗi "multiple definition".

Tạo file tiêu đề `hello.h` khai báo (prototype) các hàm để chương trình chính `#include` vào và gọi được:

```c
// hello.h
#ifndef HELLO_H
#define HELLO_H

void hello1(int i);
void hello2(int i);

#endif
```

> `#ifndef HELLO_H` / `#define HELLO_H` / `#endif` gọi là **include guard**: đảm bảo nội dung file `.h` chỉ được trình biên dịch đọc 1 lần duy nhất dù có bị `#include` nhiều lần gián tiếp (qua nhiều file `.c` khác nhau), tránh lỗi "redefinition".

Các bước tạo thư viện tĩnh `libhello.a`:

```bash
# B1: bien dich tung file .c thanh file object .o (chi bien dich, chua lien ket)
gcc -c hello1.c -o hello1.o
gcc -c hello2.c -o hello2.o

# B2: dung lenh `ar` (archiver) dong goi cac .o thanh 1 thu vien tinh .a
ar rcs libhello.a hello1.o hello2.o
```

- `ar`: công cụ tạo/quản lý file archive.
- `r`: thêm file vào archive (replace nếu đã tồn tại).
- `c`: tạo archive mới (create) nếu chưa có.
- `s`: tạo index cho archive để linker tìm symbol nhanh hơn.

Chương trình chính `main.c` sử dụng thư viện:

```c
// main.c
#include "hello.h"

int main(void) {
    hello1(1);
    hello2(2);
    return 0;
}
```

Biên dịch chương trình chính, liên kết tới thư viện tĩnh vừa tạo:

```bash
gcc main.c -L. -lhello -o main
./main
```

- `-L.`: chỉ định thư mục chứa thư viện cần tìm (`.` nghĩa là thư mục hiện tại; có thể thay bằng đường dẫn khác).
- `-lhello`: yêu cầu linker liên kết tới thư viện tên `hello` — theo quy ước, linker sẽ tự tìm file `libhello.a` (bỏ tiếp đầu ngữ `lib` và đuôi `.a` khi viết sau `-l`).

Kết quả chạy `./main`:

```bash
Hello parameter 1 = 1
Hello parameter 2 = 2
```

### Thư viện liên kết động (shared library — `.so`)

Khác với thư viện tĩnh, thư viện động **không** được nhúng vào file thực thi khi biên dịch. File thực thi chỉ lưu lại thông tin "cần thư viện nào", và thư viện `.so` chỉ được nạp vào bộ nhớ **khi chương trình thực sự chạy** (runtime).

Ưu điểm:

- File thực thi nhẹ hơn nhiều (không chứa code thư viện).
- Nhiều chương trình có thể **dùng chung 1 bản** thư viện `.so` đang nạp trong RAM, tiết kiệm bộ nhớ.
- Cập nhật thư viện (vá lỗi, tối ưu) chỉ cần thay file `.so`, không phải build lại từng chương trình dùng nó.

Nhược điểm:

- Máy chạy chương trình bắt buộc phải có sẵn đúng thư viện `.so` (đúng phiên bản), nếu thiếu chương trình sẽ báo lỗi không chạy được — đây là vấn đề hay gặp khi deploy sang máy/board khác.
- Có thêm một bước tra cứu thư viện lúc khởi động chương trình (thường không đáng kể).

#### Ví dụ: xây dựng và sử dụng thư viện động

Biên dịch các file `.c` thành object dạng **PIC** (Position Independent Code — bắt buộc cho thư viện chia sẻ):

```bash
gcc -c -fPIC hello1.c -o hello1.o
gcc -c -fPIC hello2.c -o hello2.o
```

Đóng gói thành thư viện chia sẻ `libhello.so`:

```bash
gcc -shared -o libhello.so hello1.o hello2.o
```

- `-fPIC`: sinh mã máy độc lập vị trí nạp trong bộ nhớ (cần thiết vì `.so` có thể được nạp ở địa chỉ khác nhau tùy tiến trình).
- `-shared`: yêu cầu `gcc` tạo ra thư viện chia sẻ thay vì file thực thi thông thường.

Biên dịch chương trình chính, liên kết tới thư viện động:

```bash
gcc main.c -L. -lhello -o main_dynamic
```

> Lệnh biên dịch trông giống hệt lúc liên kết tĩnh — `gcc`/`ld` sẽ ưu tiên chọn `.so` nếu cả `libhello.a` và `libhello.so` cùng tồn tại trong đường dẫn tìm kiếm.

Chạy thử ngay có thể báo lỗi:

```bash
./main_dynamic
# error while loading shared libraries: libhello.so: cannot open shared object file
```

Vì `libhello.so` đang nằm ở thư mục hiện tại (`.`), không nằm trong các thư mục thư viện chuẩn (`/usr/lib`, `/lib`) mà hệ thống tự động tìm khi chạy chương trình. Có 2 cách khắc phục:

```bash
# Cach 1: khai bao tam bien moi truong LD_LIBRARY_PATH tro toi thu muc chua .so
export LD_LIBRARY_PATH=.:$LD_LIBRARY_PATH
./main_dynamic

# Cach 2: copy .so vao thu muc thu vien chuan cua he thong roi cap nhat cache
sudo cp libhello.so /usr/lib/
sudo ldconfig
./main_dynamic
```

- `LD_LIBRARY_PATH`: biến môi trường bổ sung thêm thư mục để hệ thống tìm thư viện `.so` lúc chạy chương trình — chỉ nên dùng tạm thời khi phát triển/thử nghiệm.
- `ldconfig`: cập nhật lại cache thư viện hệ thống (`/etc/ld.so.cache`) sau khi thêm/xóa thư viện trong các thư mục chuẩn — cách phù hợp khi thực sự cài đặt thư viện dùng lâu dài.

### Các công cụ hữu ích để kiểm tra thư viện

| Lệnh | Công dụng |
| --- | --- |
| `ldd ./main_dynamic` | liệt kê các thư viện `.so` mà chương trình phụ thuộc lúc chạy, và đường dẫn tìm thấy (hoặc "not found" nếu thiếu) |
| `nm libhello.a` hoặc `nm libhello.so` | liệt kê các symbol (tên hàm/biến) có trong thư viện — hữu ích để kiểm tra hàm mong muốn có thực sự nằm trong thư viện hay không |
| `file libhello.so` | xem thông tin loại file, kiến trúc CPU mà thư viện được biên dịch cho |
| `objdump -d main` | xem mã assembly đã được biên dịch ra (nâng cao, ít dùng ở mức fresher) |

### So sánh liên kết tĩnh và liên kết động

| Tiêu chí | Liên kết tĩnh (`.a`) | Liên kết động (`.so`) |
| --- | --- | --- |
| Thời điểm liên kết | Lúc biên dịch (compile time) | Lúc chạy chương trình (runtime) |
| Kích thước file thực thi | Lớn hơn (chứa cả code thư viện) | Nhỏ hơn |
| Phụ thuộc khi deploy | Không cần thư viện ngoài | Cần có sẵn đúng file `.so` trên máy chạy |
| Dùng chung RAM giữa nhiều tiến trình | Không | Có |
| Cập nhật thư viện | Phải build lại chương trình | Chỉ cần thay file `.so` |
| Tốc độ khởi động chương trình | Nhanh hơn một chút | Có thêm bước nạp thư viện |
| Khi nào dùng | Chương trình cần chạy độc lập, không muốn lo thiếu thư viện trên máy đích (hay gặp khi deploy lên thiết bị nhúng tối giản) | Thư viện dùng chung bởi nhiều chương trình, cần tiết kiệm dung lượng/RAM, hay cần cập nhật thường xuyên |

### `soname` và `rpath` — cơ chế định danh, tìm kiếm thư viện động nâng cao

Phần trên mới dùng `LD_LIBRARY_PATH` hoặc copy `.so` vào thư mục hệ thống rồi `ldconfig`. Trong thực tế (đặc biệt khi đóng gói thư viện để phân phối), có 2 khái niệm quan trọng hơn cần nắm: `soname` và `rpath`.

#### `soname` — tên định danh phiên bản của thư viện động

Mỗi thư viện `.so` có thể mang một tên nội bộ gọi là **soname**, độc lập với tên file thật trên đĩa. Quy ước đặt tên thường gặp:

```text
libhello.so           -> tên dùng khi biên dịch (-lhello), thường là symlink
libhello.so.1         -> soname, chứa số MAJOR version
libhello.so.1.2.0     -> tên file thật, đầy đủ MAJOR.MINOR.PATCH
```

Tạo thư viện có soname khi build:

```bash
gcc -shared -Wl,-soname,libhello.so.1 -o libhello.so.1.2.0 hello.o
```

- `-Wl,tùy_chọn`: truyền tùy chọn thẳng cho **linker** (`ld`) thay vì cho `gcc`. Ở đây truyền `-soname,libhello.so.1` cho linker để nó ghi soname này vào bên trong file `.so`.
- Khi chương trình khác được link với `-lhello`, linker sẽ ghi lại **soname** (`libhello.so.1`) vào file thực thi — không phải tên file `.so` cụ thể. Nhờ vậy, khi thư viện được cập nhật lên bản vá lỗi `libhello.so.1.2.1` (cùng MAJOR version = 1, chỉ khác PATCH), chương trình cũ **không cần build lại** vẫn chạy được, miễn là symlink `libhello.so.1` được cập nhật trỏ tới bản mới.
- Chỉ khi thay đổi MAJOR version (ví dụ lên `libhello.so.2` do phá vỡ tương thích ABI) thì chương trình cũ mới cần build lại.

Thiết lập đầy đủ 3 lớp symlink (cách làm chuẩn khi đóng gói thư viện):

```bash
libhello.so.1.2.0                  # (1) file thật, chứa code
libhello.so.1 -> libhello.so.1.2.0 # (2) soname - ldconfig tự tạo/cập nhật symlink này
libhello.so   -> libhello.so.1     # (3) dùng khi biên dịch (-lhello), do dev tự tạo bằng ln -s
```

`ldconfig` (đã nhắc ở trên) chính là công cụ quét các thư mục thư viện chuẩn, đọc soname bên trong từng `.so`, rồi tự động tạo/cập nhật symlink lớp (2) — đây là lý do vì sao sau khi copy `.so` mới vào `/usr/lib` cần chạy lại `sudo ldconfig`.

#### `rpath` — nhúng sẵn đường dẫn tìm thư viện vào trong file thực thi

Thay vì bắt người dùng phải tự khai báo `LD_LIBRARY_PATH` mỗi lần chạy chương trình, có thể nhúng thẳng đường dẫn tìm `.so` vào bên trong file thực thi bằng `rpath` (run-time search path):

```bash
gcc main.c -L. -lhello -Wl,-rpath,'$ORIGIN' -o main
```

- `-Wl,-rpath,'$ORIGIN'`: `$ORIGIN` là biến đặc biệt được linker hiểu là "thư mục chứa chính file thực thi này". Nhờ vậy, chương trình sẽ tự tìm `.so` nằm cùng thư mục với nó, dù được chạy từ bất kỳ đâu, mà không cần set biến môi trường thủ công.
- Có thể chỉ định đường dẫn cố định thay vì `$ORIGIN`, ví dụ `-Wl,-rpath,/opt/myapp/lib`.
- Kiểm tra `rpath`/`runpath` đã nhúng vào file thực thi bằng: `readelf -d ./main | grep -i 'rpath\|runpath'`.

> Trong dự án embedded thực tế (đóng gói ứng dụng lên Yocto image), `rpath` giúp ứng dụng tự tìm đúng thư viện đi kèm trong cùng thư mục cài đặt trên rootfs, thay vì phụ thuộc vào cấu hình `LD_LIBRARY_PATH` toàn cục dễ gây xung đột giữa nhiều ứng dụng.

### Bài thực hành đề xuất

Viết 1 thư viện tính toán ma trận (cộng, nhân 2 ma trận vuông, dùng con trỏ tới con trỏ hoặc mảng 2 chiều — xem lại mục 5.2 và 7.3) gồm `matrix.h`/`matrix.c`, sau đó build và xuất bản dưới **cả 2 dạng**:

1. Thư viện tĩnh `libmatrix.a` (dùng `ar`, xem 12.1) — viết 1 chương trình test link với `-lmatrix` (liên kết tĩnh) và kiểm tra chạy độc lập được, không cần file `.so` nào đi kèm.
2. Thư viện động `libmatrix.so` (dùng `-fPIC -shared`, xem phần thư viện động ở trên) — viết cùng chương trình test đó nhưng link động, dùng `ldd` để xác nhận chương trình phụ thuộc vào `libmatrix.so`, rồi thử xóa/di chuyển file `.so` để tự quan sát lỗi `error while loading shared libraries`.

So sánh kích thước 2 file thực thi test (dùng `ls -lh` hoặc `size`) để tự kiểm chứng lại bảng so sánh tĩnh/động ở trên bằng số liệu thật.

---

## 13. Makefile cơ bản

Khi project có nhiều file `.c`, gõ tay từng lệnh `gcc` mỗi lần build sẽ rất bất tiện và dễ quên bước. `make` (đọc file cấu hình tên `Makefile`) giúp tự động hoá việc này — chỉ build lại phần đã thay đổi.

Cú pháp Makefile cơ bản:

```makefile
target: dependencies
	command
```

> Lưu ý quan trọng: dòng `command` **bắt buộc phải thụt đầu dòng bằng ký tự Tab**, không phải bằng dấu cách — đây là lỗi cú pháp Makefile hay gặp nhất khi mới học (`Makefile:2: *** missing separator. Stop.`).

Ví dụ Makefile cho project gồm `main.c`, `hello1.c`, `hello2.c`:

```makefile
CC = gcc
CFLAGS = -Wall -Wextra
TARGET = main
OBJS = main.o hello1.o hello2.o

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c hello.h
	$(CC) $(CFLAGS) -c main.c

hello1.o: hello1.c
	$(CC) $(CFLAGS) -c hello1.c

hello2.o: hello2.c
	$(CC) $(CFLAGS) -c hello2.c

clean:
	rm -f $(TARGET) $(OBJS)
```

Sử dụng:

```bash
make          # build (chi bien dich lai file .c nao moi thay doi ke tu lan build truoc)
make clean    # xoa file thuc thi va cac file .o da build
```

---

## 14. Debug với `gdb` và kiểm tra lỗi bộ nhớ với `valgrind`

Lỗi liên quan tới con trỏ và bộ nhớ (truy cập ngoài mảng, dùng biến chưa khởi tạo, quên `free`...) là nhóm lỗi phổ biến và khó tìm nhất khi học C. Hai công cụ dưới đây giúp việc debug dễ dàng hơn nhiều so với chỉ dùng `printf` để dò lỗi.

### `gdb` — GNU Debugger

Biên dịch kèm cờ `-g` để giữ lại thông tin debug (tên biến, số dòng...):

```bash
gcc -g -o main main.c hello1.c hello2.c
gdb ./main
```

Một số lệnh cơ bản trong `gdb`:

```text
run              # chay chuong trinh trong gdb
break main       # dat breakpoint tai ham main (co the dung "break ten_file.c:so_dong")
next             # chay qua dong tiep theo (khong di vao ben trong ham duoc goi)
step             # chay qua dong tiep theo (di vao ben trong ham duoc goi neu co)
print bien       # in gia tri hien tai cua mot bien
watch bien       # dat "watchpoint" - tu dong dung chuong trinh moi khi gia tri cua bien nay THAY DOI
                 # rat huu ich khi khong biet dong nao lam sai gia tri 1 bien, thay vi phai doan breakpoint o dau
backtrace        # xem call stack khi chuong trinh bi crash (rat huu ich de tim dong gay loi)
continue         # chay tiep toi breakpoint ke tiep hoac ket thuc chuong trinh
quit             # thoat gdb
```

> `gdb` giúp xem **trạng thái nội bộ** của chương trình (biến, stack). Khi cần xem chương trình đang gọi những **system call** hay **hàm thư viện** nào ra bên ngoài (ví dụ `open`, `read`, `malloc`...), đó là việc của `strace`/`ltrace` — xem tài liệu `CAC_LENH_TERMINAL_CO_BAN_TREN_LINUX.md`, mục 34.

### `valgrind` — kiểm tra lỗi bộ nhớ

Cài đặt:

```bash
sudo apt install valgrind
```

Sử dụng: chạy chương trình thông qua `valgrind` thay vì chạy trực tiếp, nó sẽ theo dõi mọi thao tác cấp phát/giải phóng bộ nhớ (`malloc`/`free`):

```bash
valgrind --leak-check=full ./main
```

`valgrind` sẽ báo chi tiết nếu chương trình có:

- Memory leak (cấp phát bằng `malloc` nhưng quên `free`).
- Truy cập vùng nhớ đã được `free` (use-after-free).
- Đọc/ghi ngoài vùng nhớ đã cấp phát (buffer overflow).
- Sử dụng biến chưa được khởi tạo giá trị.

> Với người mới học con trỏ và cấp phát động (`malloc`/`free`), nên tập thói quen chạy `valgrind` sau mỗi lần chương trình có dùng `malloc` — phát hiện memory leak sớm sẽ dễ sửa hơn rất nhiều so với để lỗi tích lũy trong project lớn.

### Bài thực hành đề xuất

Cố tình viết 2 chương trình lỗi rồi tự debug bằng đúng 2 công cụ trên, để quen phản xạ thay vì chỉ đọc lý thuyết:

1. **Debug segmentation fault bằng `gdb`:** viết 1 chương trình có lỗi truy cập con trỏ `NULL` hoặc truy cập chỉ số mảng ngoài phạm vi (out-of-bounds). Biên dịch với `-g`, chạy trong `gdb` (`run`), khi chương trình crash gõ `backtrace` để xem chính xác dòng nào gây lỗi và chuỗi hàm gọi tới đó.
2. **Tìm memory leak bằng `valgrind`:** viết 1 chương trình `malloc` một vùng nhớ trong 1 hàm nhưng cố tình quên `free`, gọi hàm đó lặp lại nhiều lần trong vòng lặp. Chạy `valgrind --leak-check=full ./chuong_trinh`, đọc phần báo cáo "definitely lost" để xác định đúng dòng code đã cấp phát nhưng không được giải phóng.

---

## 15. Cross-compile — biên dịch cho kiến trúc khác (định hướng embedded)

Khi phát triển cho thiết bị nhúng như Raspberry Pi, đôi khi cần biên dịch chương trình **trên máy Ubuntu (x86_64)** nhưng để **chạy trên board có kiến trúc CPU khác** (ví dụ ARM của Raspberry Pi) — gọi là biên dịch chéo (cross-compile), thay vì biên dịch trực tiếp trên board (thường chậm hơn nhiều vì board yếu hơn PC).

### 15.1. Cài toolchain cross-compile cho ARM32 và ARM64

Raspberry Pi có thể chạy hệ điều hành 32-bit (armhf) hoặc 64-bit (aarch64) tùy bản cài, nên cần chọn đúng toolchain tương ứng:

```bash
sudo apt update
sudo apt install gcc-arm-linux-gnueabihf gcc-aarch64-linux-gnu -y
```

- `gcc-arm-linux-gnueabihf`: toolchain biên dịch chéo cho **ARM32** (armhf).
- `gcc-aarch64-linux-gnu`: toolchain biên dịch chéo cho **ARM64** (aarch64).

Kiểm tra đã cài thành công:

```bash
arm-linux-gnueabihf-gcc -v
aarch64-linux-gnu-gcc -v
```

Biên dịch bằng trình biên dịch chéo thay vì `gcc` thông thường:

```bash
arm-linux-gnueabihf-gcc -o hello_arm32 hello.c    # cho ARM32
aarch64-linux-gnu-gcc -o hello_arm64 hello.c      # cho ARM64
```

File thực thi sinh ra sẽ **không chạy được trực tiếp trên máy Ubuntu x86_64** (khác kiến trúc CPU). Có 2 cách để thử chương trình: (1) copy sang board thật rồi chạy (mục 15.3), hoặc (2) dùng QEMU để giả lập ngay trên máy Ubuntu mà chưa cần có board thật (mục 15.2) — cách này tiện hơn nhiều khi đang trong giai đoạn phát triển/thử nghiệm.

> Khi làm việc thực tế với Yocto, toolchain cross-compile thường được Yocto tự sinh ra và quản lý riêng (không cần cài `gcc-arm-linux-gnueabihf`/`gcc-aarch64-linux-gnu` thủ công), nhưng hiểu nguyên lý cross-compile ở mức đơn giản này sẽ giúp dễ hình dung hơn khi bắt đầu học Yocto.

### 15.2. Chạy thử binary ARM ngay trên Ubuntu bằng QEMU (user-mode emulation)

**QEMU** là công cụ giả lập (emulator) nhiều kiến trúc CPU khác nhau. Ở chế độ **user-mode**, QEMU cho phép chạy trực tiếp 1 file thực thi biên dịch cho kiến trúc khác (ví dụ ARM) ngay trên máy Ubuntu x86_64, mà không cần giả lập nguyên cả hệ điều hành — rất tiện để kiểm tra nhanh chương trình vừa cross-compile trước khi đưa lên board thật.

Cài đặt:

```bash
sudo apt install qemu-user qemu-user-static -y
```

Biên dịch kèm cờ `-static` (khuyến nghị khi dùng với QEMU user-mode):

```bash
arm-linux-gnueabihf-gcc -static hello.c -o hello_arm32
aarch64-linux-gnu-gcc -static hello.c -o hello_arm64
```

- `-static`: liên kết tĩnh toàn bộ thư viện vào file thực thi (xem lại khái niệm liên kết tĩnh ở mục 12), giúp file chạy được ngay trên QEMU user-mode mà không cần QEMU phải tìm thêm thư viện `.so` của kiến trúc đích — nếu build dạng liên kết động (mặc định), cần trỏ thêm đường dẫn tới bộ thư viện ARM tương ứng thì QEMU mới chạy được.

Kiểm tra file vừa build đúng kiến trúc bằng lệnh `file` (xem lại mục 1.4):

```bash
file hello_arm32   # ELF 32-bit LSB executable, ARM
file hello_arm64   # ELF 64-bit LSB executable, ARM aarch64
```

Chạy thử bằng QEMU:

```bash
qemu-arm ./hello_arm32       # gia lap ARM32, in ra "Hello, Linux!"
qemu-aarch64 ./hello_arm64   # gia lap ARM64, in ra "Hello, Linux!"
```

> Ngoài `qemu-user`/`qemu-user-static` (giả lập 1 chương trình đơn lẻ), còn có `qemu-system-arm`/`qemu-system-aarch64` để giả lập **nguyên cả một hệ thống** (boot cả kernel, có thể mô phỏng gần giống 1 board Raspberry Pi thật) — dùng khi cần thử nghiệm sâu hơn mức 1 chương trình đơn lẻ, nằm ngoài phạm vi tài liệu này.

### 15.3. Đưa chương trình đã cross-compile lên Raspberry Pi thật

Sau khi cross-compile và thử bằng QEMU thành công, bước cuối là copy file thực thi sang board Pi thật để chạy trên phần cứng thật.

**Bước 1 — Kiểm tra kiến trúc OS trên Pi trước khi copy:**

```bash
uname -m        # armv7l = Pi đang chạy OS 32-bit, aarch64 = Pi đang chạy OS 64-bit
uname -a        # xem thêm thông tin kernel/version
```

Bắt buộc phải khớp kiến trúc: nếu build cho ARM64 (`aarch64`) mà Pi đang chạy OS 32-bit, file sẽ không chạy được, báo lỗi `Exec format error`.

**Bước 2 — Kiểm tra lại file trên máy host trước khi copy** (dùng `file` như mục 15.2, hoặc chi tiết hơn với `readelf`):

```bash
readelf -h hello_arm64 | head
```

`readelf -h` in ra phần header của file ELF, cho biết chính xác kiến trúc CPU (`Machine:`), kiểu file (`Type:`),... — chi tiết hơn lệnh `file`, hữu ích khi cần chắc chắn tuyệt đối trước khi deploy lên phần cứng thật.

**Bước 3 — Copy file sang Pi** (xem lại cú pháp `scp`/`rsync` ở mục 24, tài liệu lệnh terminal):

```bash
scp hello_arm64 pi@192.168.1.50:/home/pi/
# hoặc dùng rsync nếu cần đồng bộ lại nhiều lần trong lúc phát triển
rsync -avP hello_arm64 pi@192.168.1.50:/home/pi/
```

**Bước 4 — SSH vào Pi, cấp quyền thực thi rồi chạy:**

```bash
ssh pi@192.168.1.50
chmod +x hello_arm64
./hello_arm64
```

> Vì đây chỉ là 1 chương trình chạy ở user-space (không đụng tới kernel hay driver), nên **không cần flash lại thẻ SD** — chỉ cần flash lại khi thay đổi kernel hoặc hệ thống file boot của Pi.

---
## 16. Thao tác bit (Bitwise Operations) — nền tảng bắt buộc cho lập trình driver

Toán tử bit đã được liệt kê sơ lược ở mục 2.4. Phần này đi sâu vào cách dùng thực tế — đây là kỹ năng **bắt buộc** trước khi đọc hoặc viết bất kỳ driver nào, vì driver giao tiếp với phần cứng gần như hoàn toàn thông qua việc đọc/ghi từng bit trong các thanh ghi (register).

### 16.1. Nhắc lại các toán tử bit

| Toán tử | Tên | Ý nghĩa |
| --- | --- | --- |
| `&` | AND | bit kết quả = 1 chỉ khi cả 2 bit đều là 1 |
| `\|` | OR | bit kết quả = 1 khi ít nhất 1 trong 2 bit là 1 |
| `^` | XOR | bit kết quả = 1 khi 2 bit khác nhau |
| `~` | NOT | đảo ngược tất cả các bit (1 thành 0, 0 thành 1) |
| `<<` | Dịch trái (left shift) | dịch toàn bộ bit sang trái n vị trí, thêm 0 vào bên phải |
| `>>` | Dịch phải (right shift) | dịch toàn bộ bit sang phải n vị trí |

> Điểm khác biệt quan trọng cần nhớ: `&&`/`\|\|` (2 ký tự) là toán tử **logic**, làm việc trên toàn bộ giá trị (đúng/sai), trong khi `&`/`\|` (1 ký tự) là toán tử **bit**, làm việc trên từng bit riêng lẻ. Gõ nhầm `&` thành `&&` (hoặc ngược lại) là lỗi rất phổ biến và khó phát hiện vì chương trình vẫn biên dịch được.

### 16.2. Bốn thao tác cơ bản trên 1 bit cụ thể

Trong lập trình vi điều khiển/driver, gần như mọi thao tác với thanh ghi đều quy về 4 việc sau. Quy ước: `(1 << n)` tạo ra một giá trị chỉ có duy nhất bit thứ `n` (đếm từ 0) được bật, gọi là **bitmask**.

```c
#include <stdio.h>

int main(void) {
    unsigned char reg = 0b00000000; // gia lap 1 thanh ghi 8-bit, ban dau = 0

    // 1) SET bit: bat 1 bit len 1, khong dong den cac bit khac
    reg |= (1 << 3);           // bat bit thu 3 -> reg = 0b00001000
    printf("Sau SET bit 3:    0x%02X\n", reg);

    // 2) CLEAR bit: tat 1 bit ve 0, khong dong den cac bit khac
    reg &= ~(1 << 3);          // tat bit thu 3 -> reg = 0b00000000
    printf("Sau CLEAR bit 3:  0x%02X\n", reg);

    // 3) TOGGLE bit: dao nguoc trang thai 1 bit (0->1 hoac 1->0)
    reg ^= (1 << 5);           // dao bit thu 5
    printf("Sau TOGGLE bit 5: 0x%02X\n", reg);

    // 4) CHECK bit: kiem tra 1 bit dang la 0 hay 1, khong lam thay doi reg
    if (reg & (1 << 5)) {
        printf("Bit 5 dang = 1\n");
    } else {
        printf("Bit 5 dang = 0\n");
    }

    return 0;
}
```

Giải thích từng dòng:

- **SET**: `reg |= (1 << n)` — OR với bitmask chỉ bật đúng 1 bit, các bit còn lại OR với 0 nên giữ nguyên.
- **CLEAR**: `reg &= ~(1 << n)` — `~(1 << n)` tạo ra một giá trị toàn bit 1, riêng bit `n` là 0; AND với giá trị này sẽ ép bit `n` về 0, các bit khác AND với 1 nên giữ nguyên.
- **TOGGLE**: `reg ^= (1 << n)` — XOR với 1 sẽ đảo bit, XOR với 0 giữ nguyên; vì bitmask chỉ có bit `n` là 1 nên chỉ bit đó bị đảo.
- **CHECK**: `reg & (1 << n)` — AND với bitmask rồi kiểm tra kết quả khác 0 hay không, để biết bit `n` đang bật hay tắt, mà không sửa `reg`.

> **Lưu ý nhỏ:** cú pháp số nhị phân `0b00000000` là một **phần mở rộng của GCC** (GNU extension), chưa phải chuẩn C chính thức cho tới tận C23 — biên dịch bình thường với `gcc` (không cần cờ gì thêm) nhưng nếu dùng compiler khác hoặc bật `-std=c11 -pedantic`, có thể bị cảnh báo/lỗi. Nếu cần viết code chuẩn C di động tuyệt đối, có thể thay bằng số hex (`0x00`) hoặc dùng các macro `#define` bitmask như mục 16.3 bên dưới.

### 16.3. Ứng dụng: cờ trạng thái (flags) gộp trong 1 biến

Kỹ thuật trên còn được dùng để gói nhiều cờ boolean độc lập vào chung 1 biến số nguyên, tiết kiệm bộ nhớ và thao tác nhanh (rất hay gặp trong thanh ghi điều khiển ngoại vi ESP32/STM32, hoặc trong các flag nội bộ của driver Linux):

```c
#define FLAG_READY   (1 << 0)   // 0b0001
#define FLAG_ERROR   (1 << 1)   // 0b0010
#define FLAG_BUSY    (1 << 2)   // 0b0100

unsigned char status = 0;

status |= FLAG_READY | FLAG_BUSY;  // bat cung luc 2 co

if (status & FLAG_ERROR) {
    // xu ly khi co loi
}
```

### 16.4. Bit-field trong `struct` — cách khác để làm việc với bit

C cho phép khai báo một `struct` mà các thành viên chỉ chiếm đúng số bit cần thiết (thay vì cả 1 byte/int), gọi là **bit-field**. Thường dùng để mô tả trực quan layout của 1 thanh ghi phần cứng theo đúng tài liệu datasheet:

```c
struct ThanhGhiDieuKhien {
    unsigned int enable   : 1;  // chiem 1 bit
    unsigned int mode     : 2;  // chiem 2 bit (gia tri 0-3)
    unsigned int reserved : 5;  // 5 bit du phong, khong dung toi
};                               // tong cong dung dung 1 byte

struct ThanhGhiDieuKhien reg;
reg.enable = 1;
reg.mode = 2;
```

> **Lưu ý:** cách sắp xếp bit-field trong bộ nhớ (thứ tự từ bit thấp hay bit cao) phụ thuộc vào compiler và kiến trúc CPU (endianness), **không được chuẩn hóa** bởi ngôn ngữ C. Vì vậy trong code driver thực tế cho một phần cứng cụ thể, kỹ thuật `#define` bitmask + `|=`/`&=`/`^=` ở mục 16.2 vẫn được dùng phổ biến hơn vì tường minh và di động (portable) hơn bit-field.

---

## 17. Duyệt thư mục và lấy thông tin file (`stat`, `opendir`/`readdir`)

Các hàm `fopen`/`fread` (mục 11) chỉ thao tác trên **nội dung** của 1 file đã biết tên. Khi cần lấy **metadata** (kích thước, quyền, thời gian sửa đổi, loại file...) hoặc **liệt kê toàn bộ file trong 1 thư mục** mà không biết trước tên, cần dùng các system call/hàm thư viện dưới đây (khai báo trong `<sys/stat.h>` và `<dirent.h>`).

### 17.1. `stat` — lấy thông tin (metadata) của 1 file

```c
#include <stdio.h>
#include <sys/stat.h>

int main(void) {
    struct stat info;

    if (stat("main.c", &info) == -1) {
        perror("stat");   // in thong bao loi he thong tuong ung errno, vd "No such file or directory"
        return 1;
    }

    printf("Kich thuoc: %ld byte\n", (long)info.st_size);
    printf("Quyen truy cap (octal): %o\n", info.st_mode & 0777);
    printf("La thu muc? %s\n", S_ISDIR(info.st_mode) ? "Co" : "Khong");
    printf("La file thuong? %s\n", S_ISREG(info.st_mode) ? "Co" : "Khong");

    return 0;
}
```

Một số trường quan trọng trong `struct stat`:

| Trường | Ý nghĩa |
| --- | --- |
| `st_size` | kích thước file (byte) |
| `st_mode` | loại file + quyền truy cập (dùng chung với các macro `S_ISDIR`, `S_ISREG`, `S_ISLNK`,...) |
| `st_mtime` | thời điểm sửa đổi nội dung lần cuối |
| `st_uid` / `st_gid` | UID/GID của chủ sở hữu file |

> `lstat()` giống hệt `stat()` nhưng nếu đường dẫn là 1 symbolic link, `lstat()` trả về thông tin của **chính link đó**, còn `stat()` sẽ tự động "đi theo" link để trả về thông tin của file đích.

### 17.2. `opendir`/`readdir`/`closedir` — duyệt danh sách file trong thư mục

```c
#include <stdio.h>
#include <dirent.h>

int main(void) {
    DIR *dir = opendir(".");   // mo thu muc hien tai
    if (dir == NULL) {
        perror("opendir");
        return 1;
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        printf("%s\n", entry->d_name);   // ten file/thu muc con
    }

    closedir(dir);   // luon dong lai sau khi dung xong, tuong tu fclose
    return 0;
}
```

- `opendir()` trả về con trỏ `DIR *`, tương tự `FILE *` của `fopen` nhưng dành riêng cho thư mục.
- `readdir()` trả về từng entry một (cả file lẫn thư mục con), trả về `NULL` khi đã duyệt hết — kể cả 2 entry đặc biệt `.` (thư mục hiện tại) và `..` (thư mục cha) cũng sẽ xuất hiện, cần tự lọc nếu không muốn xử lý chúng.
- Kết hợp `readdir()` với `stat()` ở trên (dùng `entry->d_name` để build đường dẫn đầy đủ) là cách phổ biến để viết chương trình kiểu "liệt kê file và phân loại file/thư mục" — ví dụ tự viết lại 1 phần chức năng của lệnh `ls -l`.

### Bài thực hành đề xuất

Viết chương trình C đọc file `/proc/cpuinfo` (dùng `fopen`/`fgets` đã học ở mục 11, không cần `stat`/`opendir` vì đây là file ảo, không phải thư mục), tách từng dòng dạng `key : value` bằng `strstr`/`sscanf` (mục 3.2, 6.1), rồi in ra riêng số nhân CPU (đếm số dòng `processor`) và tên model CPU (dòng `model name`). Đây là bài tập kinh điển giúp luyện đồng thời: đọc file, xử lý chuỗi, và làm quen với file ảo trong `/proc` (xem lại khái niệm `/proc` ở tài liệu `FILE_SYSTEM_LINUX.md`, mục 9).

---

## 18. Cấp phát bộ nhớ nâng cao: `mmap`

`malloc`/`calloc` (mục 9) xin bộ nhớ từ **heap** của tiến trình, quản lý bởi thư viện C. `mmap` (memory map) là một system call mạnh hơn, ánh xạ trực tiếp một vùng bộ nhớ vào không gian địa chỉ của tiến trình — vùng này có thể là bộ nhớ thuần (giống `malloc` nhưng lấy thẳng từ kernel), hoặc **ánh xạ nội dung 1 file**, hoặc (quan trọng với embedded Linux) **ánh xạ trực tiếp vùng thanh ghi phần cứng** thông qua `/dev/mem`.

### 18.1. Cú pháp

```c
#include <sys/mman.h>

void *mmap(void *addr, size_t length, int prot, int flags, int fd, off_t offset);
int munmap(void *addr, size_t length);
```

| Tham số | Ý nghĩa |
| --- | --- |
| `addr` | địa chỉ mong muốn ánh xạ tới — thường truyền `NULL` để kernel tự chọn địa chỉ phù hợp |
| `length` | kích thước vùng nhớ cần ánh xạ (byte) |
| `prot` | quyền truy cập: `PROT_READ`, `PROT_WRITE`, `PROT_EXEC`, hoặc kết hợp bằng `\|` |
| `flags` | `MAP_SHARED` (thay đổi được ghi ngược lại file/dùng chung với tiến trình khác) hoặc `MAP_PRIVATE` (thay đổi chỉ riêng tiến trình này, không ảnh hưởng file gốc — copy-on-write) |
| `fd` | file descriptor của file cần ánh xạ (xem mục 20); truyền `-1` kèm `MAP_ANONYMOUS` nếu chỉ cần vùng nhớ thuần, không gắn với file nào |
| `offset` | vị trí bắt đầu ánh xạ trong file (thường là `0`) |

### 18.2. Ví dụ — ánh xạ 1 file vào bộ nhớ để đọc nhanh

```c
#include <stdio.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

int main(void) {
    int fd = open("data.txt", O_RDONLY);   // xem chi tiet open() o muc 20
    struct stat st;
    fstat(fd, &st);                        // lay kich thuoc file, tuong tu stat() o muc 17

    char *data = mmap(NULL, st.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (data == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    write(1, data, st.st_size);   // in noi dung file thang ra stdout (fd=1), khong can vong lap read()

    munmap(data, st.st_size);     // huy anh xa khi dung xong
    close(fd);
    return 0;
}
```

So với đọc file bằng vòng lặp `read()`/`fread()`, `mmap` cho phép truy cập nội dung file **như một mảng byte trong bộ nhớ** (`data[i]`), không cần tự quản lý buffer đọc từng phần — hữu ích khi xử lý file lớn hoặc truy cập ngẫu nhiên (random access) nhiều lần.

### 18.3. Ứng dụng đặc biệt trong embedded Linux: truy cập thanh ghi phần cứng qua `/dev/mem`

Đây là kỹ thuật kinh điển khi lập trình user-space cần đọc/ghi trực tiếp thanh ghi ngoại vi (GPIO, timer,...) mà **không viết kernel driver**, thường gặp khi mới học Raspberry Pi bare-metal register access:

```c
int mem_fd = open("/dev/mem", O_RDWR | O_SYNC);
void *gpio_map = mmap(NULL, BLOCK_SIZE, PROT_READ | PROT_WRITE,
                      MAP_SHARED, mem_fd, GPIO_BASE_ADDRESS);
// tu day, gpio_map co the duoc ep kieu thanh con tro volatile uint32_t*
// de doc/ghi truc tiep cac thanh ghi GPIO cua BCM2837 (Raspberry Pi 3B+)
```

> Cách này **chỉ nên dùng để học/thử nghiệm** vì truy cập `/dev/mem` cần quyền `root` và không có sự bảo vệ/đồng bộ hóa nào của kernel — trong dự án thực tế trên embedded Linux, nên dùng **kernel driver** hoặc giao diện chuẩn (`/sys/class/gpio`, `libgpiod`) để an toàn và đúng chuẩn hơn. Kỹ thuật `mmap /dev/mem` phù hợp cho mục đích học tập, hiểu rõ bản chất trước khi chuyển sang viết driver thật.

---

## 19. Tiến trình (Process): `fork`, `exec`, `wait`, zombie process

Đây là nền tảng của lập trình hệ thống Linux — hiểu cách 1 tiến trình sinh ra tiến trình khác là bước bắt buộc trước khi học đa luồng (mục 22) hay IPC (mục 23).

### 19.1. `fork()` — tạo tiến trình con

```c
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid = fork();   // "nhan ban" tien trinh hien tai thanh 2 tien trinh gan nhu giong het nhau

    if (pid < 0) {
        perror("fork");
        return 1;
    } else if (pid == 0) {
        // Nhanh nay CHI chay o TIEN TRINH CON
        printf("Con: PID = %d, PPID (cha) = %d\n", getpid(), getppid());
    } else {
        // Nhanh nay CHI chay o TIEN TRINH CHA
        printf("Cha: PID = %d, da tao con PID = %d\n", getpid(), pid);
        wait(NULL);   // cha cho con ket thuc (xem 19.3)
    }

    return 0;
}
```

Điểm cốt lõi: `fork()` chỉ gọi **1 lần** nhưng trả về **2 lần** (ở 2 tiến trình khác nhau):

| Giá trị `pid` trả về | Đang chạy ở đâu | Ý nghĩa |
| --- | --- | --- |
| `> 0` | Tiến trình cha | Giá trị chính là PID của tiến trình con vừa tạo |
| `== 0` | Tiến trình con | Con luôn nhận về đúng `0` |
| `< 0` | Tiến trình cha | `fork` thất bại (thường do hết tài nguyên), không có con nào được tạo |

Tiến trình con là bản sao gần như đầy đủ của tiến trình cha tại thời điểm gọi `fork()` (cùng biến, cùng vị trí đang chạy trong code), nhưng có PID riêng và không gian bộ nhớ **độc lập** (sửa biến ở con không ảnh hưởng cha, và ngược lại).

### 19.2. Họ hàm `exec` — nạp chương trình khác đè lên tiến trình hiện tại

`fork()` chỉ nhân bản chính chương trình đang chạy. Muốn tiến trình con chạy hẳn một **chương trình khác**, dùng tiếp một hàm trong họ `exec`:

```c
#include <unistd.h>

execl("/bin/ls", "ls", "-l", NULL);        // truyen tung tham so rieng le, ket thuc bang NULL
execvp("ls", (char *[]){"ls", "-l", NULL}); // "vp": tim theo bien PATH, tham so dang mang
```

- Nếu `exec...` thành công, nó **không bao giờ return** — toàn bộ code, dữ liệu của chương trình cũ bị thay thế hoàn toàn bởi chương trình mới, nhưng vẫn giữ nguyên PID.
- Nếu `exec...` thất bại (ví dụ không tìm thấy file), nó return `-1` và code phía sau vẫn tiếp tục chạy như bình thường.
- Mô hình `fork()` + `exec()` chính là cách shell (Bash) thực thi mọi lệnh bạn gõ: shell `fork()` ra 1 tiến trình con, tiến trình con đó gọi `exec()` để trở thành chương trình bạn muốn chạy (ví dụ `ls`), còn shell cha vẫn giữ nguyên để chờ con kết thúc.

### 19.3. `wait`/`waitpid` — tiến trình cha chờ và "dọn dẹp" tiến trình con

```c
#include <sys/wait.h>

pid_t wait(int *status);                        // cho BAT KY con nao ket thuc
pid_t waitpid(pid_t pid, int *status, int options); // cho 1 con CU THE (theo pid), co them tuy chon
```

- `status` (nếu không truyền `NULL`) chứa thông tin con đã kết thúc như thế nào — dùng các macro `WIFEXITED(status)` (con thoát bình thường) và `WEXITSTATUS(status)` (lấy mã thoát) để đọc.

### 19.4. Zombie process và Orphan process — 2 khái niệm hay gặp

- **Zombie process (tiến trình thây ma):** khi tiến trình con kết thúc nhưng tiến trình cha **chưa gọi `wait()`** để nhận kết quả, con sẽ chuyển sang trạng thái zombie — đã chấm dứt thực thi nhưng vẫn còn một entry trong bảng tiến trình của kernel (giữ lại mã thoát để cha lấy sau). Nếu cha không bao giờ gọi `wait()`, zombie tồn tại mãi cho tới khi cha kết thúc, chiếm 1 slot PID (dù không tốn CPU/RAM đáng kể). Kiểm tra bằng `ps aux` — cột `STAT` hiển thị `Z` là zombie.
- **Orphan process (tiến trình mồ côi):** khi tiến trình cha kết thúc **trước** con (dù chưa gọi `wait()`), con còn sống sẽ tự động được "nhận nuôi" bởi tiến trình `init`/`systemd` (PID 1) — tiến trình này sẽ tự động `wait()` các con mồ côi khi chúng kết thúc, tránh biến chúng thành zombie vĩnh viễn.

> Quy tắc thực hành: mọi tiến trình cha có gọi `fork()` đều nên gọi `wait()`/`waitpid()` (hoặc xử lý signal `SIGCHLD`, xem mục 24) để tránh tích tụ zombie — đây là lỗi rất phổ biến trong các chương trình server tự `fork()` xử lý nhiều kết nối.

### Bài thực hành đề xuất

Viết chương trình cha `fork()` ra nhiều tiến trình con, mỗi con `sleep()` một khoảng thời gian ngẫu nhiên rồi thoát với một mã lỗi khác nhau; cha dùng `waitpid()` lần lượt để in ra "con PID X đã thoát với mã Y", quan sát bằng `ps aux \| grep defunct` (tên gọi khác của zombie trong `ps`) nếu tạm thời bỏ qua `wait()`.

---

## 20. I/O mức thấp: file descriptor và system call (nền tảng giao tiếp với driver)

Mục 11 dùng `fopen`/`fread`/`fwrite` — các hàm thuộc **thư viện chuẩn C**, có buffer riêng ở tầng thư viện. Ở tầng thấp hơn, Linux cung cấp trực tiếp các **system call** thao tác trên **file descriptor** (số nguyên đại diện cho 1 file/socket/device đang mở) — đây là API mà driver Linux expose ra cho user-space, nên **bắt buộc phải nắm vững** trước khi học viết driver.

### 20.1. File descriptor là gì?

Mỗi tiến trình khi mới khởi động luôn có sẵn 3 file descriptor mặc định:

| FD | Tên | Ý nghĩa |
| --- | --- | --- |
| `0` | `stdin` | luồng nhập chuẩn (thường là bàn phím) |
| `1` | `stdout` | luồng xuất chuẩn (thường là màn hình) |
| `2` | `stderr` | luồng lỗi chuẩn (cũng thường là màn hình, nhưng tách riêng khỏi `stdout`) |

Khi `open()` thêm 1 file, kernel cấp phát fd tiếp theo còn trống (thường là `3`, `4`,...).

### 20.2. `open`/`read`/`write`/`close` — 4 system call cốt lõi

```c
#include <fcntl.h>    // open, cac co O_...
#include <unistd.h>   // read, write, close

int fd = open("data.txt", O_RDWR | O_CREAT, 0644);
// O_RDWR: mo doc va ghi
// O_CREAT: tao file moi neu chua ton tai
// 0644: quyen file neu duoc tao moi (giong chmod, xem CROSS_COMPILER_AND_MAKEFILE_AND_RUN_ON_PI.md muc D)

char buf[128];
ssize_t n = read(fd, buf, sizeof(buf));    // doc toi da sizeof(buf) byte, tra ve so byte THUC SU doc duoc
write(fd, "Hello\n", 6);                    // ghi dung 6 byte

close(fd);
```

Các cờ `open()` thường dùng:

| Cờ | Ý nghĩa |
| --- | --- |
| `O_RDONLY` / `O_WRONLY` / `O_RDWR` | chỉ đọc / chỉ ghi / đọc và ghi |
| `O_CREAT` | tạo file nếu chưa tồn tại (cần thêm tham số `mode` như ví dụ trên) |
| `O_APPEND` | mỗi lần ghi sẽ tự động nhảy tới cuối file |
| `O_TRUNC` | xóa sạch nội dung cũ nếu file đã tồn tại |
| `O_NONBLOCK` | mở ở chế độ non-blocking — `read`/`write` trả về ngay thay vì chờ, thường dùng khi mở device file (rất quan trọng khi làm việc với driver) |

> So với `fopen`/`fread`: `open`/`read`/`write` **không có buffer riêng ở tầng thư viện** — mỗi lời gọi `read`/`write` là 1 system call thực sự đi vào kernel, nên gọi nhiều lần với kích thước nhỏ sẽ chậm hơn `fread`/`fwrite` (vốn tự gom buffer trước). Ngược lại, `open`/`read`/`write` là lựa chọn **bắt buộc** khi làm việc với device file trong `/dev` (driver), vì `fopen` không hỗ trợ đầy đủ các cờ đặc thù thiết bị.

### 20.3. `lseek` — di chuyển vị trí đọc/ghi trong file

```c
#include <unistd.h>

off_t lseek(int fd, off_t offset, int whence);
```

| `whence` | Ý nghĩa |
| --- | --- |
| `SEEK_SET` | tính `offset` từ đầu file |
| `SEEK_CUR` | tính `offset` từ vị trí hiện tại |
| `SEEK_END` | tính `offset` từ cuối file |

```c
lseek(fd, 0, SEEK_SET);   // quay ve dau file
lseek(fd, 0, SEEK_END);   // nhay toi cuoi file (cach lay kich thuoc file nhanh, tra ve chinh la kich thuoc)
```

### 20.4. `fcntl` — thao tác thêm trên file descriptor đã mở

```c
#include <fcntl.h>

int flags = fcntl(fd, F_GETFL);              // lay cac co hien tai cua fd
fcntl(fd, F_SETFL, flags | O_NONBLOCK);       // bat them che do non-blocking cho 1 fd DA MO san
                                               // (khac voi truyen O_NONBLOCK ngay tu luc open())
```

`fcntl` còn dùng để khóa file (file locking, `F_SETLK`) khi nhiều tiến trình cùng truy cập 1 file — nằm ngoài phạm vi cơ bản của tài liệu này.

### 20.5. `ioctl` — kênh giao tiếp đặc thù thiết bị, nền tảng của driver

`ioctl` (I/O control) là system call **đặc biệt quan trọng với embedded Linux**: nó cho phép user-space gửi các lệnh **không chuẩn hóa**, đặc thù riêng cho từng loại thiết bị, mà `read`/`write` thông thường không diễn đạt được (ví dụ: đặt tốc độ baud cho UART, lấy kích thước 1 block device, cấu hình chế độ hoạt động riêng của 1 driver tự viết).

```c
#include <sys/ioctl.h>

int ioctl(int fd, unsigned long request, ...);
```

- `fd`: file descriptor của device đã `open()` (ví dụ `/dev/ttyUSB0`).
- `request`: một mã lệnh do driver định nghĩa (thường là hằng số được `#define` sẵn trong header do driver cung cấp).
- Tham số thứ 3 (biến đổi tùy lệnh): thường là con trỏ tới 1 struct chứa dữ liệu trao đổi giữa user-space và driver (driver đọc từ struct này, hoặc ghi kết quả ngược lại vào đó).

Ví dụ minh họa (dùng 1 ioctl có sẵn của kernel để lấy kích thước cửa sổ terminal — không cần driver tự viết, để thấy cú pháp gọi thực tế):

```c
#include <stdio.h>
#include <sys/ioctl.h>
#include <unistd.h>

int main(void) {
    struct winsize ws;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws);   // TIOCGWINSZ: lenh "lay kich thuoc terminal"
    printf("Terminal: %d hang x %d cot\n", ws.ws_row, ws.ws_col);
    return 0;
}
```

> Khi tự viết character device driver (giai đoạn sau của lộ trình embedded Linux), việc định nghĩa các mã lệnh `ioctl` riêng (dùng macro `_IOR`, `_IOW`, `_IOWR` trong `<linux/ioctl.h>`) và cài đặt hàm `.unlocked_ioctl` trong `struct file_operations` phía kernel chính là cách chuẩn để user-space "ra lệnh" cho driver làm việc gì đó ngoài đọc/ghi dữ liệu thông thường.

---

## 21. I/O multiplexing: `poll`, `select`, `epoll`

Khi một chương trình cần theo dõi **nhiều file descriptor cùng lúc** (ví dụ nhiều kết nối mạng, hoặc nhiều device file) và chỉ xử lý fd nào **đã sẵn sàng** (có dữ liệu để đọc, hoặc sẵn sàng để ghi) mà không phải tạo hẳn 1 luồng/tiến trình riêng cho từng fd, cần dùng cơ chế **I/O multiplexing**.

### 21.1. `select` — cách cũ nhất, có giới hạn

```c
#include <sys/select.h>

int select(int nfds, fd_set *readfds, fd_set *writefds, fd_set *exceptfds, struct timeval *timeout);
```

- Phải build 1 tập hợp `fd_set` (dùng `FD_ZERO`, `FD_SET`) trước mỗi lần gọi, và **build lại từ đầu** mỗi lần vì `select` sẽ sửa đổi trực tiếp tập này để đánh dấu fd nào sẵn sàng.
- **Giới hạn lớn nhất:** chỉ theo dõi được tối đa `FD_SETSIZE` fd (thường là 1024) và độ phức tạp là O(n) với n là số fd theo dõi — không phù hợp khi cần theo dõi hàng nghìn kết nối.

### 21.2. `poll` — khắc phục giới hạn số lượng fd của `select`

```c
#include <poll.h>

struct pollfd fds[2];
fds[0].fd = fd1; fds[0].events = POLLIN;   // POLLIN: quan tam su kien "co du lieu de doc"
fds[1].fd = fd2; fds[1].events = POLLIN;

int ret = poll(fds, 2, 5000);   // cho toi da 5000ms; tra ve so fd da san sang

if (fds[0].revents & POLLIN) {
    // fd1 co du lieu, doc duoc ngay ma khong bi block
}
```

- Không giới hạn số fd bởi `FD_SETSIZE`, nhưng vẫn có độ phức tạp O(n) mỗi lần gọi vì kernel phải duyệt qua toàn bộ danh sách `fds` được truyền vào.

### 21.3. `epoll` — hiệu quả nhất trên Linux, dùng cho số lượng fd lớn

`epoll` (chỉ có trên Linux, không phải chuẩn POSIX) khắc phục điểm yếu O(n) của `poll`/`select` bằng cách giữ danh sách fd cần theo dõi **bên trong kernel**, chỉ trả về đúng những fd đã sẵn sàng — độ phức tạp gần như O(1) bất kể theo dõi bao nhiêu fd.

```c
#include <sys/epoll.h>

int epfd = epoll_create1(0);              // tao 1 "instance" epoll, tra ve fd dai dien cho no

struct epoll_event ev, events[10];
ev.events = EPOLLIN;                      // quan tam su kien "co du lieu de doc"
ev.data.fd = listen_fd;
epoll_ctl(epfd, EPOLL_CTL_ADD, listen_fd, &ev);   // dang ky them 1 fd can theo doi

int n = epoll_wait(epfd, events, 10, -1);  // cho vo han (-1) toi khi co it nhat 1 fd san sang
for (int i = 0; i < n; i++) {
    if (events[i].data.fd == listen_fd) {
        // xu ly ket noi/du lieu moi tren listen_fd
    }
}
```

Ba bước cốt lõi của `epoll`: `epoll_create1()` (tạo instance) → `epoll_ctl()` (thêm/sửa/xóa fd cần theo dõi bằng `EPOLL_CTL_ADD`/`MOD`/`DEL`) → `epoll_wait()` (chờ và nhận danh sách fd đã sẵn sàng, gọi lặp lại trong vòng lặp chính của chương trình).

### 21.4. So sánh nhanh

| Tiêu chí | `select` | `poll` | `epoll` |
| --- | --- | --- | --- |
| Giới hạn số fd | Có (`FD_SETSIZE`, ~1024) | Không giới hạn cứng | Không giới hạn cứng |
| Độ phức tạp mỗi lần gọi | O(n) | O(n) | ~O(1) |
| Chuẩn POSIX (đa nền tảng) | Có | Có | Không (chỉ Linux) |
| Phù hợp | Số fd ít, code cần chạy đa nền tảng | Số fd vừa phải | Server cần theo dõi rất nhiều kết nối/fd cùng lúc |

### Bài thực hành đề xuất

Viết 1 "echo server" TCP đơn giản dùng `epoll`: `socket()`+`bind()`+`listen()` để tạo fd lắng nghe, đăng ký fd đó vào `epoll`, mỗi khi có kết nối mới (`accept()`) thì đăng ký thêm fd của client đó vào cùng epoll instance; khi 1 client fd có dữ liệu, đọc (`read`) rồi ghi ngược lại y hệt (`write`) cho chính client đó.

---

## 22. Lập trình đa luồng (`pthread`): tạo, join, mutex, condition variable, race condition, deadlock

Nếu `fork()` (mục 19) tạo ra 1 **tiến trình** hoàn toàn độc lập (không gian bộ nhớ riêng), thì **thread (luồng)** là đơn vị thực thi nhẹ hơn, nằm **bên trong cùng 1 tiến trình** và **dùng chung không gian bộ nhớ** (biến toàn cục, heap) với nhau — đây vừa là ưu điểm (chia sẻ dữ liệu dễ dàng, chi phí tạo/chuyển đổi thấp hơn `fork()`) vừa là nguồn gốc của các lỗi khó chịu nhất trong lập trình hệ thống (race condition, deadlock).

Biên dịch chương trình dùng pthread cần thêm cờ liên kết:

```bash
gcc -o main main.c -pthread
```

### 22.1. Tạo và chờ thread — `pthread_create`/`pthread_join`

```c
#include <stdio.h>
#include <pthread.h>

void *ham_chay_tren_thread(void *arg) {
    int id = *(int *)arg;
    printf("Thread %d dang chay\n", id);
    return NULL;
}

int main(void) {
    pthread_t th1, th2;
    int id1 = 1, id2 = 2;

    pthread_create(&th1, NULL, ham_chay_tren_thread, &id1);
    pthread_create(&th2, NULL, ham_chay_tren_thread, &id2);

    pthread_join(th1, NULL);   // cho thread th1 chay xong roi moi tiep tuc
    pthread_join(th2, NULL);   // cho thread th2 chay xong

    printf("Ca 2 thread da xong\n");
    return 0;
}
```

- `pthread_create(&th, attr, ham, arg)`: tạo 1 thread mới, chạy hàm `ham` với tham số `arg` — hàm này chạy **song song** với luồng `main` ngay khi tạo xong, không chờ.
- `pthread_join(th, NULL)`: chặn (block) luồng gọi cho tới khi thread `th` kết thúc — tương tự vai trò của `wait()` với tiến trình con ở mục 19, nhưng dành cho thread.

### 22.2. Race condition — lỗi kinh điển khi nhiều thread dùng chung dữ liệu

```c
#include <stdio.h>
#include <pthread.h>

int counter = 0;   // bien toan cuc, CA 2 THREAD DUNG CHUNG

void *tang_counter(void *arg) {
    for (int i = 0; i < 100000; i++) {
        counter++;   // KHONG AN TOAN: doc-tang-ghi khong phai 1 buoc "nguyen tu" (atomic)
    }
    return NULL;
}

int main(void) {
    pthread_t t1, t2;
    pthread_create(&t1, NULL, tang_counter, NULL);
    pthread_create(&t2, NULL, tang_counter, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Ket qua: %d (ky vong 200000)\n", counter);  // THUONG XUYEN ra ket qua < 200000
    return 0;
}
```

**Nguyên nhân:** `counter++` thực chất là 3 bước máy (đọc giá trị → cộng 1 → ghi lại). Nếu 2 thread cùng đọc được giá trị cũ trước khi thread kia kịp ghi giá trị mới, 1 lần tăng sẽ bị "mất" — đây gọi là **race condition** (điều kiện tranh chấp): kết quả cuối cùng phụ thuộc vào **thứ tự** ngẫu nhiên hệ điều hành chuyển đổi giữa các thread, chứ không phải logic chương trình.

### 22.3. `mutex` — khóa để đảm bảo chỉ 1 thread truy cập vùng nguy hiểm tại 1 thời điểm

```c
#include <stdio.h>
#include <pthread.h>

int counter = 0;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;   // khoi tao mutex

void *tang_counter(void *arg) {
    for (int i = 0; i < 100000; i++) {
        pthread_mutex_lock(&lock);     // xin khoa - neu thread khac dang giu, se bi block cho o day
        counter++;                     // "vung nguy hiem" (critical section) - chi 1 thread vao duoc
        pthread_mutex_unlock(&lock);   // tra khoa lai cho thread khac
    }
    return NULL;
}

int main(void) {
    pthread_t t1, t2;
    pthread_create(&t1, NULL, tang_counter, NULL);
    pthread_create(&t2, NULL, tang_counter, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Ket qua: %d (dung 200000)\n", counter);   // luon dung 200000
    pthread_mutex_destroy(&lock);
    return 0;
}
```

`mutex` (mutual exclusion) đảm bảo vùng code nằm giữa `lock()` và `unlock()` (gọi là **critical section** — vùng tới hạn) chỉ có **đúng 1 thread** được thực thi tại 1 thời điểm; thread khác muốn vào sẽ tự động bị block cho tới khi thread đang giữ khóa gọi `unlock()`.

### 22.4. Condition variable — đánh thức thread khi có 1 điều kiện xảy ra

Mutex chỉ giải quyết việc "chỉ 1 thread vào 1 lúc". Khi cần 1 thread **chờ cho tới khi 1 điều kiện cụ thể xảy ra** (ví dụ chờ có dữ liệu mới trong hàng đợi) thay vì chờ bận (busy-waiting, tốn CPU liên tục kiểm tra), dùng **condition variable** kết hợp với mutex:

```c
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;
int du_lieu_san_sang = 0;

// Thread tieu thu (consumer) - cho tin hieu
pthread_mutex_lock(&lock);
while (!du_lieu_san_sang) {
    pthread_cond_wait(&cond, &lock);   // tu dong nha khoa lock va NGU cho toi khi duoc "danh thuc"
}
// ... xu ly du lieu ...
pthread_mutex_unlock(&lock);

// Thread san xuat (producer) - bao tin hieu
pthread_mutex_lock(&lock);
du_lieu_san_sang = 1;
pthread_cond_signal(&cond);   // danh thuc 1 thread dang cho o pthread_cond_wait
pthread_mutex_unlock(&lock);
```

- `pthread_cond_wait()` là hàm đặc biệt: nó tự động **nhả mutex** trong lúc ngủ chờ (để thread khác còn lấy được khóa mà cập nhật điều kiện), và tự động **lấy lại mutex** ngay trước khi return.
- Luôn kiểm tra điều kiện trong vòng lặp `while` (không phải `if`) vì có thể có nhiều thread cùng được đánh thức nhưng chỉ 1 thread thực sự cần xử lý — đây là khuyến nghị chuẩn của POSIX threads để tránh "spurious wakeup" (bị đánh thức giả).

### 22.5. Deadlock — 2 thread khóa chéo nhau, treo vĩnh viễn

```c
// Thread A                          // Thread B
pthread_mutex_lock(&lockX);          pthread_mutex_lock(&lockY);
pthread_mutex_lock(&lockY);          pthread_mutex_lock(&lockX);
// ... A dang cho lockY (bi B giu)   // ... B dang cho lockX (bi A giu)
// => CA HAI THREAD CHO NHAU MAI MAI
```

**Deadlock (khóa chết)** xảy ra khi 2 (hoặc nhiều) thread giữ khóa của nhau và cùng chờ khóa còn lại — không thread nào có thể tiến tiếp, chương trình treo vĩnh viễn mà không có thông báo lỗi nào.

**Cách phòng tránh phổ biến nhất:** quy ước **thứ tự khóa cố định** trên toàn bộ chương trình — mọi thread khi cần cả `lockX` và `lockY` đều phải luôn khóa `lockX` trước rồi mới tới `lockY`, không bao giờ được đảo ngược thứ tự này ở bất kỳ đâu trong code.

### Bài thực hành đề xuất

Viết chương trình đa luồng tính tổng tất cả phần tử của 1 ma trận lớn (ví dụ 1000x1000, khởi tạo giá trị ngẫu nhiên): chia ma trận thành N phần theo hàng (N = số thread muốn dùng), mỗi thread nhận 1 phần và tự tính tổng con của mình, ghi kết quả riêng vào 1 phần tử mảng `tong_con[N]` (mỗi thread ghi vào ô riêng — không cần mutex vì không có tranh chấp), cuối cùng luồng `main` sau khi `pthread_join` hết N thread thì cộng dồn mảng `tong_con[]` lại thành kết quả tổng cuối cùng. So sánh thời gian chạy (dùng lệnh `time ./chuong_trinh`) giữa bản chạy tuần tự (1 thread) và bản chia nhiều thread để tự cảm nhận lợi ích của đa luồng trên máy có nhiều nhân CPU.

---

## 23. Giao tiếp liên tiến trình (IPC): Pipe, FIFO, Message Queue, Shared Memory, Semaphore

Khi 2 tiến trình **độc lập** (không gian bộ nhớ riêng, khác với thread ở mục 22) cần trao đổi dữ liệu với nhau, cần một trong các cơ chế IPC (Inter-Process Communication) sau.

### 23.1. Pipe — kênh 1 chiều giữa tiến trình cha-con

```c
#include <stdio.h>
#include <unistd.h>

int main(void) {
    int fd[2];
    pipe(fd);   // fd[0]: dau doc, fd[1]: dau ghi

    if (fork() == 0) {
        // TIEN TRINH CON: chi ghi, dong dau doc lai cho gon
        close(fd[0]);
        write(fd[1], "Hello tu con\n", 13);
        close(fd[1]);
    } else {
        // TIEN TRINH CHA: chi doc, dong dau ghi lai
        close(fd[1]);
        char buf[64] = {0};
        read(fd[0], buf, sizeof(buf));
        printf("Cha nhan duoc: %s", buf);
        close(fd[0]);
    }
    return 0;
}
```

- `pipe(fd)` tạo ra 1 cặp file descriptor: `fd[0]` để đọc, `fd[1]` để ghi — dữ liệu ghi vào `fd[1]` sẽ đọc ra được từ `fd[0]`.
- Chỉ hoạt động giữa các tiến trình **có quan hệ họ hàng** (cha-con, hoặc anh em cùng cha) vì con kế thừa các fd đang mở của cha ngay tại thời điểm `fork()`.
- Đây chính là cơ chế đứng sau dấu `|` khi dùng trong terminal (mục 8, tài liệu lệnh terminal) — shell tự `pipe()` + `fork()` + `exec()` để nối 2 lệnh lại với nhau.

### 23.2. FIFO (Named Pipe) — pipe có tên, dùng được giữa các tiến trình không họ hàng

```bash
mkfifo /tmp/my_fifo   # tao 1 "file" dac biet kieu FIFO trong he thong file
```

```c
// Tien trinh A (ghi)
int fd = open("/tmp/my_fifo", O_WRONLY);
write(fd, "Hello\n", 6);
close(fd);

// Tien trinh B (doc) - chay hoan toan doc lap, khong can la con cua A
int fd = open("/tmp/my_fifo", O_RDONLY);
char buf[64];
read(fd, buf, sizeof(buf));
close(fd);
```

Khác biệt duy nhất so với pipe thường: FIFO có 1 đường dẫn thật trong hệ thống file (dùng `mkfifo`), nên **bất kỳ 2 tiến trình nào biết đường dẫn đó** đều có thể mở và giao tiếp, không bắt buộc phải có quan hệ cha-con.

### 23.3. Message Queue — trao đổi theo từng "gói tin" có cấu trúc

Khác với pipe (luồng byte thô, không có ranh giới message), message queue cho phép gửi/nhận từng gói tin riêng biệt, có thể phân loại theo `type`:

```c
#include <sys/msg.h>

struct MsgBuffer {
    long msg_type;      // bat buoc phai co, dung de phan loai/loc message khi nhan
    char msg_text[100];
};

int msgid = msgget(ftok(".", 65), 0666 | IPC_CREAT);  // tao/mo 1 message queue

struct MsgBuffer msg;
msg.msg_type = 1;
snprintf(msg.msg_text, sizeof(msg.msg_text), "Hello qua message queue");
msgsnd(msgid, &msg, sizeof(msg.msg_text), 0);          // gui

struct MsgBuffer nhan;
msgrcv(msgid, &nhan, sizeof(nhan.msg_text), 1, 0);     // nhan message co type = 1
printf("Nhan duoc: %s\n", nhan.msg_text);

msgctl(msgid, IPC_RMID, NULL);   // xoa message queue khi khong con dung nua
```

- `ftok()` sinh ra 1 "khóa" (key) duy nhất từ 1 đường dẫn file có sẵn, dùng để nhiều tiến trình độc lập cùng tham chiếu tới **đúng 1** message queue.
- Đây là API System V IPC truyền thống; ngoài ra còn có POSIX message queue (`mq_open`, `<mqueue.h>`) hiện đại hơn nhưng cùng mục đích, không nằm trong phạm vi cơ bản của tài liệu này.

### 23.4. Shared Memory — nhanh nhất vì các tiến trình cùng truy cập trực tiếp 1 vùng RAM

```c
#include <sys/shm.h>

int shmid = shmget(ftok(".", 75), 1024, 0666 | IPC_CREAT);  // xin 1 vung nho chung 1024 byte
char *data = shmat(shmid, NULL, 0);                          // gan (attach) vung nho vao khong gian dia chi cua tien trinh

// Tu day, doc/ghi "data" GIONG HET 1 mang bo nho binh thuong,
// va tien trinh khac attach cung shmid se THAY DUOC thay doi nay NGAY LAP TUC

shmdt(data);                       // go (detach) khoi tien trinh khi dung xong
shmctl(shmid, IPC_RMID, NULL);     // xoa vung shared memory (chi can 1 tien trinh goi)
```

Shared memory là cơ chế IPC **nhanh nhất** vì dữ liệu không cần copy qua lại giữa kernel và user-space như pipe/message queue — các tiến trình đọc/ghi thẳng vào cùng 1 vùng RAM vật lý. Đổi lại, bản thân shared memory **không tự đồng bộ hóa** — cần kết hợp với semaphore (bên dưới) để tránh nhiều tiến trình đọc/ghi chồng chéo cùng lúc, giống hệt vai trò của `mutex` giữa các thread ở mục 22.3.

### 23.5. Semaphore — đồng bộ hóa truy cập giữa các tiến trình

Semaphore hoạt động như 1 "bộ đếm" dùng chung giữa các tiến trình: mỗi lần 1 tiến trình muốn vào vùng tới hạn thì giảm biến đếm (`wait`/`P`), xong việc thì tăng lại (`post`/`V`); nếu biến đếm đã về 0, tiến trình khác muốn vào sẽ tự động bị block cho tới khi có tiến trình khác `post`.

```c
#include <semaphore.h>

sem_t *sem = sem_open("/my_sem", O_CREAT, 0644, 1);  // tao semaphore dem = 1 (hoat dong nhu 1 mutex lien-tien-trinh)

sem_wait(sem);      // giam bien dem; neu dang = 0 thi bi block cho o day
// ... vung toi han: doc/ghi shared memory an toan ...
sem_post(sem);      // tang bien dem lai, "danh thuc" tien trinh dang cho (neu co)

sem_close(sem);
sem_unlink("/my_sem");   // xoa semaphore khoi he thong khi khong con tien trinh nao dung
```

> Semaphore với giá trị đếm ban đầu = 1 hoạt động giống hệt `mutex` (mục 22.3) nhưng dùng được **giữa nhiều tiến trình** (không chỉ giữa các thread trong 1 tiến trình) — đây là điểm khác biệt cốt lõi cần nhớ.

### Bài thực hành đề xuất (mô hình producer-consumer)

Viết 2 chương trình riêng biệt: chương trình A (producer) ghi liên tục các số ngẫu nhiên vào 1 vùng shared memory; chương trình B (consumer) đọc và in ra các số đó. Dùng 2 semaphore (1 semaphore đếm "số slot trống", 1 semaphore đếm "số dữ liệu đã có") để đảm bảo producer không ghi đè dữ liệu consumer chưa kịp đọc, và consumer không đọc phải slot rỗng — đây là bài toán producer-consumer kinh điển của hệ điều hành.

---

## 24. Xử lý tín hiệu (Signal Handling)

Signal (tín hiệu) là cơ chế Linux dùng để **thông báo bất đồng bộ** cho 1 tiến trình rằng có 1 sự kiện nào đó vừa xảy ra (người dùng nhấn `Ctrl+C`, tiến trình con kết thúc, chương trình truy cập bộ nhớ sai...) — tiến trình nhận signal có thể chọn: bỏ qua, xử lý theo cách riêng, hoặc để hành vi mặc định của hệ thống xảy ra (thường là kết thúc chương trình).

### 24.1. Một số signal thường gặp

| Signal | Ý nghĩa | Có thể bắt (catch) được không? |
| --- | --- | --- |
| `SIGINT` | Người dùng nhấn `Ctrl+C` | Có |
| `SIGTERM` | Yêu cầu kết thúc chương trình một cách "lịch sự" (mặc định của lệnh `kill <PID>`, xem tài liệu terminal mục 25) | Có |
| `SIGKILL` | Buộc kết thúc ngay lập tức (`kill -9`) | **Không** — không thể bắt, chặn, hay bỏ qua |
| `SIGSEGV` | Truy cập bộ nhớ trái phép (segmentation fault) | Có (nhưng thường chỉ nên dùng để log rồi thoát, không nên cố "chữa cháy" tiếp tục chạy) |
| `SIGCHLD` | Một tiến trình con vừa kết thúc hoặc dừng | Có — hay dùng để tự động `wait()` con mà không cần gọi `wait()` chặn (blocking) ở luồng chính |

### 24.2. Đăng ký hàm xử lý signal bằng `sigaction` (khuyến nghị hơn `signal()`)

```c
#include <stdio.h>
#include <signal.h>
#include <unistd.h>

volatile sig_atomic_t dang_chay = 1;   // "volatile sig_atomic_t": kieu du lieu an toan de doc/ghi trong signal handler

void xu_ly_sigint(int signum) {
    (void)signum;
    dang_chay = 0;   // chi nen lam viec DON GIAN trong handler (khong goi printf/malloc - xem chu y ben duoi)
}

int main(void) {
    struct sigaction sa;
    sa.sa_handler = xu_ly_sigint;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);   // dang ky: khi nhan SIGINT (Ctrl+C), goi ham xu_ly_sigint thay vi thoat ngay

    printf("Dang chay... nhan Ctrl+C de dung an toan\n");
    while (dang_chay) {
        sleep(1);
    }

    printf("Da nhan Ctrl+C, don dep va thoat an toan\n");
    return 0;
}
```

- `sigaction()` được khuyến nghị dùng thay cho hàm `signal()` cũ hơn vì hành vi nhất quán, rõ ràng hơn giữa các hệ Unix khác nhau (hàm `signal()` cổ điển có một số khác biệt hành vi tùy hệ điều hành).
- **Lưu ý quan trọng:** signal handler chạy "chen ngang" luồng thực thi bình thường tại **bất kỳ thời điểm nào**, nên bên trong handler chỉ nên gọi các hàm "an toàn với signal" (async-signal-safe). `printf`, `malloc` **không** nằm trong danh sách an toàn này (vì chúng dùng buffer/khóa nội bộ, có thể đang dở dang khi signal chen ngang, gây deadlock hoặc crash) — cách an toàn phổ biến là chỉ set một biến cờ kiểu `volatile sig_atomic_t` trong handler (như ví dụ trên), rồi xử lý thực sự ở vòng lặp chính của `main`.

### 24.3. Gửi signal từ chính chương trình C — `kill()`

Ngoài việc gõ lệnh `kill <PID>` trong terminal (mục 25, tài liệu lệnh terminal), chương trình C cũng có thể tự gửi signal cho tiến trình khác bằng hàm `kill()` (dùng chung tên với lệnh shell nhưng đây là hàm C trong `<signal.h>`):

```c
#include <signal.h>

kill(pid_con, SIGTERM);   // gui yeu cau ket thuc "lich su" toi tien trinh co PID = pid_con
```

> Kết hợp `fork()` (mục 19) + `sigaction(SIGCHLD, ...)` là mẫu hình rất phổ biến trong các chương trình dạng server tự quản lý nhiều tiến trình con: cha không cần gọi `wait()` chặn liên tục, mà chỉ cần xử lý signal `SIGCHLD` để biết khi nào có con kết thúc và "dọn dẹp" (tránh zombie, xem lại mục 19.4) đúng lúc.


## Tổng kết — checklist kiến thức C cho trình độ Fresher trên Linux

### Phần nền tảng (Level 0 — C cơ bản đến nâng cao)

- [x] Biên dịch (`gcc`, `-c`, `-o`, `-Wall -Wextra`, header, `-I`)
- [x] Xuất/nhập dữ liệu (`printf`, `puts`, `putchar`, `scanf`, `fgets`, `sscanf`)
- [x] Cấu trúc điều khiển (`if/else`, `switch`, `for`, `while`, `do-while`, `break`/`continue`)
- [x] Mảng 1 chiều, nhiều chiều, mảng truyền cho hàm
- [x] Chuỗi và các hàm `<string.h>`
- [x] Con trỏ (cơ bản, con trỏ và mảng, con trỏ tới con trỏ, con trỏ hàm, callback thực sự, `void *`)
- [x] Truyền tham số/đối số (giá trị, địa chỉ, command line `argc`/`argv`)
- [x] Cấp phát bộ nhớ động (`malloc`/`calloc`/`realloc`/`free`) và các lỗi thường gặp
- [x] Struct, union, enum, typedef
- [x] Làm việc với file qua thư viện chuẩn (`fopen`, `fprintf`, `fgets`, `fread`, `fwrite`, `fclose`)
- [x] Thư viện tĩnh (`.a`) và thư viện động (`.so`), `ldd`/`nm`, `soname`/`rpath`
- [x] Makefile
- [x] Debug (`gdb` kể cả `watch`) và kiểm tra lỗi bộ nhớ (`valgrind`)
- [x] Cross-compile cơ bản (ARM32/ARM64, `-static`, kiểm tra ELF bằng `file`/`readelf`, chạy thử bằng QEMU, deploy lên board thật)
- [x] Thao tác bit (set/clear/toggle/check bit, bitmask, bit-field) — mục 16
- [x] Duyệt thư mục và lấy thông tin file (`stat`, `opendir`/`readdir`) — mục 17
- [x] Cấp phát bộ nhớ nâng cao (`mmap`, kể cả ứng dụng truy cập thanh ghi qua `/dev/mem`) — mục 18

### Phần lập trình hệ thống Linux (Level 1 — nền tảng của mọi driver)

- [x] Tiến trình: `fork`, họ `exec`, `wait`/`waitpid`, zombie process, orphan process — mục 19
- [x] I/O mức thấp: file descriptor, `open`/`read`/`write`/`close`, `lseek`, `fcntl`, `ioctl` — mục 20
- [x] I/O multiplexing: `select`, `poll`, `epoll` — mục 21
- [x] Lập trình đa luồng: `pthread_create`/`join`, `mutex`, `condition variable`, race condition, deadlock — mục 22
- [x] IPC: pipe, FIFO, message queue, shared memory, semaphore — mục 23
- [x] Xử lý tín hiệu (signal): `sigaction`, các signal thường gặp, async-signal-safe — mục 24
- [x] Công cụ debug hệ thống bổ sung: `strace`, `ltrace` (xem tài liệu `CAC_LENH_TERMINAL_CO_BAN_TREN_LINUX.md`, mục 34)

> Phần "Level 1" (mục 19–24) là nền tảng bắt buộc trước khi học viết kernel module/character device driver thật sự — đặc biệt là mục 20 (`ioctl`, file descriptor) vì đây chính là API mà driver expose ra cho user-space.

Với checklist trên, kiến thức đã đủ ở mức **Fresher/Junior C trên Linux**. Các bước tiếp theo tự nhiên sau khi vững phần này (không thuộc phạm vi tài liệu) sẽ là: lập trình đa tiến trình/đa luồng (`fork`, `pthread`), lập trình socket, gọi system call trực tiếp, và viết driver/character device — đúng với hướng đang học Embedded Linux/Yocto.
