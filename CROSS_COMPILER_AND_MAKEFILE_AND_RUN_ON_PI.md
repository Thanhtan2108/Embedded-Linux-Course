# BIÊN DỊCH ĐƯỢC TRÊN MÁY HOST VÀ BIÊN DỊCH CHÉO CHO MÁY TARGET BẰNG MAKEFILE

## Target

Biên dịch chéo chương trình C hello.c cho ARM32 (armhf) và ARM64 (aarch64).

Viết Makefile để tự động hóa.

Chạy binary đã cross-compile trên QEMU (user-mode) và mô phỏng Pi (system-mode) khi cần.

## A. Cài toolchains & QEMU trên Ubuntu (VM)

```bash
sudo apt update
sudo apt install build-essential gcc-arm-linux-gnueabihf gcc-aarch64-linux-gnu \
    qemu-user qemu-user-static qemu-system-arm qemu-system-aarch64 -y
```

Kiểm tra:

```bash
arm-linux-gnueabihf-gcc -v
aarch64-linux-gnu-gcc -v
qemu-arm --version
qemu-aarch64 --version
qemu-system-aarch64 --version
```

## B. Biên dịch bằng Compiler

Giả sử bạn có file `hello.c` với nội dung đơn giản:

```c
#include <stdio.h>

int main() {
    printf("Hello\n");
    return 0;
}
```

Quá trình **xây dựng (build)** một chương trình C thường gồm 4 giai đoạn:

1. **Tiền xử lý (Preprocessing)**
2. **Biên dịch sang Assembly (Compilation)**
3. **Dịch Assembly thành mã đối tượng (Assembly)**
4. **Liên kết thành chương trình thực thi (Linking)**

Để minh họa rõ từng giai đoạn, mỗi bước dưới đây sẽ sử dụng **đầu ra của bước trước** làm đầu vào cho bước tiếp theo.

---

### 1. Tiền xử lý (Preprocessing) – tạo file `.i`

```bash
gcc -E hello.c -o hello.i
```

- Sinh ra file `hello.i`.
- Xử lý các chỉ thị tiền xử lý như:
  - `#include`
  - `#define`
  - Macro
  - `#if`, `#ifdef`, `#ifndef`, ...

Sau bước này, toàn bộ nội dung của các file header (ví dụ `stdio.h`) đã được chèn vào mã nguồn và các macro đã được mở rộng.

---

### 2. Biên dịch sang Assembly (Compilation) – tạo file `.s`

```bash
gcc -S hello.i -o hello.s
```

- Sinh ra file `hello.s`.
- Chuyển mã C đã qua tiền xử lý thành mã Assembly của kiến trúc CPU đang sử dụng (x86-64, ARM, RISC-V,...).

---

### 3. Dịch Assembly thành mã đối tượng (Assembly) – tạo file `.o`

```bash
gcc -c hello.s -o hello.o
```

- Sinh ra file `hello.o` (*object file*).
- File `.o` chứa:
  - Mã máy (machine code)
  - Bảng ký hiệu (Symbol Table)
  - Thông tin Relocation
  - Các section như `.text`, `.data`, `.bss`, ...

Đây **chưa phải là chương trình hoàn chỉnh** và chưa thể thực thi vì vẫn còn các ký hiệu (symbol) chưa được liên kết.

---

### 4. Liên kết (Linking) – tạo file thực thi

```bash
gcc hello.o -o hello
```

- Sinh ra file thực thi `hello`.
- Trình liên kết (Linker) sẽ kết hợp:
  - File object của chương trình (`hello.o`)
  - Startup code
  - Thư viện chuẩn C (`libc`)
  - Các thư viện cần thiết khác

để tạo thành chương trình hoàn chỉnh.

Trên Linux, chương trình được chạy bằng:

```bash
./hello
```

Trên Windows, file thực thi thường có tên:

```bash
hello.exe
```

---

### 📌 Tóm tắt

| Giai đoạn | Lệnh | Kết quả |
| --------- | ---- | -------- |
| 1. Tiền xử lý (Preprocessing) | `gcc -E hello.c -o hello.i` | `hello.i` |
| 2. Biên dịch (Compilation) | `gcc -S hello.i -o hello.s` | `hello.s` |
| 3. Dịch Assembly (Assembly) | `gcc -c hello.s -o hello.o` | `hello.o` |
| 4. Liên kết (Linking) | `gcc hello.o -o hello` | `hello` (Linux) hoặc `hello.exe` (Windows) |

---

### 📌 Lưu ý

GCC có khả năng **tự động thực hiện các giai đoạn trước đó** nếu đầu vào là file nguồn `.c`.

Ví dụ:

```bash
gcc -S hello.c
```

GCC sẽ tự động:

