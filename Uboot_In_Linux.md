# U-BOOT - BOOTLOADER TRONG LINUX

## U-Boot là gì?

`U-Boot` (viết tắt của `Universal Boot Loader`) là một phần mềm mã nguồn mở, đóng vai trò là "bộ khởi động" (`Bootloader`) chính cho các hệ thống nhúng nhân Linux.

Hãy hình dung nó giống như `BIOS/UEFI` trên máy tính PC, nhưng mạnh mẽ và linh hoạt hơn rất nhiều. Cụ thể:

- Khi cấp nguồn cho board mạch (như `Raspberry Pi`, `BeagleBone`, hay các board công nghiệp), CPU chưa biết gì cả. `U-Boot` là đoạn code đầu tiên được chạy.
- Nó có nhiệm vụ "đánh thức" các thành phần phần cứng cơ bản (`RAM`, `Clock`, `UART Serial`) để đọc `Kernel Linux` từ bộ nhớ (`thẻ SD`, `eMMC`, hay mạng) và đưa `Kernel` vào `RAM`, sau đó chuyển quyền điều khiển cho Linux chạy.

## Tại sao phải học U-Boot?

Rất nhiều người học Linux trên PC (Ubuntu server) sẽ không bao giờ cần đến nó. Nhưng trong thế giới nhúng, bắt buộc phải học vì 3 lý do chính:

- Để "hồi sinh" hoặc "cài đặt" hệ điều hành: Khi mua một board mới toanh, trong bộ nhớ flash chưa có gì. Phải dùng `U-Boot` (thông qua cổng `Serial`) để tải `Kernel` và hệ thống file xuống. Nếu không có `U-Boot`, board chỉ là "cục gạch".
- Để gỡ lỗi phần cứng (Debug): Khi Linux bị treo hoàn toàn (Kernel Panic) và không in ra log gì, `U-Boot` là "cửa sổ" duy nhất để kiểm tra xem `RAM` có chạy tốt không, `NAND Flash` có bị lỗi không, hay điện áp có ổn không.
- Để tùy biến quy trình khởi động: Trong các sản phẩm thực tế (`Tivi`, `Camera IP`, `Ô tô`,...), yêu cầu khởi động phải cực nhanh (dưới 2 giây). Phải can thiệp vào `U-Boot` để tối ưu, bỏ qua các bước không cần thiết, hoặc nạp `Kernel` qua mạng (TFTP) để test mà không cần ghi xuống Flash mỗi lần.

## Học U-Boot xong thì làm được những gì?

Sau khi học, sẽ làm được những công việc "bàn tay vàng" sau (thường là vị trí Firmware Engineer hoặc BSP Engineer - Kỹ sư hỗ trợ board mạch):

- `Port U-Boot` cho Board mạch mới: Khi thiết kế một bo mạch chủ mới (dùng vi xử lý ARM), phải sửa mã nguồn `U-Boot` để nó nhận diện đúng các chân `GPIO`, `tần số xung nhịp`, `loại RAM` trên bo mạch đó.
- Thêm lệnh mới vào `U-Boot`: Viết thêm các lệnh riêng (ví dụ lệnh `update_firmware` để tự động nâng cấp phần mềm từ `USB`) phục vụ cho dây chuyền sản xuất hàng loạt.
- Viết Script tự động: Tạo các kịch bản trong `U-Boot` để tự động lựa chọn "Khởi động bình thường" hoặc "Chế độ khôi phục khẩn cấp" nếu file hệ thống bị lỗi.
- Kích hoạt `Secure Boot`: Bật chế độ bảo mật, khóa `U-Boot` để chỉ cho chạy đúng `Kernel`, ngăn chặn việc cài phần mềm trái phép.

## Ứng dụng thực tế của U-Boot ngoài đời sống?

Các sản phẩm có `U-Boot` hàng ngày:

