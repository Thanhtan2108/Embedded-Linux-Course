# Chương trình Makefile đơn giản

## Mô tả

Đây là một ví dụ đơn giản về cách sử dụng Makefile để biên dịch chương trình C. Project này bao gồm việc tổ chức code thành các file riêng biệt và sử dụng Makefile để tự động hóa quá trình biên dịch.

## Cấu trúc thư mục

```plaintext
.
├── main.c      # File chứa hàm main và điểm vào chương trình
├── lib.c       # File chứa định nghĩa các hàm
├── lib.h       # File header chứa khai báo các hàm
└── Makefile    # File định nghĩa quy tắc biên dịch
```

## Chi tiết các file

### main.c

- Chứa hàm `main()` của chương trình.
- Include `lib.h`.
- Gọi hàm `mfunction()` rồi in ra `"Hello"`.

### lib.h

- File header chứa khai báo nguyên mẫu hàm `mfunction()`.
- Sử dụng header guard để tránh include đệ quy.

### lib.c

- Chứa định nghĩa chi tiết của hàm `mfunction()`.
- Hàm này in ra chuỗi `"mFunction"`.

### Makefile

Nội dung đầy đủ (bản gốc không có sẵn, bổ sung để chạy đúng như mô tả bên dưới):

```makefile
CC = gcc
CFLAGS = -I.
TARGET = main

main: main.o lib.o
	$(CC) $(CFLAGS) -o $(TARGET) main.o lib.o

main.o: main.c lib.h
	$(CC) $(CFLAGS) -c main.c -o main.o

lib.o: lib.c lib.h
	$(CC) $(CFLAGS) -c lib.c -o lib.o

clean:
	rm -f $(TARGET) *.o
```

- Target đầu tiên trong Makefile (`main`) chính là target mặc định — chạy `make` không kèm tên target cũng sẽ build target này.
- Cờ `-I.` ở đây không thực sự cần thiết (xem giải thích ở bài "Build nhiều file"), giữ lại chỉ để nhất quán với thói quen viết Makefile, không ảnh hưởng kết quả.

## Cách sử dụng

1. Đảm bảo đã cài đặt GCC và Make trên hệ thống (`sudo apt install build-essential`).

2. Mở terminal trong thư mục project.

3. Chạy lệnh sau để biên dịch:

   ```bash
   make main
   ```

   (Vì `main` cũng là target mặc định, chỉ cần gõ `make` cũng cho kết quả tương tự.)

4. Sau khi biên dịch thành công, chạy chương trình:

   ```bash
   ./main
   ```

5. **Đính chính:** không cần xóa file thực thi thủ công trước khi build lại. `make` tự động so sánh thời gian chỉnh sửa (timestamp) giữa file nguồn (`main.c`, `lib.c`, `lib.h`) và file đích — nếu bạn sửa bất kỳ file nào trong số này rồi chạy lại `make main`, nó sẽ tự phát hiện và build lại đúng phần cần thiết mà không cần xóa gì cả. Chỉ nên xóa thủ công (bằng `make clean`) khi muốn ép build lại toàn bộ từ đầu.

## Kết quả

Khi chạy chương trình, màn hình sẽ hiển thị:

```plaintext
mFunction
Hello
```