```text
hello.c
    │
    ▼
Preprocessing
    │
    ▼
Compilation
    │
    ▼
hello.s
```

Tương tự:

```bash
gcc -c hello.c
```

GCC sẽ tự động thực hiện:

```text
hello.c
    │
    ▼
Preprocessing
    │
    ▼
Compilation
    │
    ▼
Assembly
    │
    ▼
hello.o
```

Trong tài liệu này, mỗi bước sử dụng **đầu ra của bước trước** (`.i → .s → .o`) nhằm minh họa rõ ràng từng giai đoạn của quá trình build.

---

### Makefile mẫu

Đây là một `Makefile` giúp tự động hóa toàn bộ 4 giai đoạn trên.

```Makefile
# Trình biên dịch
CC = gcc

# Tên file nguồn và các file trung gian
SRC = hello.c
PRE = hello.i
ASM = hello.s
OBJ = hello.o
EXE = hello

# Mục tiêu mặc định
all: $(EXE)

# Bước 1: Preprocessing
$(PRE): $(SRC)
	$(CC) -E $(SRC) -o $(PRE)

# Bước 2: Compilation
$(ASM): $(PRE)
	$(CC) -S $(PRE) -o $(ASM)

# Bước 3: Assembly
$(OBJ): $(ASM)
	$(CC) -c $(ASM) -o $(OBJ)

# Bước 4: Linking
$(EXE): $(OBJ)
	$(CC) $(OBJ) -o $(EXE)

# Dọn dẹp các file sinh ra
clean:
	rm -f $(PRE) $(ASM) $(OBJ) $(EXE)
```

---

## 📌 Cách sử dụng

Lưu `Makefile` cùng thư mục với `hello.c`.

Biên dịch:

```bash
make
```

Kết quả sẽ tạo các file:

```text
hello.i
hello.s
hello.o
hello
```

Chạy chương trình trên Linux:

```bash
./hello
```

Trên Windows:

```text
hello.exe
```

Xóa toàn bộ các file sinh ra:

```bash
make clean
```

## C. Biên dịch chéo thủ công (ARM32 & ARM64)

Từ ~/embedded_course/Lesson02_Cross_Compiler/HelloWorld:

ARM32 (armhf):

```bash
arm-linux-gnueabihf-gcc -static hello.c -o hello_arm32
file hello_arm32   # expect: ELF 32-bit LSB executable, ARM
qemu-arm ./hello_arm32
# should print: Hello, World!
```

ARM64 (aarch64):

```bash
aarch64-linux-gnu-gcc -static hello.c -o hello_arm64
file hello_arm64   # expect: ELF 64-bit LSB executable, ARM aarch64
qemu-aarch64 ./hello_arm64
# should print: Hello, World!
```

Ghi chú: -static giúp chạy trên QEMU user-mode dễ dàng vì tránh dependency runtime libs.

Kiểm tra thành công

file hello_arm32 / file hello_arm64 cho thấy các ELF đúng kiến trúc.

QEMU chạy và in ra content.

## D. Makefile (Build chương trình cho cả ARM32 và ARM64)

### Nội dung Makefile

```Makefile
# File nguồn
SRC = hello.c

# ARM32 Toolchain
CC_ARM32 = arm-linux-gnueabihf-gcc
OUT_ARM32 = hello_arm32

# ARM64 Toolchain
CC_ARM64 = aarch64-linux-gnu-gcc
OUT_ARM64 = hello_arm64

.PHONY: all arm32 arm64 run-arm32 run-arm64 clean

# Build cả ARM32 và ARM64
all: arm32 arm64

# Build chương trình ARM32
$(OUT_ARM32): $(SRC)
	$(CC_ARM32) -static $(SRC) -o $(OUT_ARM32)

arm32: $(OUT_ARM32)

# Build chương trình ARM64
$(OUT_ARM64): $(SRC)
	$(CC_ARM64) -static $(SRC) -o $(OUT_ARM64)

arm64: $(OUT_ARM64)

# Chạy chương trình ARM32 bằng QEMU
run-arm32: arm32
	qemu-arm ./$(OUT_ARM32)

# Chạy chương trình ARM64 bằng QEMU
run-arm64: arm64
	qemu-aarch64 ./$(OUT_ARM64)

# Xóa các file được tạo ra
clean:
	rm -f $(OUT_ARM32) $(OUT_ARM64)
```

---

### 📌 Giải thích

#### Build ARM32

```Makefile
$(OUT_ARM32): $(SRC)
	$(CC_ARM32) -static $(SRC) -o $(OUT_ARM32)
```

Thực hiện biên dịch `hello.c` bằng trình biên dịch chéo:

```bash
arm-linux-gnueabihf-gcc
```

để tạo file thực thi:

