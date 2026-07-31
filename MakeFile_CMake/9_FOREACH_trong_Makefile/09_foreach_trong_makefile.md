# Sử dụng foreach trong Makefile

Trong quá trình phát triển một dự án lớn, ta thường gặp trường hợp có nhiều thư mục chứa file mã nguồn (`.c`) hoặc file header (`.h`). Việc liệt kê thủ công tất cả các file/thư mục này trong Makefile sẽ rất tốn công và khó bảo trì. Đây chính là lúc cần dùng hàm `foreach` trong Makefile.

## Cấu trúc thư mục của dự án mẫu

```text
.
├── Makefile
├── core/
│   └── main.c
├── src/
│   ├── module_a.c
│   └── module_b.c
├── inc/
│   └── common.h
├── a/
│   └── a.h
└── b/
    └── b.h
```

- `core/`: chứa file `main.c` và các thành phần lõi (core) của chương trình.
- `src/`: chứa các file mã nguồn (`.c`) khác.
- `inc/`, `a/`, `b/`: chứa các file header chính và phụ trợ.

## Cú pháp của `foreach`

```makefile
$(foreach var, list, text)
```

Trong đó:

- `var`: biến tạm thời, lưu giá trị từng phần tử của `list` trong mỗi vòng lặp.
- `list`: danh sách các phần tử cần duyệt qua.
- `text`: biểu thức được tính lại cho mỗi phần tử của `list`; kết quả cuối cùng là toàn bộ các `text` được nối lại bằng dấu cách.

## Ứng dụng thường gặp

1. Tự động tạo danh sách include path (`-I...`) từ danh sách thư mục header.
2. Thu thập tất cả file nguồn từ nhiều thư mục khác nhau (thường kết hợp với `wildcard`).
3. Tự động tạo danh sách object file tương ứng (thường kết hợp với `patsubst`).

### Ví dụ 1 — sinh danh sách cờ `-I` từ danh sách thư mục header

```makefile
INC_DIRS = inc a b
CFLAGS  += $(foreach dir, $(INC_DIRS), -I$(dir))
# ket qua CFLAGS duoc them: -Iinc -Ia -Ib
```

### Ví dụ 2 — thu thập file `.c` từ nhiều thư mục (kết hợp `wildcard`)

```makefile
SRC_DIRS = core src
SRCS = $(foreach dir, $(SRC_DIRS), $(wildcard $(dir)/*.c))
# SRCS = core/main.c src/module_a.c src/module_b.c
```

## Makefile hoàn chỉnh, chạy được (bản gốc chỉ dừng ở ví dụ rời rạc, bổ sung ghép lại đầy đủ)

```makefile
CC = gcc
CFLAGS = -Wall -Wextra

INC_DIRS = inc a b
CFLAGS += $(foreach dir, $(INC_DIRS), -I$(dir))

SRC_DIRS = core src
SRCS = $(foreach dir, $(SRC_DIRS), $(wildcard $(dir)/*.c))
OBJS = $(patsubst %.c,%.o,$(SRCS))

TARGET = program

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJS)
```

- `$(patsubst %.c,%.o,$(SRCS))`: đổi đuôi `.c` thành `.o` cho từng phần tử trong `SRCS`, giữ nguyên đường dẫn thư mục (ví dụ `src/module_a.c` → `src/module_a.o`) — khác với cách dùng `VPATH` ở bài trước (nơi `.o` luôn nằm ở thư mục gốc), cách này giữ file `.o` cùng thư mục với file `.c` gốc.
- Rule pattern `%.o: %.c` vẫn áp dụng đúng dù `SRCS` chứa đường dẫn có thư mục con, vì `%` khớp toàn bộ phần trước đuôi file, kể cả phần đường dẫn.

## Lưu ý

- `foreach` chỉ là công cụ "lặp và sinh chuỗi văn bản" — bản thân nó không tạo file, không kiểm tra file tồn tại; muốn lấy danh sách file thật trên đĩa vẫn phải kết hợp với `$(wildcard ...)` như ở ví dụ 2.
- Khi project có nhiều thư mục con phức tạp hơn nữa (nhiều cấp thư mục lồng nhau), có thể cân nhắc dùng `$(shell find . -name "*.c")` thay cho `wildcard` + `foreach`, hoặc chuyển sang dùng công cụ build hệ thống hóa hơn (CMake) — nhưng với quy mô project vừa và nhỏ, `foreach` kết hợp `wildcard`/`patsubst` như trên là đủ dùng và dễ hiểu.
