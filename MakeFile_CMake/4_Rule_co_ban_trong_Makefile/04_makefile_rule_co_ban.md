# Ví dụ về các Rule cơ bản trong Makefile

## Giới thiệu

Đây là một ví dụ đơn giản để minh họa cách sử dụng các rule cơ bản trong Makefile. Project này bao gồm một chương trình C đơn giản với các file nguồn được tách thành nhiều module.

## Cấu trúc thư mục

```text
.
├── main.c
├── lib.h
├── lib.c
└── Makefile
```

## Chức năng các file

1. **main.c**
   - Chứa hàm `main`.
   - Gọi hàm `mfunction()` từ thư viện `lib`.
   - In ra chuỗi `"Hello"`.

2. **lib.h & lib.c**
   - Định nghĩa và cài đặt hàm `mfunction()`.
   - Khi được gọi sẽ in ra chuỗi `"mFunction"`.

## Nhắc lại: cú pháp 1 rule trong Makefile

```makefile
target: dependencies
	command
```

- `target`: tên file (hoặc tên nhãn) muốn tạo ra.
- `dependencies`: danh sách các file mà `target` phụ thuộc vào — nếu bất kỳ file nào trong danh sách này mới hơn `target`, `make` sẽ chạy lại `command`.
- `command`: lệnh shell để tạo ra `target`. **Bắt buộc thụt đầu dòng bằng ký tự Tab.**

## Cấu trúc Makefile

Makefile trong project này có 4 rule chính:

1. **Rule biên dịch `main.o`**

   ```makefile
   main.o: main.c lib.h
   	gcc -c main.c -o main.o
   ```

   > **Bổ sung so với bản gốc:** dependencies nên có thêm `lib.h`, không chỉ `main.c`. Vì `main.c` có `#include "lib.h"`, nếu chỉ sửa `lib.h` (ví dụ đổi khai báo hàm) mà không sửa `main.c`, thiếu `lib.h` trong danh sách dependencies sẽ khiến `make` nghĩ `main.o` vẫn còn mới và **không** biên dịch lại — dẫn đến lỗi khó phát hiện.

2. **Rule biên dịch `lib.o`**

   ```makefile
   lib.o: lib.c lib.h
   	gcc -c lib.c -o lib.o
   ```

3. **Rule `all`**

   ```makefile
   all: main.o lib.o
   	gcc main.o lib.o -o main.exe
   ```

   > Trên Linux nên đặt tên file thực thi không kèm đuôi, ví dụ `main` thay vì `main.exe`.

4. **Rule `clean`**

   ```makefile
   clean:
   	rm -f main *.o
   ```

Makefile hoàn chỉnh sau khi sửa:

```makefile
all: main.o lib.o
	gcc main.o lib.o -o main

main.o: main.c lib.h
	gcc -c main.c -o main.o

lib.o: lib.c lib.h
	gcc -c lib.c -o lib.o

clean:
	rm -f main *.o
```

## Cách sử dụng

1. Biên dịch toàn bộ project:

   ```bash
   make all
   ```

2. Chạy chương trình:

   ```bash
   ./main
   ```

3. Dọn dẹp các file biên dịch:

   ```bash
   make clean
   ```

## Lưu ý

- Ở giai đoạn này, `all` và `clean` chưa được khai báo là `.PHONY` — nếu vô tình có 1 file tên là `all` hoặc `clean` nằm trong thư mục project, `make` có thể hiểu nhầm và bỏ qua rule. Cách khắc phục triệt để cho vấn đề này sẽ được trình bày ở bài riêng về `.PHONY`.

## Ưu điểm của Makefile

- Tự động hóa quá trình biên dịch.
- Chỉ biên dịch lại những file đã thay đổi (dựa vào dependencies và timestamp).
- Giảm thời gian rebuild project khi project lớn.
- Quản lý dependencies một cách tường minh, rõ ràng.
