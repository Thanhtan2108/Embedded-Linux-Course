# Level 2.1 — Cross-Compile Toolchain và Sysroot

## Mục tiêu bài học

Nếu đã biết cross-compile 1 chương trình `hello.c` cho ARM32/ARM64 và chạy được bằng QEMU hoặc trên Pi thật ([xem lại](./CROSS_COMPILER_AND_MAKEFILE_AND_RUN_ON_PI.md)). Nhưng đó mới chỉ là phần "chạy được" — bài đó dùng cờ `-static` để né hoàn toàn 1 vấn đề rất lớn mà bài này sẽ mổ xẻ: **toolchain trên máy host lấy header và thư viện của target ở đâu, và điều gì xảy ra khi chương trình cần dùng thư viện bên thứ 3 (không phải chỉ `libc` cơ bản)?**

Học xong bài này bạn sẽ:

- Hiểu rõ 1 toolchain cross-compile thực chất gồm những gì, tên gọi `arm-linux-gnueabihf` nghĩa là gì.
- Hiểu **sysroot** là gì, tại sao gần như mọi dự án embedded Linux thực tế đều cần đến nó chứ không chỉ dùng `-static` mãi được.
- Biết dùng `rsync` để "kéo" sysroot thật từ board Raspberry Pi về máy host.
- Biết cách biên dịch (cả tĩnh lẫn động) có chỉ định sysroot, và biết khi nào chọn cách nào.

---

## 1. Ôn lại: vì sao `-static` "né" được vấn đề sysroot

Nhắc lại ví dụ cũ:

```bash
arm-linux-gnueabihf-gcc -static hello.c -o hello_arm32
```

Chương trình `hello.c` chỉ gọi `printf()` — một hàm cực kỳ cơ bản của `libc`. Khi dùng `-static`, toàn bộ code của `libc` cần thiết được **đóng gói thẳng vào file thực thi**. File `hello_arm32` sinh ra không cần bất kỳ thư viện `.so` nào có sẵn trên Pi nữa — nó tự mang theo tất cả. Đây là lý do bạn `scp` file đó lên Pi và chạy thẳng được mà không lỗi.

Nhưng thực tế, một dự án embedded Linux nghiêm túc gần như luôn rơi vào 1 trong 2 tình huống mà `-static` **không giải quyết được gọn gàng**:

1. **Chương trình cần dùng một thư viện bên thứ 3** đã được cài sẵn trên Pi (ví dụ `libcurl` để gọi HTTP, `libsqlite3`, `wiringPi`, hay thư viện driver riêng của board). Toolchain cross-compile cài qua `apt` (`gcc-arm-linux-gnueabihf`) **không hề biết** những thư viện này tồn tại — nó chỉ có sẵn `libc` cơ bản.

2. **Chương trình cần build động (dynamic)** vì lý do thực tế: giảm dung lượng file, cho phép cập nhật `libc` riêng mà không cần build lại toàn bộ chương trình, hoặc đơn giản là dự án lớn dùng chung nhiều thư viện `.so` (giống hệt lý do đã học ở [bảng so sánh tĩnh/động, `HOC_NGON_NGU_LAP_TRINH_C_TREN_LINUX.md` mục 12](./HOC_NGON_NGU_LAP_TRINH_C_TREN_LINUX.md)) — khi đó file thực thi **phải khớp đúng phiên bản** `glibc`/thư viện với những gì có trên Pi, nếu không sẽ gặp lỗi khi chạy.

Cả 2 vấn đề trên đều được giải quyết bằng **sysroot** — khái niệm trọng tâm của bài này.

---

## 2. Toolchain là gì? Nó thực chất gồm những mảnh nào?

Khi bạn gõ `sudo apt install gcc-arm-linux-gnueabihf`, bạn không chỉ cài "1 chương trình gcc" — bạn đang cài cả một **bộ công cụ (toolchain)** gồm 4 thành phần phối hợp với nhau:

