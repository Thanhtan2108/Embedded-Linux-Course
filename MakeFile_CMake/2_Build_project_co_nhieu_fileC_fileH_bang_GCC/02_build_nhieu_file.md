# Dự án Build C với nhiều File và GCC

Đây là một dự án mẫu để minh họa cách build một dự án C có nhiều file nguồn (`.c`) và file header (`.h`) bằng trình biên dịch GCC.

## Cấu trúc dự án

```text
.
├── main.c   # File chính chứa hàm main của chương trình
├── lib.h    # File header chứa khai báo nguyên mẫu hàm
└── lib.c    # File nguồn chứa định nghĩa của các hàm
```

Nội dung minh họa:

```c
// lib.h
#ifndef LIB_H
#define LIB_H

void mfunction(void);

#endif
```

```c
// lib.c
#include <stdio.h>
#include "lib.h"

void mfunction(void) {
    printf("mFunction\n");
}
```

```c
// main.c
#include <stdio.h>
#include "lib.h"

int main(void) {
    mfunction();
    printf("Hello\n");
    return 0;
}
```

## Cách thức hoạt động

Dự án này minh họa hai cách để build một chương trình C có nhiều file.

### Cách 1: Build từng bước

1. Build các file `.c` thành file object (`.o`):

   ```bash
   gcc -c main.c -o main.o
   gcc -c lib.c -o lib.o
   ```

   Trong đó:

   - `-c`: chỉ biên dịch tới bước tạo file object, chưa liên kết (linking) — nếu thiếu 1 trong 2 file `.o` thì bước link sau sẽ báo lỗi `undefined reference`.
   - `-o`: chỉ định tên file output.

2. Link các file object thành file thực thi:

   ```bash
   gcc main.o lib.o -o program
   ```

3. Chạy chương trình:

   ```bash
   ./program
   ```

### Cách 2: Build trực tiếp trong một lệnh

Có thể build trực tiếp tất cả các file trong một lệnh duy nhất:

```bash
gcc main.c lib.c -o program
```

> **Đính chính:** cờ `-I.` **không bắt buộc** trong ví dụ này. Khi include bằng dấu ngoặc kép — `#include "lib.h"` — GCC mặc định đã tìm header ngay trong thư mục chứa file `.c` đang biên dịch (tức thư mục hiện tại ở đây), nên không cần chỉ định thêm `-I.`.
>
> `-I<thư_mục>` chỉ thực sự cần thiết khi header nằm ở một thư mục **khác** với file `.c`, ví dụ header đặt trong thư mục `inc/` riêng:
>
> ```bash
> gcc main.c lib.c -I inc -o program
> ```
>
> (Chủ đề tổ chức header/source theo thư mục riêng sẽ được nói kỹ hơn ở bài VPATH/CFLAGS.)

## Lưu ý quan trọng

- Nếu project có cấu trúc phức tạp với nhiều thư mục con, hoặc có nhiều file `.c`, nên dùng Makefile để quản lý quá trình build thay vì gõ tay từng lệnh `gcc` (xem các bài tiếp theo).
- File `.h` nên dùng header guard (`#ifndef`, `#define`, `#endif`) để tránh lỗi "redefinition" khi bị include nhiều lần gián tiếp qua nhiều file `.c` khác nhau.
- Lỗi hay gặp: quên link đủ file `.o` (ví dụ chỉ `gcc main.o -o program` mà thiếu `lib.o`) sẽ báo lỗi dạng `undefined reference to 'mfunction'`.

## Kết quả chạy chương trình

```text
mFunction
Hello
```
