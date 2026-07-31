# CMake Cơ Bản — Chuyển Từ Makefile Sang CMake

## Vì sao học CMake sau khi đã vững Makefile?

9 bài trước (01–10) đã đi từ biên dịch tay bằng `gcc` cho tới Makefile với biến, automatic variables, pattern rule, `.PHONY`, `VPATH`, `foreach`, và build đa kiến trúc kết hợp QEMU. Đó là nền tảng bắt buộc để **hiểu bản chất** quá trình build. `CMake` không thay thế Make, mà là một lớp ở trên: CMake **không tự biên dịch** — nó đọc file cấu hình `CMakeLists.txt` (viết bằng ngôn ngữ riêng của CMake) rồi **tự sinh ra Makefile** (hoặc file dự án cho Ninja, Visual Studio,...) tương ứng với hệ thống đang chạy.

Lý do dự án thực tế (đặc biệt là các dự án lớn, đa nền tảng, hoặc dùng trong Yocto/embedded Linux) thường chọn CMake thay vì viết tay Makefile:

- Không cần tự viết pattern rule, tự quản lý `VPATH`, tự dò file `.c` bằng `wildcard` — CMake có sẵn cơ chế quản lý nguồn/thư viện gọn hơn.
- Cùng 1 `CMakeLists.txt` có thể sinh ra Makefile trên Linux, project Visual Studio trên Windows, hay dùng với Ninja build (nhanh hơn Make) — mà không cần sửa file cấu hình gốc.
- Có cơ chế tìm thư viện hệ thống có sẵn (`find_package`) tiện lợi hơn nhiều so với tự dò đường dẫn `-I`/`-L` bằng tay.

## Cài đặt

```bash
sudo apt update
sudo apt install cmake
cmake --version
```

## Quy trình build bằng CMake — luôn có 2 bước

Khác với `make` (chạy trực tiếp trong thư mục chứa Makefile), CMake luôn theo quy trình **2 bước**, và khuyến khích **out-of-source build** (không build ngay trong thư mục chứa source, mà tạo 1 thư mục `build/` riêng để chứa toàn bộ file trung gian, không làm bẩn thư mục mã nguồn):

```bash
mkdir build && cd build     # tao thu muc build rieng
cmake ..                    # BUOC 1: doc CMakeLists.txt o thu muc cha, SINH RA Makefile trong build/
make                        # BUOC 2: chay Makefile vua duoc sinh ra (giong het cach dung make da hoc)
```

Muốn build lại từ đầu, chỉ cần xóa cả thư mục `build/` rồi làm lại — không sợ sót file trung gian như khi tự quản lý bằng tay:

```bash
rm -rf build
```

## Ví dụ 1 — Project 1 file, tương đương bài `01_build_gcc_co_ban`

Cấu trúc thư mục:

```text
.
├── CMakeLists.txt
└── main.c
```

Nội dung `CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.10)   # phien ban CMake toi thieu can co
project(HelloProject C)                # ten project, "C" bao cho CMake day la du an ngon ngu C

add_executable(main main.c)            # tao 1 file thuc thi ten "main" tu file nguon "main.c"
```

Build và chạy:

```bash
mkdir build && cd build
cmake ..
make
./main
```

So sánh trực tiếp với Makefile tương đương ở bài 01 (`gcc main.c -o main`): dòng `add_executable(main main.c)` trong CMake đóng đúng vai trò của rule `main: main.c` + lệnh `gcc` trong Makefile, nhưng CMake tự lo phần sinh rule biên dịch/liên kết chi tiết.

## Ví dụ 2 — Project nhiều file, tương đương bài `03_makefile_don_gian`

Cấu trúc thư mục (giữ nguyên cấu trúc `main.c`, `lib.c`, `lib.h` đã dùng ở bài 02–09):

```text
.
├── CMakeLists.txt
├── main.c
├── lib.c
└── lib.h
```

Nội dung `CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.10)
project(MultiFileProject C)

set(CMAKE_C_STANDARD 11)                    # tuong duong -std=c11 khi dung gcc
add_compile_options(-Wall -Wextra)          # tuong duong CFLAGS = -Wall -Wextra o Makefile

add_executable(main main.c lib.c)           # liet ke toan bo file .c can bien dich va lien ket chung
```

Build:

```bash
mkdir build && cd build
cmake ..
make
./main
```

So sánh với Makefile bài `05_bien_trong_makefile`:

| Makefile | CMake tương đương |
| --- | --- |
| `CC = gcc` | (CMake tự dò compiler C có sẵn trên hệ thống, không cần khai báo tay) |
| `CFLAGS = -Wall -Wextra` | `add_compile_options(-Wall -Wextra)` |
| `OBJS = main.o lib.o` rồi link | `add_executable(main main.c lib.c)` — CMake tự lo bước biên dịch từng file `.o` trung gian |
| `TARGET = program` | tên tham số đầu tiên trong `add_executable(...)` |