| Thành phần | Vai trò | Ví dụ cụ thể |
| --- | --- | --- |
| **Compiler** (trình biên dịch) | Dịch mã nguồn C/C++ sang assembly/mã máy của kiến trúc đích | `arm-linux-gnueabihf-gcc` |
| **Binutils** | Tập hợp công cụ xử lý file object/thực thi: assembler, linker, và các tiện ích kiểm tra | `arm-linux-gnueabihf-as` (assembler), `arm-linux-gnueabihf-ld` (linker), `arm-linux-gnueabihf-objdump`, `arm-linux-gnueabihf-readelf` |
| **C Library** (thư viện chuẩn C) | Cung cấp các hàm chuẩn (`printf`, `malloc`,...) đã được biên dịch sẵn cho kiến trúc đích | `glibc` (phổ biến nhất trên Raspberry Pi OS/Ubuntu), hoặc nhẹ hơn có `musl`, `uClibc` (hay gặp trong Yocto/Buildroot) |
| **Kernel headers** | Các file `.h` định nghĩa giao diện giữa user-space và kernel (system call, cấu trúc dữ liệu dùng chung) | Header trích từ mã nguồn kernel Linux, cần khớp (hoặc tương thích) với version kernel chạy trên target |

> Đây chính là lý do bạn thấy rất nhiều lệnh khác nhau đều có tiền tố `arm-linux-gnueabihf-` (`-gcc`, `-ld`, `-objdump`, `-readelf`,...) — tất cả đều thuộc về **cùng 1 bộ toolchain**, chỉ khác công cụ con bên trong. Bạn đã dùng `file` và `readelf` ở Level 0/1 để kiểm tra kiến trúc ELF — đó chính là 1 phần của binutils, dùng bản của host cũng đọc được vì chỉ là đọc thông tin, không cần "hiểu" theo kiến trúc ARM để chạy.

Bạn đã cài toolchain này rồi (`arm-linux-gnueabihf-gcc`, `aarch64-linux-gnu-gcc`) — bài này không cài lại, mà đi sâu vào cách nó **tìm thư viện/header** khi biên dịch cho những chương trình phức tạp hơn `hello.c`.

---

## 3. Cách đặt tên toolchain: Target Triplet

Cái tên `arm-linux-gnueabihf` nhìn rối, nhưng thực chất là 1 chuỗi có cấu trúc rõ ràng, gọi là **target triplet** (dù thường có 4 phần, tên gọi "triplet" là quy ước lịch sử):

```text
arm  -  linux  -  gnueabihf
 │        │           │
 │        │           └── ABI (Application Binary Interface): quy ước gọi hàm, truyền tham số...
 │        └── Hệ điều hành đích (kernel)
 └── Kiến trúc CPU đích
```

Bóc tách từng phần với ví dụ thực tế bạn đã dùng:

| Phần | Ý nghĩa | Ví dụ bạn đã gặp |
| --- | --- | --- |
| **Architecture** | Kiến trúc tập lệnh CPU đích | `arm` (32-bit), `aarch64` (64-bit ARM), `x86_64`, `riscv64` |
| **Vendor** (thường ẩn/bỏ qua) | Nhà cung cấp toolchain — phần này thường không xuất hiện tường minh trên Linux (khác Windows/macOS hay có `-w64-`, `-apple-`) | `arm-linux-...` bỏ qua phần vendor |
| **OS** | Hệ điều hành đích | `linux` |
| **ABI** | Cách chương trình gọi hàm hệ thống, định dạng số thực dấu phẩy động,... | `gnueabihf` = GNU EABI **Hard-Float** (dùng FPU phần cứng để tính số thực — nhanh hơn); `gnueabi` (không có "hf") = **Soft-Float** (giả lập số thực bằng phần mềm — chậm hơn, chỉ dùng cho CPU đời cũ không có FPU) |

Vì sao điều này quan trọng: nếu bạn dùng nhầm `arm-linux-gnueabi-gcc` (thiếu "hf") để build cho Raspberry Pi 3B+ (có FPU phần cứng, chạy Raspberry Pi OS bản hard-float mặc định), chương trình vẫn có thể build ra nhưng **không tương thích ABI** với hệ thống thư viện trên Pi — dẫn tới lỗi khi chạy. Luôn kiểm tra đúng biến thể toolchain khớp với hệ điều hành thực tế trên board.

