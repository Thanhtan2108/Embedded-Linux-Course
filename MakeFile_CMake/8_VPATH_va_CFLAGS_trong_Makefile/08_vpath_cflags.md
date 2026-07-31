# Tìm Hiểu Về VPATH và CFLAGS trong Makefile

## Giới Thiệu

Khi project lớn dần, người ta thường tách file `.c` và file `.h` ra các thư mục riêng thay vì để chung 1 thư mục như các bài trước. Bài này tìm hiểu cách tổ chức và biên dịch một dự án C có cấu trúc thư mục phân tầng, sử dụng hai biến đặc biệt `VPATH` và `CFLAGS` trong Makefile.

## Cấu Trúc Thư Mục

```text
.
├── Makefile
├── main.c
├── src/
│   └── lib.c
└── inc/
    └── lib.h
```

- `src/`: chứa các file source code (`.c`) ngoài `main.c`.
- `inc/`: chứa các file header (`.h`).
- `Makefile`: file cấu hình để build dự án.

## Giải Thích Về VPATH và CFLAGS

### VPATH (Variable Path)

- `VPATH` là một biến đặc biệt trong Makefile để chỉ định thêm các thư mục mà `make` sẽ tìm **prerequisite** (file phụ thuộc, ví dụ file `.c` được ghi trong rule) nếu không tìm thấy ở thư mục hiện tại.
- Thứ tự tìm kiếm: (1) thư mục hiện tại (thư mục chứa Makefile) trước, (2) sau đó mới tới các thư mục liệt kê trong `VPATH`.
- Cú pháp: `VPATH = src` (có thể liệt kê nhiều thư mục, cách nhau dấu `:` hoặc dấu cách: `VPATH = src:core`).

### CFLAGS (Compiler Flags)

- `CFLAGS` là các tùy chọn được truyền cho compiler (GCC) mỗi khi biên dịch.
- Ở đây dùng `-I` để chỉ định thêm thư mục chứa file header khi compiler tìm `#include`.
- Cú pháp: `CFLAGS = -Iinc` (`-I inc` viết cách hoặc liền đều được).

## Makefile hoàn chỉnh (bản gốc chưa có ví dụ chạy được, bổ sung đầy đủ)

```makefile
CC = gcc
CFLAGS = -Wall -Wextra -Iinc
VPATH = src

TARGET = program
OBJS = main.o lib.o

$(TARGET): $(OBJS)
	$(CC) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

.PHONY: clean
clean:
	rm -f $(TARGET) $(OBJS)
```

Chạy build:

```bash
make
./program
```

## Cách Hoạt Động

1. `make` cần tạo `main.o` và `lib.o` (theo `OBJS`).
2. Rule pattern `%.o: %.c` áp dụng: với `main.o`, `make` tìm `main.c` — có sẵn ở thư mục hiện tại nên dùng luôn.
3. Với `lib.o`, `make` tìm `lib.c` ở thư mục hiện tại — không thấy — nhờ có khai báo `VPATH = src`, `make` tìm tiếp trong `src/` và thấy `src/lib.c`, dùng file này làm dependency thật sự (`$<` lúc này sẽ là `src/lib.c`).
4. Khi biên dịch `lib.c`, GCC cần tìm `#include "lib.h"` — nhờ `CFLAGS = -Iinc`, GCC tìm thấy `inc/lib.h`.

## Lưu ý quan trọng (bổ sung — hay bị hiểu nhầm)

- Dù `make` tìm thấy `lib.c` bên trong `src/` nhờ `VPATH`, file object `lib.o` sinh ra **vẫn nằm ở thư mục gốc (nơi chạy `make`)**, chứ **không** tự động được đặt vào `src/`. `VPATH` chỉ ảnh hưởng tới việc **tìm** prerequisite, không ảnh hưởng tới **nơi tạo ra** target.
- Nếu muốn file `.o` cũng nằm gọn trong một thư mục build riêng (ví dụ `build/`), cần cấu hình thêm bằng cách chỉ định đường dẫn đích tường minh trong rule (nằm ngoài phạm vi bài này, thường gặp khi học Makefile nâng cao hơn).
- `VPATH` áp dụng toàn cục cho cả Makefile; nếu chỉ muốn áp dụng cho 1 số rule cụ thể, có biến chuyên biệt hơn là `vpath` (chữ thường, kèm pattern) — có thể tìm hiểu thêm khi cần.

## Ưu Điểm

- Tổ chức code rõ ràng, phân tầng theo vai trò (source riêng, header riêng).
- Dễ dàng quản lý và bảo trì code khi project lớn dần.
- Tách biệt giữa interface (header trong `inc/`) và implementation (source trong `src/`).