- Tivi thông minh (Smart TV) và Android TV Box: Khi cắm USB có file cập nhật firmware vào TV và nhấn nút nguồn, chính `U-Boot` là thứ nhận diện USB đó và chạy quá trình cập nhật.
- Router Wifi gia đình (của các hãng như TP-Link, Asus): `U-Boot` đảm bảo router khởi động lại đúng cách khi cài đặt cấu hình mới.
- Thiết bị IOT và Camera An ninh: `U-Boot` giúp chúng khởi động cực nhanh và có chế độ "Watchdog" (tự động reset nếu bị treo).
- Hệ thống Android trên ô tô (Automotive): Dùng `U-Boot` để khởi động hệ thống giải trí hoặc bảng điều khiển trung tâm.

## 1. Cài đặt các gói cần thiết

```bash
sudo apt-get update

sudo apt-get install build-essential lzop u-boot-tools net-tools bison flex libssl-dev libncurses-dev unzip chrpath xz-utils minicom wget git gcc-arm-linux-gnueabi libgnutls28-dev
```

Giải thích các gói chính:

| Gói | Công dụng |
| --- | --- |
| `build-essential` | Trình biên dịch C/C++ (gcc, make) |
| `bison`, `flex` | Công cụ phân tích cú pháp (dùng trong quá trình build) |
| `libssl-dev` | Thư viện mã hóa (hỗ trợ tính năng bảo mật) |
| `libncurses-dev` | Hỗ trợ hiển thị menu (dùng cho `make menuconfig`) |
| `git` | Tải mã nguồn từ kho lưu trữ |
| `minicom` | Công cụ giao tiếp serial (kết nối với board thật) |

## 2. Thiết lập môi trường thực hành (Môi trường ảo và mã nguồn)

> **Mục tiêu:** Thiết lập "bãi thử nghiệm" an toàn để thực hành U-Boot mà không cần board mạch vật lý, đồng thời tải mã nguồn mới nhất về máy.

### 2.1. Cài đặt trình giả lập QEMU

Thay vì sử dụng board mạch thực tế (có thể gây hỏng phần cứng nếu sai xung nhịp hoặc điện áp), chúng ta sử dụng **QEMU** (Quick Emulator). Đây là một trình giả lập phần cứng mã nguồn mở, cho phép mô phỏng chính xác hoạt động của các vi xử lý ARM ngay trên máy tính Ubuntu.

**Các bước thực hiện:**

#### 1. Cài đặt gói QEMU hỗ trợ kiến trúc ARM

```bash
sudo apt-get install qemu-system-arm qemu-utils -y
```

#### 2. Kiểm tra kết quả cài đặt

```bash
qemu-system-arm --version
```

Kết quả mong đợi: Hiển thị số phiên bản QEMU (ví dụ: `QEMU emulator version 6.2.0`). Nếu có lỗi `"command not found"`, hãy kiểm tra lại kết nối mạng hoặc nguồn APT.

### 2.2. Tải mã nguồn U-Boot chính thức

Việc tải mã nguồn (thay vì file nhị phân có sẵn) là bắt buộc để đảm bảo tùy chỉnh đúng cấu hình cho từng phần cứng. Chúng ta sẽ clone trực tiếp từ kho lưu trữ chính thức của dự án.

**Các bước thực hiện:**

#### 1. Di chuyển về thư mục muốn làm việc và clone mã nguồn

Ví dụ muốn làm việc tại thư mục hiện tại

```bash
cd /home/thanhtan/Documents/Embedded-Linux-Course
```

Sau đó clone mã nguồn `U-Boot`

```bash
git clone https://github.com/u-boot/u-boot.git
```

Folder `u-boot` chứa mã nguồn của `U-Boot` đã được tải về sẽ xuất hiện tại đây

#### 2. Di chuyển vào thư mục mã nguồn vừa tải về

```bash
cd u-boot
```

Kiểm tra trạng thái: Chạy lệnh

```bash
pwd
```

để xác nhận đường dẫn hiện tại là `/home/thanhtan/Documents/Embedded-Linux-Course/u-boot`.

### 2.3. Làm quen với cấu trúc thư mục mã nguồn