Kiểm tra nhanh 1 toolchain đã cài build cho kiến trúc/ABI nào:

```bash
arm-linux-gnueabihf-gcc -dumpmachine
# Ket qua: arm-linux-gnueabihf
```

---

## 4. Các cách để có được 1 toolchain

Bạn đã dùng cách đơn giản nhất (mục 4.1). Phần này giới thiệu thêm các cách khác để bạn biết chúng tồn tại và khi nào cần tới, dù ở giai đoạn học tập hiện tại cách 4.1 vẫn là đủ dùng.

### 4.1. Cài qua `apt` — cách bạn đã dùng, nhanh nhất để bắt đầu

```bash
sudo apt install gcc-arm-linux-gnueabihf gcc-aarch64-linux-gnu
```

- **Ưu điểm:** cực nhanh, không cần tự build, đủ dùng để học và làm chương trình cơ bản.
- **Nhược điểm:** phiên bản `gcc`/`glibc` đi kèm là phiên bản mà Ubuntu chọn sẵn — **có thể không khớp chính xác** với phiên bản `glibc` đang chạy thật trên Raspberry Pi OS của bạn (đặc biệt nếu Pi cài hệ điều hành khác đời với máy Ubuntu bạn đang dùng). Đây chính là nguồn gốc của nhu cầu dùng sysroot lấy trực tiếp từ Pi (mục 6).

### 4.2. Toolchain build sẵn từ bên thứ 3 (ví dụ ARM GNU Toolchain, Linaro)

ARM chính thức phát hành sẵn các toolchain đã build tối ưu, tải về và giải nén là dùng được ngay, không qua `apt`. Cách này cho phép bạn **chọn đúng phiên bản** `gcc`/`glibc` mong muốn, độc lập với phiên bản mà Ubuntu của bạn đang có sẵn trên kho `apt`.

```bash
# Vi du minh hoa quy trinh (khong phai lenh co dinh, phien ban thay doi theo thoi gian):
wget <link_toolchain_tar.xz_tu_trang_chinh_thuc>
tar -xf arm-gnu-toolchain-*-x86_64-arm-none-linux-gnueabihf.tar.xz
export PATH=$PATH:$(pwd)/arm-gnu-toolchain-*/bin
```

> Lưu ý đặt tên: các toolchain dạng "*-none-linux-gnueabihf" (có chữ `none` thay cho phần vendor) vẫn là cùng khái niệm target triplet ở mục 3, chỉ là quy ước đặt tên khác nhau giữa các nhà cung cấp toolchain.

### 4.3. Tự build toolchain bằng `crosstool-NG` (chỉ giới thiệu, chưa cần thực hành)

`crosstool-NG` là công cụ cho phép bạn **tự build 1 toolchain từ đầu**, tùy chỉnh chính xác phiên bản `gcc`, `glibc`/`musl`, kernel headers muốn dùng. Đây là cách chuyên nghiệp nhất nhưng cũng tốn thời gian nhất (build toolchain có thể mất hàng chục phút tới vài giờ). Ở giai đoạn học hiện tại, bạn **chưa cần** dùng tới `crosstool-NG` — nhắc tên ở đây để bạn nhận ra khi đọc tài liệu chuyên sâu sau này (Mastering Embedded Linux Programming), và để phân biệt rõ với cách 4.1/4.2.

### 4.4. Toolchain đi kèm SDK sinh ra từ Yocto (`populate_sdk`)

Đây là điểm rất đáng chú ý cho bạn vì bạn đã có nền tảng Yocto/Raspberry Pi từ trước: khi build 1 image bằng Yocto, có thể build thêm 1 lệnh riêng để sinh ra **1 bộ SDK cài đặt** chứa sẵn toolchain **đã khớp chính xác 100%** với phiên bản `glibc`, kernel headers, và mọi thư viện có trong chính image đó — không cần lo lệch phiên bản như cách 4.1/4.2. Đây là lý do trong quy trình phát triển thực tế với Yocto, người ta thường build và cài SDK này để cross-compile ứng dụng cho đúng target, thay vì tự cài toolchain rời. Chi tiết cách build SDK này sẽ hợp lý hơn khi bạn quay lại làm việc trực tiếp với Yocto ở giai đoạn sau — ở đây chỉ cần nắm khái niệm để hiểu vì sao SDK Yocto "tự mang theo sysroot đúng chuẩn", liên hệ trực tiếp tới khái niệm sắp học ở mục 5.