```text
hello_arm32
```

---

#### Build ARM64

```Makefile
$(OUT_ARM64): $(SRC)
	$(CC_ARM64) -static $(SRC) -o $(OUT_ARM64)
```

Thực hiện biên dịch bằng:

```bash
aarch64-linux-gnu-gcc
```

để tạo file thực thi:

```text
hello_arm64
```

---

#### Tại sao sử dụng `-static`?

Tùy chọn:

```bash
-static
```

yêu cầu GCC **liên kết tĩnh (Static Linking)** với các thư viện chuẩn (như `libc`).

Nhờ đó:

- File thực thi sẽ chứa đầy đủ các thư viện cần thiết.
- Không phụ thuộc vào thư viện C của hệ thống ARM khi chạy.
- Có thể chạy trực tiếp bằng QEMU mà không cần chỉ định đường dẫn đến thư viện ARM.

Ví dụ:

```bash
qemu-arm ./hello_arm32
```

Nếu **không sử dụng** `-static`, chương trình thường phải chạy như sau:

```bash
qemu-arm -L /usr/arm-linux-gnueabihf ./hello_arm32
```

để QEMU tìm được các thư viện động (Shared Libraries) của hệ thống ARM.

---

#### Build cả hai chương trình

```Makefile
all: arm32 arm64
```

Khi chạy:

```bash
make
```

Make sẽ lần lượt:

1. Build chương trình ARM32.
2. Build chương trình ARM64.

---

#### Chạy bằng QEMU

ARM32:

```bash
make run-arm32
```

tương đương:

```bash
qemu-arm ./hello_arm32
```

ARM64:

```bash
make run-arm64
```

tương đương:

```bash
qemu-aarch64 ./hello_arm64
```

---

#### Dọn dẹp

```bash
make clean
```

sẽ xóa các file thực thi:

```text
hello_arm32
hello_arm64
```

---

### 📌 Cách dùng

#### Build cả ARM32 và ARM64

```bash
make
```

#### Chỉ build ARM32

```bash
make arm32
```

#### Chỉ build ARM64

```bash
make arm64
```

#### Build và chạy ARM32

```bash
make run-arm32
```

#### Build và chạy ARM64

```bash
make run-arm64
```

#### Xóa các file đã tạo

```bash
make clean
```

---

### 📌 Chú ý

Trong Makefile này, mỗi lệnh GCC chỉ gồm một dòng:

```Makefile
$(CC_ARM32) -static hello.c -o hello_arm32
```

hoặc

```Makefile
$(CC_ARM64) -static hello.c -o hello_arm64
```

Tuy nhiên, GCC **không biên dịch trực tiếp từ C sang file thực thi**.

Bên trong, GCC vẫn tự động thực hiện đầy đủ các giai đoạn của quá trình build:

```text
hello.c
    │
    ▼
Preprocessing
    │
    ▼
Compilation
    │
    ▼
Assembly
    │
    ▼
Linking
    │
    ▼
hello_arm32 hoặc hello_arm64
```

Các file trung gian như:

```text
.i
.s
.o
```

được GCC tạo dưới dạng tạm thời (temporary files) và tự động xóa sau khi quá trình build hoàn thành.

---

### 📌 Kiểm tra kết quả

Build thành công khi:

```bash
make
```

không báo lỗi và tạo ra hai file:

```text
hello_arm32
hello_arm64
```

Chạy:

```bash
make run-arm32
```

kết quả:

```text
Hello, World!
```

Chạy:

```bash
make run-arm64
```

kết quả:

```text
Hello, World!
```

## E. Chạy trên máy tính Pi thật

Sau khi Biên dịch chéo thành công, có thể scp các file thực thi từ máy host(Ubuntu) sang máy target(Pi) để chạy trên máy target

Vì đây chỉ là 1 chương trình user_space nên không cần flash lên thẻ SD. chỉ flash lên thẻ SD khi cần thay kernel hoặc thay đổi hệ thống tệp boot trên Pi

Quá trình thực hiện như sau:

### 1. Kiểm tra điều kiện trên Pi trước khi chép

Trên Pi (SSH hoặc console) chạy:

```bash
uname -m        # xem kiến trúc OS đang chạy (armv7l = 32-bit, aarch64 = 64-bit)
uname -a        # xem kernel/version
```

Yêu cầu: nếu bạn biên dịch cho ARM64 (aarch64) thì Pi phải chạy 64-bit OS (ví dụ Raspberry Pi OS 64-bit hoặc Ubuntu Server aarch64). Nếu Pi đang chạy 32-bit, binary aarch64 sẽ không chạy → lỗi Exec format error.

### 2. Chuẩn bị binary trên host

Tiến hành biên dịch chéo file user_sapce trên host theo đúng kiến trúc của Pi aarch64