## Ví dụ 3 — Project có thư mục con `src/`, `inc/` — tương đương bài `08_vpath_cflags`

Cấu trúc thư mục:

```text
.
├── CMakeLists.txt
├── main.c
├── src/
│   └── lib.c
└── inc/
    └── lib.h
```

Nội dung `CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.10)
project(StructuredProject C)

include_directories(inc)                       # tuong duong -Iinc trong CFLAGS o Makefile

add_executable(program main.c src/lib.c)       # khong can VPATH - chi dan duong dan day du toi tung file .c
```

Điểm khác biệt quan trọng so với `VPATH` ở bài 08: CMake **không có cơ chế tự dò file** giống `VPATH` — phải liệt kê **đường dẫn đầy đủ** tới từng file `.c` trong `add_executable(...)`. Muốn tự động thu thập toàn bộ file `.c` trong 1 thư mục (giống `$(wildcard src/*.c)` ở bài 06/09), dùng lệnh `file(GLOB ...)`:

```cmake
file(GLOB SOURCES "src/*.c")     # tuong duong $(wildcard src/*.c)
add_executable(program main.c ${SOURCES})
```

> **Lưu ý:** giống hệt cảnh báo với `$(wildcard ...)` — `file(GLOB ...)` chỉ quét danh sách file **tại thời điểm chạy `cmake`**, nên nếu thêm file `.c` mới vào `src/` sau này, cần chạy lại `cmake ..` (không chỉ `make`) để CMake nhận diện file mới. Nhiều tài liệu CMake chính thống khuyến nghị liệt kê tường minh từng file thay vì dùng `GLOB` trong dự án lớn, chính vì lý do này.

## Bảng đối chiếu nhanh khái niệm Makefile ↔ CMake

| Khái niệm trong Makefile (đã học ở bài 01–10) | Khái niệm tương đương trong CMake |
| --- | --- |
| `CC = gcc` | Tự động dò, hoặc ép bằng `set(CMAKE_C_COMPILER ...)` |
| `CFLAGS` | `add_compile_options(...)` hoặc `target_compile_options(...)` |
| `-I<thư_mục>` | `include_directories(...)` hoặc `target_include_directories(...)` |
| Target file thực thi (`TARGET = program`) | `add_executable(program ...)` |
| Build thư viện tĩnh `.a` (xem tài liệu C, mục 12) | `add_library(ten_thu_vien STATIC ...)` |
| Build thư viện động `.so` | `add_library(ten_thu_vien SHARED ...)` |
| `$(wildcard *.c)` | `file(GLOB ...)` (dùng thận trọng, xem lưu ý trên) |
| `.PHONY: clean` | Không cần khai báo tay — CMake tự sinh sẵn target `clean` (`make clean`) |
| Biên dịch chéo (`arm-linux-gnueabihf-gcc`, xem tài liệu `CROSS_COMPILER_AND_MAKEFILE_AND_RUN_ON_PI.md`) | Dùng **toolchain file** riêng (`-DCMAKE_TOOLCHAIN_FILE=...`), khai báo `CMAKE_C_COMPILER` trỏ tới compiler chéo — nằm ngoài phạm vi cơ bản của bài này |

## Khi nào nên dùng CMake, khi nào Makefile tay là đủ

- Project nhỏ, học tập, hoặc chỉ chạy trên đúng 1 môi trường Linux cố định (như các bài thực hành 01–10 vừa qua): Makefile viết tay hoàn toàn đủ dùng, và **hiểu rõ bản chất hơn** vì không có lớp trừu tượng che đi chi tiết.
- Project lớn, nhiều thư viện phụ thuộc, cần chạy trên nhiều nền tảng, hoặc tích hợp vào toolchain chuẩn hóa của công nghiệp (nhiều dự án open-source C/C++, kể cả một số layer trong hệ sinh thái Yocto/embedded, dùng CMake làm build system con bên trong recipe): CMake giúp quản lý dễ hơn nhiều khi độ phức tạp tăng lên.

## Bài thực hành đề xuất

Lấy lại đúng project ở bài `03_makefile_don_gian.md` (`main.c`, `lib.c`, `lib.h`) — thay vì dùng Makefile viết tay, viết 1 file `CMakeLists.txt` để build cùng project đó, chạy `cmake .. && make` trong thư mục `build/`, và so sánh output nhận được (`mFunction` rồi `Hello`) — kết quả chạy chương trình phải giống hệt như khi build bằng Makefile ở bài 03.