### Bảng so sánh nhanh 4 cách

| Cách | Tốc độ có toolchain | Độ khớp với target | Khi nào dùng |
| --- | --- | --- | --- |
| `apt` | Nhanh nhất | Thấp — có thể lệch phiên bản `glibc` | Học tập, chương trình đơn giản, không dùng thư viện ngoài phức tạp |
| Toolchain bên thứ 3 (Linaro/ARM) | Nhanh (chỉ cần tải) | Trung bình — chọn được phiên bản nhưng vẫn cần tự lo sysroot riêng | Cần phiên bản `gcc` cụ thể mà `apt` không có |
| `crosstool-NG` | Chậm (tự build) | Cao — tùy chỉnh chính xác theo ý muốn | Dự án chuyên sâu, cần kiểm soát toàn bộ thành phần toolchain |
| SDK từ Yocto (`populate_sdk`) | Trung bình (cần build image Yocto trước) | **Cao nhất** — khớp tuyệt đối với target thật | Dự án dùng Yocto làm hệ thống build chính thức |

---

## 5. Sysroot là gì và vì sao gần như bắt buộc phải có

### 5.1. Định nghĩa

**Sysroot** (system root) là **một bản sao thu nhỏ của hệ thống file trên target**, được đặt ở đâu đó trên máy host, chứa đúng những gì compiler cần để biên dịch: thư mục header (`/usr/include`) và thư mục thư viện (`/lib`, `/usr/lib`) **của target**, không phải của máy host.

Hình dung đơn giản: khi bạn gõ `arm-linux-gnueabihf-gcc main.c -lcurl -o main`, trình biên dịch/linker cần trả lời 2 câu hỏi:

1. File `curl.h` bạn `#include` nằm ở đâu? (cần lúc biên dịch — compile time)
2. File `libcurl.so`/`libcurl.a` bạn `-lcurl` nằm ở đâu, và nó được build cho kiến trúc ARM hay x86_64? (cần lúc liên kết — link time)

Trên máy host (Ubuntu x86_64), nếu bạn từng `apt install libcurl4-openssl-dev` để code C bình thường trên máy host, thư viện đó nằm ở `/usr/include`, `/usr/lib/x86_64-linux-gnu/` — **hoàn toàn là bản dành cho x86_64**, không dùng được để link vào chương trình ARM. Trình biên dịch **cross** cần một bộ header/thư viện khác — bản dành riêng cho ARM — và đó chính là nội dung của **sysroot**.

### 5.2. Vấn đề cụ thể nếu KHÔNG có sysroot đúng

| Tình huống | Hậu quả nếu thiếu sysroot đúng |
| --- | --- |
| Chương trình `#include <curl/curl.h>` nhưng thư viện đó chỉ được cài trên Pi, không có trong toolchain | Lỗi ngay lúc biên dịch: `curl/curl.h: No such file or directory` |
| Build động (không dùng `-static`), linker tìm `libcurl.so` để link | Lỗi lúc link: `cannot find -lcurl`, hoặc tệ hơn — nếu máy host tình cờ có sẵn 1 bản `libcurl` nào đó cho x86_64, có thể link nhầm sai kiến trúc |
| Build động thành công (do dùng đúng sysroot lúc build) nhưng `glibc` trong sysroot **mới hơn** `glibc` thực tế trên Pi | Chương trình chạy trên Pi báo lỗi runtime dạng `version GLIBC_2.34' not found` — biên dịch trót lọt nhưng **không chạy được trên target thật** |

Dòng cuối cùng trong bảng là lỗi rất hay gặp và khó hiểu với người mới: build không báo lỗi gì, nhưng đưa lên Pi chạy thì báo thiếu symbol version. Nguyên nhân gốc rễ luôn là: **sysroot dùng lúc build không khớp với hệ thống thật đang chạy trên target.**

