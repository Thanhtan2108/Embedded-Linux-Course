# Xây Dựng Project C Sử Dụng Trình Biên Dịch GCC

Đây là một project đơn giản để minh họa cách biên dịch chương trình C sử dụng trình biên dịch GCC mà không cần IDE.

## Cấu Trúc Project

```text
.
└── main.c   # Chương trình C đơn giản in ra "Hello world"
```

## Cách Biên Dịch và Chạy Chương Trình (trên Linux/Ubuntu)

1. Mở terminal tại thư mục chứa project.

2. Biên dịch chương trình bằng GCC:

   ```bash
   gcc main.c -o main
   ```

   Trong đó:

   - `main.c` là file mã nguồn.
   - `-o` chỉ định tên file đầu ra.
   - `main` là tên file thực thi được tạo ra (trên Linux, file thực thi **không cần** đuôi `.exe` — đó là quy ước của Windows).

3. Chạy chương trình:

   ```bash
   ./main
   ```

   Dấu `./` bắt buộc phải có vì thư mục hiện tại thường không nằm trong biến môi trường `PATH`, nên phải chỉ rõ file thực thi nằm ở "ngay đây".

## Bên trong lệnh `gcc main.c -o main` thực chất gồm 4 bước

Khi gõ 1 lệnh `gcc` duy nhất, GCC âm thầm thực hiện 4 giai đoạn:

1. **Tiền xử lý (preprocessing)** — xử lý các dòng bắt đầu bằng `#` (như `#include`, `#define`), sinh ra mã nguồn đã được "mở rộng" đầy đủ.
2. **Biên dịch (compilation)** — chuyển mã nguồn C đã tiền xử lý thành mã assembly.
3. **Hợp dịch (assembly)** — chuyển mã assembly thành mã máy, đóng gói thành file object (`.o`).
4. **Liên kết (linking)** — ghép file object với các thư viện cần thiết (ví dụ `libc` chứa `printf`) để tạo ra file thực thi hoàn chỉnh.

Có thể xem riêng từng bước bằng các cờ:

```bash
gcc -E main.c -o main.i     # chi tien xu ly
gcc -S main.i -o main.s     # chi bien dich sang assembly
gcc -c main.s -o main.o     # chi hop dich sang file object
gcc main.o -o main          # chi lien ket
```

Cách rút gọn `gcc main.c -o main` sẽ tự động chạy đủ cả 4 bước này.

## Nên bật cảnh báo khi biên dịch

Ngay từ chương trình đầu tiên, nên tập thói quen thêm `-Wall -Wextra` để GCC cảnh báo các lỗi tiềm ẩn (biến khai báo nhưng không dùng, thiếu `return`, so sánh nhầm kiểu...) — các lỗi này vẫn biên dịch được bình thường nhưng dễ gây bug khó tìm khi chạy:

```bash
gcc -Wall -Wextra main.c -o main
```

## Lưu Ý

- Mỗi khi thay đổi mã nguồn, bạn cần biên dịch lại chương trình bằng GCC — GCC không tự động phát hiện thay đổi.
- File đầu ra là file nhị phân đã được biên dịch cho đúng kiến trúc CPU của máy đang biên dịch (ví dụ x86_64), và có thể chạy trực tiếp trên máy đó.
- Muốn kiểm tra phiên bản GCC đang cài: `gcc --version`. Nếu chưa có: `sudo apt install build-essential`.