Sau khi biên dịch thành công, đã có hello_arm64 (hoặc tên file). Kiểm tra trên host:

```bash
file hello_arm64
readelf -h hello_arm64 | head
```

Kết quả file phải báo ELF 64-bit LSB executable, ARM aarch64.

Nếu bạn build static (-static) thì dễ nhất: không phụ thuộc thư viện target. Nếu dynamic, cần đảm bảo libc/glibc tương thích trên Pi.

### 3. Chép file lên Pi

Tra địa chỉ ip của Pi bằng cách, trên máy host(ubuntu):

```bash
ping -4 hostname.local # hostname.local là tên host mặc định của máy tính Pi khi cài Raspberry Pi OS, tên này có thể đổi trong quá trình cài OS cho Pi
```

Trên terminal sẽ hiển thị IP của máy Pi

Ví dụ IP Pi là 192.168.1.136, username là nthan:

```bash
scp hello_arm64 nthan@192.168.1.136:/home/nthan/đường dẫn đến thư mục muốn lưu
# hoặc rsync
rsync -avP hello_arm64 nthan@192.168.1.136:/home/nthan/đường dẫn đến thư mục muốn lưu
```

### 4. SSH vào Pi, cấp quyền và chạy

Các `quyền` được cấp qua `chmod` như sau:

#### 4.1. Các loại quyền cơ bản

`Một file (hoặc thư mục)` có `3 loại quyền`:

`r (read)` → `đọc nội dung file / liệt kê thư mục`

`w (write)` → `ghi nội dung file / tạo, xóa file trong thư mục`

`x (execute)` → `chạy file (nếu là chương trình/script) / cho phép “traverse” thư mục`

`Mỗi loại quyền` được `áp dụng cho 3 đối tượng`:

`user (u)`: `chủ sở hữu file`

`group (g)`: `nhóm sở hữu file`

`others (o)`: `những người dùng còn lại`

`all (a)` : `chỉ chung cả 3 đối tượng`

=> Cấu trúc là : `-rwx(user)rwx(gruop)rwx(others)`, những `quyền` nào `không được cấp` sẽ thay bằng dấu `-`.

Ví dụ khi gõ `ls -l hello.c` sẽ thấy:

```bash
-rw-r--r--  1 thanhtan users  120 Sep 16 12:34 hello.c
```

Giải thích:

`-` → là `file thường` (nếu d thì là thư mục)

`rw-` → user có quyền đọc/ghi

`r--` → group chỉ đọc

`r--` → others chỉ đọc

#### 4.2. Dùng chmod để thay đổi quyền

Có `2 cách`: `symbolic mode` và `numeric mode`.

📌 Symbolic mode:

```bash
chmod u+x hello.sh   # thêm quyền execute cho user
chmod g-w file.txt   # bỏ quyền write cho group
chmod o+r file.txt   # thêm quyền read cho others
chmod a+x file.sh    # thêm quyền execute cho tất cả (a = all)
```

📌 Numeric mode (octal)

`Mỗi quyền` có `giá trị số`:

`r = 4, w = 2, x = 1`

Ví dụ:

```text
7 = rwx

6 = rw-

5 = r-x

4 = r--
```

=> Cấu trúc: `chmod [user][group][others] namefile`

Ví dụ:

```bash
chmod 755 hello.sh   # user = rwx (7), group = r-x (5), others = r-x (5)
chmod 644 hello.c    # user = rw- (6), group = r-- (4), others = r-- (4)
chmod 777 test.sh    # tất cả rwx (nguy hiểm!)
```

#### 4.3. Quyền đặc biệt (advanced)

Ngoài `rwx` cơ bản, còn có các `quyền đặc biệt`:

`suid (set user ID)`: chạy file với quyền của `owner`.

```bash
chmod u+s namefile
```

`sgid (set group ID)`: chạy với quyền của `group owner`.

`sticky bit (cho thư mục)`: chỉ `chủ sở hữu file` mới xóa được `file đó`, kể cả khi thư mục có quyền `write` cho `others`. Thường dùng trong `/tmp`.

#### 4.4. `Liên hệ` với `device driver`

Khi tạo device node:

```bash
sudo mknod /dev/namedevicedriver c số_major số_minor
```

Thường `file device driver này` chỉ `root` mới `đọc/ghi được` nên phải cấp quyền:

```bash
sudo chmod 666 /dev/namedevicedriver
```

→ để `user` bình thường có thể `mở /dev/namedevicedriver` và `giao tiếp` với `driver`.

Tóm lại, có thể chạy lệnh sau:

```bash
ssh nthan@192.168.1.136
cd đường dẫn lưu file vừa scp qua
chmod +x hello_arm64
./hello_arm64
```