### 5.3. Cấu trúc thư mục 1 sysroot điển hình

```text
sysroot/
├── lib/                  # cac thu vien dung chung co ban, vd libc.so, ld-linux.so (dynamic linker)
├── usr/
│   ├── include/          # header cua libc VA cua moi thu vien ben thu 3 da cai tren target
│   │   ├── stdio.h
│   │   └── curl/
│   │       └── curl.h
│   └── lib/               # file .so / .a cua libc va cac thu vien ben thu 3
│       ├── libc.so.6
│       └── libcurl.so.4
```

Cấu trúc này gần như là bản sao chính xác của các thư mục tương ứng trên Raspberry Pi thật (`/lib`, `/usr/include`, `/usr/lib`) — chỉ khác là nó nằm trên máy host để compiler dùng offline, không cần SSH vào Pi mỗi lần build.

> **Liên hệ quan trọng:** mỗi toolchain cài qua `apt` (mục 4.1) **đã có sẵn 1 sysroot tối thiểu** đi kèm (thường nằm ở đâu đó dạng `/usr/arm-linux-gnueabihf/`), đủ để build chương trình chỉ dùng `libc` cơ bản — đó là lý do `hello.c` ở Level 0/1 build được luôn mà bạn không hề phải khai báo sysroot nào cả. Vấn đề chỉ phát sinh khi chương trình cần **vượt ra ngoài** phạm vi thư viện có sẵn trong sysroot mặc định đó.

---

## 6. Lấy sysroot thật từ Raspberry Pi bằng `rsync`

Cách đáng tin cậy nhất để có 1 sysroot **khớp chính xác 100%** với Pi thật (giải quyết đúng vấn đề ở dòng cuối bảng mục 5.2) là **đồng bộ trực tiếp** các thư mục hệ thống từ Pi về máy host, dùng `rsync`.

### 6.1. `rsync` là gì, khác gì `scp`/`cp`

Bạn đã dùng `scp`/`rsync` để chép 1 file thực thi lên Pi (Level 0/1). `rsync` (remote sync) mạnh hơn `scp` ở điểm mấu chốt cho việc này: nó **chỉ truyền phần dữ liệu đã thay đổi**, so sánh dựa trên nội dung/thời gian sửa đổi file, thay vì chép lại toàn bộ mỗi lần — cực kỳ quan trọng khi đồng bộ cả 1 thư mục `/usr/lib` có thể nặng hàng trăm MB, và bạn sẽ cần đồng bộ lại nhiều lần trong suốt quá trình phát triển (mỗi khi cài thêm thư viện mới trên Pi).

### 6.2. Cú pháp cơ bản

```bash
rsync [tùy_chọn] nguồn đích
```

Các cờ quan trọng nhất cần nhớ:

| Cờ | Ý nghĩa |
| --- | --- |
| `-a` (archive) | Giữ nguyên toàn bộ thuộc tính file (quyền, symlink, thời gian sửa đổi...), đồng thời tự động đệ quy vào thư mục con — gần như luôn dùng cờ này khi đồng bộ cả thư mục |
| `-v` (verbose) | In chi tiết những gì đang được truyền, để theo dõi tiến trình |
| `-z` (compress) | Nén dữ liệu trong lúc truyền qua mạng — giúp nhanh hơn với kết nối chậm |
| `-e ssh` | Chỉ định dùng SSH làm kênh truyền (thường là mặc định nếu địa chỉ có dạng `user@host:`) |
| `--delete` | Xóa ở đích những file không còn tồn tại ở nguồn — dùng khi muốn đích **phản ánh chính xác** trạng thái nguồn hiện tại, cẩn thận vì có thể xóa nhầm nếu gõ sai đường dẫn |
| `-L` (copy symlink thành file thật) | Quan trọng với sysroot: hệ thống thư viện Linux có rất nhiều symlink (ví dụ `libc.so -> libc.so.6`) — nếu không copy đúng, sysroot có thể bị link "treo" (link tới đường dẫn không tồn tại trên host) |

### 6.3. Lệnh đồng bộ sysroot thực tế từ Pi về host

