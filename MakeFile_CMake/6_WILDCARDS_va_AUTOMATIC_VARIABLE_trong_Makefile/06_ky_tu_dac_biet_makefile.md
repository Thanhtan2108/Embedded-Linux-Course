# Ký Tự Đặc Biệt trong Makefile

## Phân biệt quan trọng trước tiên (bản gốc gộp chung, dễ gây hiểu lầm)

Có **2 nhóm ký tự đại diện khác nhau**, phục vụ mục đích khác nhau, không nên gọi chung là "wildcards" như nhau:

1. **Pattern rule của Make (`%`)** — dùng trong **target/dependency của rule**, để Make tự suy luận cách tạo 1 file từ 1 file khác theo khuôn mẫu tên. Đây là cơ chế riêng của Make.
2. **Glob của shell (`*`, `?`, `[...]`)** — dùng để khớp tên file thực tế đang tồn tại trên ổ đĩa, chỉ có tác dụng khi được Make chủ động "mở rộng" (expand) — thường thông qua hàm `$(wildcard ...)`. **Viết trực tiếp `SRCS = *.c` sẽ KHÔNG tự động lấy danh sách file `.c`** — đây là lỗi rất phổ biến của người mới học Makefile. Bắt buộc phải bọc trong `$(wildcard *.c)` thì Make mới thực sự dò danh sách file trên đĩa.

## 1. Pattern Rule (`%`)

- `%.o: %.c` nghĩa là: "để tạo ra bất kỳ file `xxx.o` nào, hãy tìm file `xxx.c` tương ứng và áp dụng công thức (command) bên dưới".
- `%` trong target và trong dependency phải khớp cùng 1 giá trị `xxx` với nhau trong cùng 1 lần áp dụng rule.

```makefile
%.o: %.c
	$(CC) -c $< -o $@
```

## 2. Hàm `$(wildcard ...)` — lấy danh sách file thực tế

```makefile
SRCS = $(wildcard *.c)     # dung dan, se dieu tra thu muc va tra ve danh sach cac file .c that su ton tai
OBJS = $(SRCS:.c=.o)       # bien doi tung phan tu trong SRCS: doi duoi .c thanh .o
```

- `$(SRCS:.c=.o)` là cú pháp "substitution reference" — cách viết gọn tương đương với `$(patsubst %.c,%.o,$(SRCS))`.

Ví dụ đầy đủ, gộp cả 2 phần trên:

```makefile
CC = gcc
CFLAGS = -Wall -Wextra

SRCS = $(wildcard *.c)
OBJS = $(SRCS:.c=.o)
TARGET = program

$(TARGET): $(OBJS)
	$(CC) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJS)
```

## 3. Automatic Variables (biến tự động)

Automatic variables là các biến đặc biệt được Make tự động gán giá trị **riêng cho từng rule** khi rule đó được thực thi.

| Biến | Ý nghĩa | Ví dụ (`prog: main.o util.o`) |
| --- | --- | --- |
| `$@` | tên của target hiện tại | `$@` = `prog` |
| `$<` | thành phần **đầu tiên** trong danh sách dependencies | `$<` = `main.o` |
| `$^` | **toàn bộ** dependencies, đã loại trùng lặp | `$^` = `main.o util.o` |
| `$?` | các dependencies **mới hơn** target — hữu ích khi muốn chỉ xử lý phần thay đổi | tùy thời điểm build |
| `$*` | phần "thân" khớp với `%` trong pattern rule (không gồm đuôi) | trong `%.o: %.c` build `main.o`, `$*` = `main` |

Ví dụ:

```makefile
program: main.o lib.o
	$(CC) $^ -o $@

%.o: %.c
	$(CC) -c $< -o $@
```

## Lưu ý quan trọng

- Pattern `%` giúp viết 1 rule dùng chung cho rất nhiều file `.c` → `.o`, không cần viết riêng từng rule như bài trước.
- Glob shell (`*.c`) chỉ có tác dụng "lấy danh sách file thật" khi đi qua `$(wildcard ...)`; nếu gán trực tiếp mà không bọc hàm, Make sẽ chỉ coi nó là chuỗi ký tự `*.c` thuần túy (chỉ thực sự được shell hiểu khi nằm trong dòng lệnh `command`, không phải trong khai báo biến).
- Automatic variables giúp Makefile ngắn gọn, tránh lặp lại tên file, giảm lỗi gõ sai khi viết rule.
- Nên dùng comment (`#`) để giải thích ý nghĩa của các pattern phức tạp khi Makefile phát triển lớn dần.