Trước khi biên dịch, hãy quan sát sơ bộ cấu trúc thư mục bằng lệnh:

```bash
ls -l
```

Trong output, cần đặc biệt chú ý 3 thư mục quan trọng (sẽ thường xuyên sử dụng trong suốt quá trình học):

| Thư mục | Vai trò / Chức năng cụ thể |
| --- | --- |
| `arch/` | Chứa mã nguồn phụ thuộc vào kiến trúc vi xử lý (`arm`, `x86`, `mips`, `riscv`, ...) |
| `board/` | Chứa mã nguồn và các tập tin cấu hình chuẩn hóa dành riêng cho từng loại board mạch cụ thể |
| `configs/` | Chứa hàng nghìn file cấu hình mẫu (đuôi `_defconfig`). Đây là nơi sẽ chọn cấu hình cho board |

> 📌 Lưu ý quan trọng: Toàn bộ các thao tác tiếp theo (biên dịch, cấu hình) sẽ được thực hiện trong thư mục `/home/thanhtan/Documents/Embedded-Linux-Course/u-boot` để đảm bảo tính nhất quán và dễ dàng quản lý.

## 3. Biên dịch U-Boot lần đầu tiên

> **Mục tiêu:** Thực hiện quy trình biên dịch (build) U-Boot cho một board mạch ảo cụ thể, tạo ra file nhị phân `u-boot.bin` sẵn sàng để chạy trên QEMU.

### 3.1. Giới thiệu về board mục tiêu

