# Biến trong Makefile

## Giới thiệu

Trong Makefile, biến (variables) là một thành phần quan trọng giúp lưu trữ và tái sử dụng các giá trị. Việc sử dụng biến giúp code trở nên linh hoạt và dễ bảo trì hơn — thay vì gõ tay `gcc` và tên file lặp lại ở nhiều rule, ta gom vào biến để sửa một chỗ là áp dụng toàn Makefile.

## Cú pháp khai báo biến

1. **Cách khai báo biến**:

   ```makefile
   NAME = VALUE
   ```

2. **Cách sử dụng biến**:
   - Dùng `${NAME}`
   - Hoặc `$(NAME)` (cách viết phổ biến hơn, nên dùng thống nhất 1 kiểu trong cùng Makefile)

## Các biến thường dùng trong Makefile

1. **Compiler (`CC`)**
   - `CC = gcc`: dùng cho các file `.c`.
   - `CC = g++`: dùng cho các file `.cpp`.

2. **Compiler Flags (`CFLAGS`)**
   - `CFLAGS = -I.`: flag chỉ định thư mục chứa header files.
   - Có thể thêm các flag khác:
     - `-Wall`: hiển thị tất cả cảnh báo.
     - `-Wextra`: bật thêm các cảnh báo mà `-Wall` chưa bao gồm.
     - `-O2`: tối ưu hóa code mức 2.
     - `-g`: thêm thông tin debug (cần khi dùng `gdb`).

3. **Dependencies (`DEPS`)**
   - `DEPS = lib.h`: liệt kê các file header cần thiết, dùng làm dependency chung cho nhiều rule `.o`.
   - Có thể khai báo nhiều file: `DEPS = lib1.h lib2.h`.

4. **Target và Objects (`TARGET`, `OBJS`)**
   - `TARGET = program`: tên file thực thi cuối cùng.
   - `OBJS = main.o lib.o`: danh sách các file object cần link lại với nhau.

## Ví dụ sử dụng đầy đủ (bản gốc bị thiếu khai báo `TARGET`, bổ sung lại cho chạy được)

```makefile
CC = gcc
CFLAGS = -Wall -Wextra -I.
DEPS = lib.h
OBJS = main.o lib.o
TARGET = program

$(TARGET): $(OBJS)
	$(CC) -o $(TARGET) $(OBJS)

main.o: main.c $(DEPS)
	$(CC) $(CFLAGS) -c main.c -o main.o

lib.o: lib.c $(DEPS)
	$(CC) $(CFLAGS) -c lib.c -o lib.o

clean:
	rm -f $(TARGET) $(OBJS)
```

> **Đính chính:** Makefile gốc dùng `${TARGET}` và `${OBJS}` nhưng **không hề khai báo** `TARGET`, và khai báo `DEPS` nhưng không dùng ở rule nào — nếu chạy `make` với Makefile như vậy, `TARGET` sẽ rỗng và lệnh link sẽ lỗi. Ví dụ trên đã bổ sung khai báo `TARGET = program` và dùng `$(DEPS)` làm dependency cho cả `main.o` lẫn `lib.o`.

## Các toán tử gán biến (bổ sung — quan trọng nhưng bản gốc chưa có)

| Toán tử | Ý nghĩa |
| --- | --- |
| `NAME = value` | gán "đệ quy" (recursive) — giá trị chỉ thực sự được tính khi biến được dùng, cho phép biến này tham chiếu tới biến khác định nghĩa sau nó |
| `NAME := value` | gán "tức thời" (simple/immediate) — giá trị được tính ngay tại dòng khai báo, không phụ thuộc các biến định nghĩa sau |
| `NAME ?= value` | chỉ gán nếu `NAME` **chưa** có giá trị trước đó (ví dụ chưa được truyền từ dòng lệnh hoặc biến môi trường) |
| `NAME += value` | nối thêm `value` vào giá trị hiện có của `NAME`, cách nhau bởi dấu cách |

Ví dụ minh họa sự khác biệt giữa `=` và `:=`:

```makefile
A = foo
B = $(A)bar   # dùng =, nên gán "đệ quy"
A = baz
# tại thời điểm B được SỬ DỤNG, A đã là "baz" -> B = "bazbar"
```

```makefile
A := foo
B := $(A)bar  # dùng :=, gán ngay lập tức
A := baz
# B đã được tính từ trước với A = "foo" -> B = "foobar"
```

Thực hành: dùng `:=` khi muốn giá trị cố định ngay tại thời điểm khai báo (tránh bug khó lường khi Makefile lớn), dùng `?=` cho các biến người dùng có thể muốn ghi đè.

## Ghi đè giá trị biến khi chạy `make`

```bash
make CC=clang CFLAGS="-O2 -Wall"
```

Giá trị truyền từ dòng lệnh sẽ được ưu tiên hơn giá trị gán bằng `=`/`:=` trong Makefile (trừ khi Makefile dùng `override`).

## Lưu ý

- Tên biến trong Makefile phân biệt chữ hoa/thường (`CC` khác `cc`).
- Nên dùng biến (`CC`, `CFLAGS`, `TARGET`, `OBJS`) ngay từ đầu để dễ dàng thay đổi và bảo trì Makefile khi project phát triển lớn hơn.