Giả sử Pi có IP `192.168.1.136`, user `nthan` (giống ví dụ đã dùng ở `CROSS_COMPILER_AND_MAKEFILE_AND_RUN_ON_PI.md`):

```bash
mkdir -p ~/rpi-sysroot

rsync -avz --rsync-path="sudo rsync" \
      nthan@192.168.1.136:/lib \
      nthan@192.168.1.136:/usr/include \
      nthan@192.168.1.136:/usr/lib \
      ~/rpi-sysroot/
```

Giải thích các phần đáng chú ý:

- `--rsync-path="sudo rsync"`: nhiều file hệ thống trên Pi (đặc biệt trong `/usr/lib`) chỉ đọc được với quyền `root`. Cờ này báo cho `rsync` biết: khi chạy `rsync` **ở phía Pi** (server), hãy chạy nó thông qua `sudo` để có đủ quyền đọc mọi file cần thiết.
- Liệt kê 3 đường dẫn nguồn (`/lib`, `/usr/include`, `/usr/lib`) trong 1 lệnh — `rsync` sẽ đồng bộ lần lượt cả 3 vào cùng thư mục đích `~/rpi-sysroot/`, tự tạo lại đúng cấu trúc thư mục con tương ứng.
- Vì mỗi khi cài thêm thư viện mới trên Pi (ví dụ `sudo apt install libcurl4-openssl-dev` **ngay trên Pi**), bạn cần chạy lại đúng lệnh `rsync` này để cập nhật sysroot trên host — nhờ cơ chế đồng bộ thông minh của `rsync`, lần chạy lại này sẽ rất nhanh vì chỉ truyền phần khác biệt.

> **Thứ tự làm việc chuẩn khi cần 1 thư viện mới:** (1) cài thư viện đó **trên Pi thật** trước (`sudo apt install libcurl4-openssl-dev` chạy trên Pi) → (2) chạy lại lệnh `rsync` ở trên từ máy host để kéo header/thư viện mới đó về sysroot → (3) lúc này mới cross-compile trên host được, vì sysroot đã có đủ `curl.h` và `libcurl.so`.

---

## 7. Dùng sysroot khi biên dịch: cờ `--sysroot`

Sau khi có sysroot ở `~/rpi-sysroot`, báo cho compiler biết dùng sysroot này thay vì sysroot mặc định đi kèm toolchain, bằng cờ `--sysroot`:

```bash
arm-linux-gnueabihf-gcc --sysroot=$HOME/rpi-sysroot \
    main.c -o main -lcurl
```

Điều gì xảy ra bên trong khi có `--sysroot`:

- Khi gặp `#include <curl/curl.h>`, thay vì tìm trong đường dẫn header mặc định của toolchain, `gcc` sẽ tìm trong `$HOME/rpi-sysroot/usr/include/curl/curl.h`.
- Khi gặp `-lcurl`, linker sẽ tìm `libcurl.so`/`libcurl.a` bên trong `$HOME/rpi-sysroot/usr/lib/` (và `$HOME/rpi-sysroot/lib/`) thay vì tìm trên hệ thống host.
- Vì sysroot này chính là bản sao chép trực tiếp từ Pi thật, file `libcurl.so` được link vào lúc build sẽ **khớp đúng phiên bản** với file thực sự nằm trên Pi lúc chạy — giải quyết triệt để vấn đề "build được nhưng chạy lỗi thiếu GLIBC version" đã nêu ở mục 5.2.

Có thể gộp `CFLAGS`/`LDFLAGS` này vào biến Makefile đã học (Level 0), ví dụ:

```makefile
SYSROOT = $(HOME)/rpi-sysroot
CC = arm-linux-gnueabihf-gcc
CFLAGS = --sysroot=$(SYSROOT)
LDFLAGS = --sysroot=$(SYSROOT)

main: main.c
	$(CC) $(CFLAGS) main.c -o main -lcurl $(LDFLAGS)
```

---

## 8. Biên dịch tĩnh và biên dịch động với sysroot — khi nào chọn cách nào