Trong suốt khóa học này, sẽ sử dụng board ảo **`vexpress_ca9x4`**. Đây là một board được QEMU hỗ trợ rất tốt, mô phỏng vi xử lý ARM Cortex-A9 với 4 lõi (có thể tham khảo tại: [ARM Versatile Express](https://www.arm.com/products/development-tools/development-boards/versatile-express)).

**Lý do chọn board này:**

- Được hỗ trợ chính thức và ổn định trong `U-Boot`.
- Khởi động nhanh, dễ debug, không cần driver phức tạp.
- Cấu trúc phần cứng đơn giản, phù hợp cho người mới bắt đầu.

### 3.2. Các bước biên dịch

#### 1: Xóa sạch các file biên dịch cũ (nếu có)

Đứng tại

```bash
cd /home/thanhtan/Documents/Embedded-Linux-Course/u-boot
```

Đảm bảo môi trường biên dịch "sạch" trước khi bắt đầu:

```bash
make distclean
```

> 📌 Giải thích: Lệnh này xóa toàn bộ các file .o, .d, và file cấu hình cũ, đưa mã nguồn về trạng thái giống như lúc vừa clone.

#### 2: Chọn cấu hình cho board

```bash
make vexpress_ca9x4_defconfig
```

Sau khi chạy lệnh này, terminal sẽ hiển thị:

```text
#
# configuration written to .config
#
```

Điều này có nghĩa là `U-Boot` đã tạo ra file `.config` chứa toàn bộ thông số kỹ thuật riêng cho board `vexpress_ca9x4` (như địa chỉ `RAM`, `tần số clock`, v.v...).

#### 3: Biên dịch chéo bằng gcc cho kiến trúc arm (Build)

```bash
make CROSS_COMPILE=arm-linux-gnueabi- -j$(nproc)
```

- `-j$(nproc)`: Cho phép biên dịch đa luồng, sử dụng tối đa số nhân CPU để tăng tốc độ.
- Lần đầu biên dịch có thể mất 3-5 phút (tùy cấu hình máy).

Các dòng cuối cùng:

```text
LD      u-boot          # Liên kết (link) tất cả các file .o thành file ELF
OBJCOPY u-boot.srec     # Tạo file S-Record (dùng cho nạp qua serial)
OBJCOPY u-boot-nodtb.bin # Tạo file nhị phân chưa có Device Tree
SYM     u-boot.sym      # Tạo file chứa bảng symbol (dùng để debug)
COPY    u-boot.bin      # ✅ FILE THÀNH PHẨM CHÍNH!

===================== WARNING ======================
CONFIG_OF_EMBED is enabled. This option should only
be used for debugging purposes. Please use
CONFIG_OF_SEPARATE for boards in mainline.
====================================================
  OFCHK   .config
```

**CẢNH BÁO (WARNING) KHÔNG PHẢI LỖI!**

Dòng warning:

> CONFIG_OF_EMBED is enabled. This option should only be used for debugging purposes.

Giải thích:

- `CONFIG_OF_EMBED` có nghĩa là `Device Tree Blob (DTB)` được nhúng vào bên trong file `u-boot.bin`.
- Đây là chế độ `debug`, chỉ dùng để chạy trên `QEMU` hoặc trong quá trình phát triển.
- Đối với board thật (ví dụ Raspberry Pi), sẽ dùng `CONFIG_OF_SEPARATE` (DTB tách riêng).
- Không ảnh hưởng gì đến việc bạn học trên QEMU!

#### 4: Kiểm tra kết quả

Sau khi biên dịch hoàn tất, chạy lệnh:

```bash
ls -lh u-boot*
```

Kết quả mong đợi: Xuất hiện các file quan trọng sau:

| Tên file | Dung lượng (khoảng) | Mô tả |
| --- | --- | --- |
| `u-boot` | ~4-5 MB | File ELF (Executable and Linkable Format) chứa symbol debug, dùng để gỡ lỗi với GDB. |
| `u-boot.bin` | ~500-700 KB | File nhị phân thuần túy (raw binary), dùng để nạp vào bộ nhớ Flash hoặc chạy trên QEMU. |
| `u-boot.srec` | ~700 KB | File định dạng S-Record (nạp qua serial) |
| `u-boot.sym` | ~500 KB | Bảng symbol (dùng cho debug) |
| `u-boot.map` | ~1 MB | Bản đồ bộ nhớ (memory map) liệt kê vị trí của từng hàm và biến trong bộ nhớ. |

> 📌 Lưu ý quan trọng: File `u-boot.bin` là thành phẩm chính! Đây là file mà chúng ta sẽ dùng để chạy trên QEMU ở phần tiếp theo.

### 3.3. Các lỗi thường gặp và cách khắc phục

| Lỗi | Nguyên nhân | Giải pháp |
| --- | --- | --- |
| `arm-linux-gnueabi-gcc: command not found` | Thiếu chuỗi công cụ biên dịch chéo (cross-compiler). | Cài đặt: `sudo apt-get install gcc-arm-linux-gnueabi` |
| `Error: You must have 'libssl-dev' installed` | Thiếu thư viện mã hóa SSL. | Cài đặt: `sudo apt-get install libssl-dev` |
| `*** No rule to make target 'vexpress_ca9x4_defconfig'` | Sai tên cấu hình hoặc đứng sai thư mục. | Kiểm tra: `pwd` phải là `/home/thanhtan/Documents/Embedded-Linux-Course/u-boot` và `ls configs/ \| grep vexpress` để kiểm tra file có tồn tại không. |

## 4. Chạy U-Boot trên QEMU

### 1: Kiểm tra file u-boot (file ELF) đã tồn tại

```bash
ls -lh u-boot
```

Kết quả mong đợi: Hiển thị file khoảng 500KB.

### 2: Chạy U-Boot trên QEMU

```bash
qemu-system-arm -M vexpress-a9 -kernel u-boot -nographic -serial mon:stdio
```

Giải thích các tham số:

| Tham số | Ý nghĩa |
| --- | --- |
| `-M vexpress-a9` | Mô phỏng board ARM Versatile Express với CPU Cortex-A9 |
| `-kernel u-boot` | Nạp file U-Boot vừa biên dịch |
| `-nographic` | Không mở cửa sổ đồ họa (chạy trên terminal) |
| `-serial mon:stdio` | Chuyển cổng serial ra màn hình terminal |

### 3: Kết quả mong đợi

Sau khi chạy lệnh, bạn sẽ thấy màn hình tương tự:

```text
U-Boot 2024.10-rc1 (Aug 25 2024 - 10:00:00 +0700)

DRAM:  1 GiB
WARNING: Caches not enabled
Flash: 128 MiB
MMC:   mmc@1c00000: 0
Loading Environment from Flash... OK
In:    serial
Out:   serial
Err:   serial
Net:   smc911x-0
Hit any key to stop autoboot:  3  2  1  0 
=>
```

Dấu `=>` là prompt của `U-Boot`! Bạn đã thành công và có thể tương tác với bootloader.

### 4: Các lệnh U-Boot cơ bản để thử nghiệm

Tại dấu nhắc `=>`, hãy thử các lệnh sau:

| Lệnh | Tác dụng | Ví dụ |
| --- | --- | --- |
| `help` hoặc `?` | Hiển thị tất cả lệnh có sẵn | `help` |
| `help <lệnh>` | Hiển thị hướng dẫn chi tiết cho lệnh | `help bdinfo` |
| `bdinfo` | Hiển thị thông tin board (RAM, CPU, ...) | `bdinfo` |
| `version` | Hiển thị phiên bản U-Boot và ngày biên dịch | `version` |
| `printenv` | In toàn bộ biến môi trường (environment) | `printenv` |
| `printenv <tên>` | In giá trị của một biến môi trường cụ thể | `printenv bootcmd` |
| `setenv <tên> <giá trị>` | Đặt giá trị cho biến môi trường | `setenv myvar Hello` |
| `saveenv` | Lưu biến môi trường vào bộ nhớ (flash/EEPROM) | `saveenv` |
| `reset` | Khởi động lại board | `reset` |
| `sleep <giây>` | Dừng trong số giây chỉ định | `sleep 5` |
| `echo <chuỗi>` | In chuỗi ra màn hình | `echo "Hello U-Boot"` |
| `run <tên>` | Chạy một script (biến môi trường) | `run bootcmd` |

### 5: Thực hành một số lệnh

Hãy nhập lần lượt các lệnh này:

```bash
=> version
U-Boot 2024.10-rc1 (Aug 25 2024 - 10:00:00 +0700) arm-linux-gnueabi-gcc (Ubuntu 9.4.0-1ubuntu1~20.04) 9.4.0
GNU ld (GNU Binutils for Ubuntu) 2.34

=> bdinfo
arch_number = 0x00000000
boot_params = 0x00000100
DRAM bank   = 0x00000000
-> start    = 0x60000000
-> size     = 0x10000000
eth0name    = smc911x-0
ethaddr     = 52:54:00:12:34:56
current eth = smc911x-0
ip_addr     = <NULL>
baudrate    = 38400 bps
relocaddr   = 0x7ffcf000
reloc off   = 0x5fccf000
Build       = 32-bit
...

=> printenv bootcmd
bootcmd=run distro_bootcmd

=> echo "Hello U-Boot!"
Hello U-Boot!

=> sleep 3
=> # (chờ 3 giây, không có gì hiển thị, sau đó prompt trở lại)
```

### 6: Thoát khỏi QEMU

Để thoát khỏi QEMU, nhấn tổ hợp phím:

```text
Ctrl + A, sau đó nhấn X
```

(Ctrl + A, thả ra, rồi nhấn X)

### 7: Nếu gặp lỗi khi chạy QEMU

| Lỗi | Nguyên nhân | Giải pháp |
| --- | --- | --- |
| `qemu-system-arm: command not found` | Chưa cài QEMU | `sudo apt-get install qemu-system-arm` |
| `qemu-system-arm: -kernel u-boot: No such file or directory` | Sai đường dẫn | Kiểm tra đang đứng trong thư mục `/u-boot` chưa? |
| `Could not open 'u-boot'` | File không tồn tại | Chạy `ls -l u-boot` để kiểm tra |
| Màn hình trắng, không thấy gì | Quên tham số `-nographic` | Thêm `-nographic -serial mon:stdio` |

[Folder nguồn khi thực hành](./u-boot/)