| Tiêu chí | Biên dịch tĩnh (`-static`) | Biên dịch động + `--sysroot` |
| --- | --- | --- |
| Có cần sysroot khớp chính xác `glibc` runtime trên target không? | Không — mọi thứ đã đóng gói sẵn trong file thực thi, chạy độc lập | **Có, bắt buộc** — nếu không khớp sẽ lỗi `GLIBC_x.xx not found` khi chạy trên target |
| Có cần sysroot để lấy **header** thư viện bên thứ 3 không (dù build tĩnh hay động)? | **Có** — vẫn cần `.h` lúc biên dịch dù link tĩnh hay động | Có |
| Kích thước file thực thi | Lớn hơn (mang theo toàn bộ thư viện cần dùng) | Nhỏ hơn (chỉ chứa code riêng của chương trình) |
| Dễ triển khai (chỉ cần copy 1 file) | Rất dễ — copy 1 file duy nhất lên target là chạy được | Cần đảm bảo target đã có sẵn đúng bản `.so` cần thiết (thường có sẵn nếu cùng hệ điều hành với sysroot lấy từ chính target đó) |
| Phù hợp khi | Chương trình độc lập, ít phụ thuộc, ưu tiên đơn giản khi triển khai (đúng tinh thần bài Level 0/1 trước đây) | Dự án lớn, nhiều chương trình dùng chung thư viện, hoặc thư viện quá lớn nếu tĩnh hóa (ví dụ OpenCV) |

> Nhận xét quan trọng cần khắc sâu: **kể cả khi build tĩnh**, bạn vẫn cần sysroot nếu chương trình dùng thư viện bên thứ 3 — vì lúc biên dịch (compile time) vẫn cần đọc được file header `.h` để trình biên dịch hiểu API của thư viện đó, bất kể sau này link tĩnh hay động. Sysroot không chỉ phục vụ riêng cho build động — nó phục vụ cho **cả biên dịch lẫn liên kết**, còn lựa chọn tĩnh/động chỉ ảnh hưởng tới **giai đoạn liên kết**.

---

## 9. Ví dụ thực hành đầy đủ: cross-compile chương trình dùng `libcurl`, chạy trên Pi

Giả định bạn có Pi thật, đã SSH được (xem lại `CAC_LENH_TERMINAL_CO_BAN_TREN_LINUX.md`).

**Bước 1 — Cài thư viện trên Pi (không phải trên host):**

```bash
ssh nthan@192.168.1.136
sudo apt update
sudo apt install libcurl4-openssl-dev
exit
```

**Bước 2 — Đồng bộ sysroot từ Pi về host (mục 6.3):**

```bash
rsync -avz --rsync-path="sudo rsync" \
      nthan@192.168.1.136:/lib \
      nthan@192.168.1.136:/usr/include \
      nthan@192.168.1.136:/usr/lib \
      ~/rpi-sysroot/
```

**Bước 3 — Viết chương trình test đơn giản dùng `libcurl` (`test_curl.c`):**

```c
#include <stdio.h>
#include <curl/curl.h>

int main(void) {
    CURL *curl = curl_easy_init();
    if (curl) {
        printf("libcurl da duoc khoi tao thanh cong! Phien ban: %s\n", curl_version());
        curl_easy_cleanup(curl);
    }
    return 0;
}
```

**Bước 4 — Cross-compile có chỉ định sysroot, build động:**

```bash
arm-linux-gnueabihf-gcc --sysroot=$HOME/rpi-sysroot \
    test_curl.c -o test_curl -lcurl
```

**Bước 5 — Kiểm tra file thực thi (ôn lại `file`, `readelf` từ Level 0/1):**

```bash
file test_curl
# Ket qua: ELF 32-bit LSB executable, ARM, ..., dynamically linked, ...
```

**Bước 6 — Chép lên Pi và chạy thử:**

```bash
scp test_curl nthan@192.168.1.136:~/
ssh nthan@192.168.1.136 "chmod +x test_curl && ./test_curl"
```

Vì `libcurl.so` chắc chắn đã có sẵn trên Pi (bạn vừa cài ở Bước 1, và chính là nguồn gốc của sysroot dùng để build), chương trình chạy được ngay mà không gặp lỗi thiếu thư viện.

---

## 10. `rsync` còn dùng để deploy chương trình lên target — liên hệ lại

Ở Level 0/1, bạn dùng `scp` hoặc `rsync` để chép 1 file thực thi đơn lẻ lên Pi. Khi dự án phát triển tới mức có **nhiều file** (chương trình, file cấu hình, thư viện `.so` tự build riêng đi kèm), `rsync` phát huy đúng thế mạnh đã học ở mục 6.1: mỗi lần deploy lại chỉ cần đồng bộ phần thay đổi, thay vì `scp` lại toàn bộ:

```bash
rsync -avz --delete ./output/ nthan@192.168.1.136:/home/nthan/myapp/
```

- `--delete` ở đây hợp lý vì bạn muốn thư mục `myapp` trên Pi **phản ánh đúng** những gì bạn vừa build ra ở `./output/`, không giữ lại file cũ đã không còn dùng nữa.

---

## 11. Các lỗi thường gặp khi làm việc với sysroot và cách nhận diện

| Thông báo lỗi | Nguyên nhân thường gặp | Hướng xử lý |
| --- | --- | --- |
| `fatal error: curl/curl.h: No such file or directory` | Chưa dùng `--sysroot`, hoặc sysroot chưa có header đó (quên cài trên Pi trước khi rsync) | Kiểm tra `--sysroot` đã trỏ đúng đường dẫn; cài thư viện trên Pi rồi `rsync` lại |
| `cannot find -lcurl` | Thiếu file `.so`/`.a` trong sysroot, hoặc `-lcurl` bị đặt sai vị trí trong lệnh biên dịch (thứ tự tham số `-l` với GCC/linker có ý nghĩa, nên đặt sau các file nguồn) | Kiểm tra `ls $SYSROOT/usr/lib/libcurl*`; sắp lại thứ tự tham số biên dịch |
| Build thành công nhưng chạy trên Pi báo `version GLIBC_2.34' not found` | Sysroot dùng lúc build không khớp (mới hơn) `glibc` thật trên Pi — thường xảy ra khi dùng toolchain từ `apt`/bên thứ 3 (mục 4.1/4.2) thay vì sysroot lấy trực tiếp từ Pi | Dùng đúng sysroot lấy từ chính Pi bằng `rsync` (mục 6), hoặc cân nhắc build tĩnh cho riêng thư viện gây xung đột |
| File chạy trên Pi báo `cannot open shared object file: No such file or directory` | Build động thành công nhưng Pi thực tế **chưa cài** thư viện đó (ví dụ bạn build trên máy khác có sẵn sysroot nhưng quên cài lên đúng Pi đang chạy thử) | Cài thư viện tương ứng trên Pi (`apt install`), hoặc chuyển sang build tĩnh nếu muốn độc lập hoàn toàn |

---

## 12. Bài thực hành đề xuất

1. Thực hiện đúng quy trình ở mục 9 (cài `libcurl` trên Pi → `rsync` sysroot → cross-compile → chạy thử) — đây là bài bắt buộc để cảm nhận toàn bộ vòng đời sysroot.

2. Thử **cố tình** bỏ cờ `--sysroot` ở Bước 4, quan sát thông báo lỗi chính xác là gì, đối chiếu lại với bảng lỗi ở mục 11 để hiểu rõ ý nghĩa từng thông báo thay vì chỉ nhớ cách sửa.

3. Thử build lại chương trình `test_curl.c` bằng `-static` (không dùng `--sysroot` cho phần link, nhưng **vẫn cần** `-I` trỏ tới header `curl.h` trong sysroot để biên dịch), so sánh kích thước file thực thi tĩnh vs động bằng `ls -lh`, kiểm chứng lại bảng so sánh ở mục 8 bằng số liệu thật.

4. Dùng `arm-linux-gnueabihf-gcc -dumpmachine` và thử thêm `-print-sysroot` (nếu toolchain hỗ trợ) để tự tìm ra đường dẫn sysroot **mặc định** đi kèm toolchain cài từ `apt` — so sánh cấu trúc thư mục của nó với sysroot bạn vừa tự `rsync` từ Pi, để thấy rõ sự khác biệt giữa "sysroot tối thiểu có sẵn" và "sysroot đầy đủ lấy từ target thật".
