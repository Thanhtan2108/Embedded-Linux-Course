# LỘ TRÌNH HỌC EMBEDDED LINUX TỪ ZERO ĐẾN FRESHER

Lộ trình được thiết kế gồm **6 Level**, mỗi Level chia thành các giai đoạn cụ thể, có mục tiêu và bài thực hành rõ ràng.

## 🗺️ LỘ TRÌNH CHI TIẾT – EMBEDDED LINUX (TỪ CƠ BẢN ĐẾN FRESHER)

### 📌 Level 0: Nền tảng vững chắc (Linux + C)

Mục tiêu: Thành thạo Linux terminal, lập trình C hệ thống và Makefile chuyên nghiệp.

| Giai đoạn | Nội dung học | Thực hành | Tài liệu tham khảo |
| --- | --- | --- | --- |
| 0.1 | Linux cơ bản nâng cao<br>- Quản lý tiến trình (ps, top, kill)<br>- Quản lý bộ nhớ (free, vmstat)<br>- I/O redirection, pipe, filter (grep, sed, awk)<br>- Environment variables, path | Viết shell script tự động hóa backup, monitor log | [The Linux Command Line (W. Shotts)](./Document/The%20Linux%20Command%20Line%20(W.%20Shotts).pdf) |
| 0.2 | Lập trình C nâng cao<br>- Con trỏ hàm, callback<br>- Cấp phát bộ nhớ (malloc, calloc, mmap)<br>- Xử lý file, thư mục (stat, opendir)<br>- Bitwise operations (quan trọng cho driver) | Viết chương trình đọc file /proc/cpuinfo và parse thông tin | [C Programming: A Modern Approach](./Document/C%20Programming_%20A%20Modern%20Approach.pdf) |
| 0.3 | Công cụ build<br>- Makefile đa target, biến tự động, pattern rules<br>- Giới thiệu CMake (cơ bản) | Chuyển một dự án C nhiều file từ Makefile sang CMake | GNU Make manual, CMake tutorial |
| 0.4 | Thư viện tĩnh & động<br>- Cách tạo .a và .so<br>- Hiểu rõ soname, rpath, ldconfig<br>- Khác biệt khi link | Tạo thư viện tính toán ma trận, xuất bản dưới cả 2 dạng | [Linkers and Loaders (J. Levine)](./Document/Linkers%20and%20Loaders%20by%20John%20R.%20Levine.pdf) |

Kiểm tra Level 0: Có thể viết một chương trình C sử dụng thư viện động do mình tự tạo và biên dịch với Makefile có hỗ trợ debug/release.

### 📌 Level 1: Lập trình hệ thống Linux – nền tảng của mọi driver

Mục tiêu: Hiểu cách user-space tương tác với kernel, chuẩn bị tư duy cho driver.

| Giai đoạn | Nội dung học | Thực hành | Tài liệu tham khảo |
| --- | --- | --- | --- |
| 1.1 | Tiến trình & Thread<br>- fork, exec, wait, zombie<br>- pthread: tạo, join, mutex, cond<br>- Race condition & deadlock | Viết chương trình đa luồng tính tổng ma trận lớn | [Advanced Programming in the UNIX Environment (Stevens)](./Document/Advanced%20Programming%20in%20the%20UNIX%20Environment.pdf) |
| 1.2 | Giao tiếp liên tiến trình (IPC)<br>- Pipe, FIFO<br>- Message queue<br>- Shared memory + semaphore<br>- Signal handling | Xây dựng hệ thống producer-consumer dùng shared memory | [UNIX Network Programming (Stevens) – Vol 2](./Document/ebook%20-%20W.%20Richard%20Stevens%20-%20Unix%20Network%20Programming%20Vol2.pdf) |
| 1.3 | I/O & File system<br>- File descriptor, open/read/write/close<br>- lseek, fcntl, ioctl<br>- poll, select, epoll (I/O multiplexing) | Viết echo server đơn giản bằng epoll | [Linux System Programming (R. Love)](./Document/Linux%20System%20Programming%20(R.%20Love).pdf) |
| 1.4 | Debug user-space<br>- GDB (breakpoint, watch, backtrace)<br>- Valgrind (memory leak)<br>- strace, ltrace | Debug chương trình bị segmentation fault, tìm leak | [GDB documentation](./Document/GDB%20documentation.pdf) |

Kiểm tra Level 1: Xây dựng một ứng dụng chat đơn giản dùng pipe và thread, chạy ổn định.

### 📌 Level 2: Embedded Linux cơ bản – Cross-compile, Boot & Kernel

Mục tiêu: Thành thạo cross-compile và có thể tự build kernel, bootloader.

| Giai đoạn | Nội dung học | Thực hành | Tài liệu tham khảo |
| --- | --- | --- | --- |
| 2.1 | Cross-compile toolchain<br>- Cài toolchain (arm-linux-gnueabihf)<br>- Hiểu về sysroot, rsync<br>- Biên dịch tĩnh và động với sysroot | Cross-compile chương trình C đơn giản, chạy trên RPi | [RPi Linux Kernel documentation](https://www.raspberrypi.com/documentation/computers/linux_kernel.html) |
| 2.2 | Bootloader (U-Boot)<br>- Cấu hình và biên dịch U-Boot<br>- Các lệnh U-Boot (fatload, bootm)<br>- Environment variables | Nạp U-Boot lên RPi (hoặc QEMU) và boot kernel qua tftp | [U-Boot README](./Document/U-Boot%20README.txt), Mastering Embedded Linux |
| 2.3 | Build Linux Kernel<br>- Lấy mã nguồn, config (menuconfig)<br>- Biên dịch zImage, modules, device tree<br>- Cài kernel mới lên RPi | Tự build kernel với tùy chỉnh (bật thêm driver, thêm patch) | [RPi Kernel building guide](https://www.raspberrypi.com/documentation/computers/linux_kernel.html) |
| 2.4 | Device Tree cơ bản<br>- Cấu trúc .dts, .dtsi<br>- Cách thêm node cho GPIO, I2C, SPI<br>- Compile .dtb và boot | Viết một overlay đơn giản để bật LED trên GPIO | [Device Tree for Dummies (presentation)](./Document/petazzoni-device-tree-dummies.pdf) |

Kiểm tra Level 2: Có thể boot RPi bằng kernel do mình build và tự tạo một device tree overlay kích hoạt một UART mới.

### 📌 Level 3: Lập trình Driver – Character Device & Platform

Mục tiêu: Viết driver thực tế, hiểu rõ mô hình driver Linux.

| Giai đoạn | Nội dung học | Thực hành | Tài liệu tham khảo |
| --- | --- | --- | --- |
| 3.1 | Kiến trúc driver Linux<br>- Major/minor numbers, file_operations<br>- Module init/exit, module parameters<br>- Cấp phát vùng nhớ (kmalloc, vmalloc, DMA) | Viết driver "null" (không làm gì) và load/unload | [Linux Device Drivers (LDD3) – chương 1-3](./Document/Linux%20Device%20Drivers%20Third%20Edition.pdf) |
| 3.2 | Character driver hoàn chỉnh<br>- open, release, read, write, ioctl<br>- Truyền dữ liệu giữa user và kernel (copy_from_user)<br>- Sử dụng wait queue cho blocking I/O | Viết driver đọc/ghi vào một vùng nhớ ảo trên kernel (ramdisk) | [LDD3 – chương 3, 6](./Document/Linux%20Device%20Drivers%20Third%20Edition.pdf) |
| 3.3 | Platform driver & Device Tree kết hợp<br>- platform_driver, platform_device<br>- Ánh xạ I/O memory (ioremap, iowrite)<br>- Xử lý ngắt (request_irq, tasklet, workqueue) | Viết driver cho nút nhấn GPIO (xử lý ngắt) và LED (memory-mapped) trên RPi | [LDD3 – chương 9, 10](./Document/Linux%20Device%20Drivers%20Third%20Edition.pdf); [Kernel docs](https://docs.kernel.org/) |
| 3.4 | Sysfs, procfs & debugfs<br>- Tạo file ảo để giao tiếp với user-space<br>- Sử dụng kernel debug (printk, dynamic debug) | Thêm sysfs entries cho driver LED, cho phép điều khiển từ shell | [Essential Linux Device Drivers (S. Venkateswaran)](./Document/Essential%20Linux%20Device%20Drivers%20(S.%20Venkateswaran).pdf) |

Kiểm tra Level 3: Tạo một driver kết hợp: đọc nhiệt độ từ cảm biến (simulate) qua GPIO và xuất ra sysfs, có xử lý ngắt khi có sự kiện.

### 📌 Level 4: Hệ thống Build – Buildroot & Yocto

Mục tiêu: Xây dựng hệ thống nhúng hoàn chỉnh, có thể tùy chỉnh cho sản phẩm.

| Giai đoạn | Nội dung học | Thực hành | Tài liệu tham khảo |
| --- | --- | --- | --- |
| 4.1 | Buildroot<br>- Cấu hình target, toolchain, packages<br>- Thêm ứng dụng user-space vào rootfs<br>- Tạo image bootable (sdcard.img) | Xây dựng hệ thống RPi tối thiểu với Buildroot, thêm ứng dụng web server nhẹ (thttpd) | [Buildroot manual](https://buildroot.org/downloads/manual/manual.html) |
| 4.2 | Yocto Project (OpenEmbedded)<br>- Hiểu layers, recipes, bitbake<br>- Tạo custom layer cho ứng dụng của bạn<br>- Biên dịch và đóng gói driver dưới dạng kernel module | Tạo một recipe để tự động build driver của bạn và đưa vào image | [Yocto Project Reference Manual](https://docs.yoctoproject.org/ref-manual/index.html) |
| 4.3 | Quản lý phiên bản & CI/CD cho embedded<br>- Sử dụng git submodule, repo tool<br>- Tự động build với Jenkins/GitLab CI | Thiết lập pipeline tự động build kernel và rootfs khi có commit mới | Thực hành trên máy cá nhân |

Kiểm tra Level 4: Dùng Yocto xây dựng một image boot được, trong đó có sẵn driver character device mà bạn đã viết ở Level 3, và một ứng dụng user-space tự động chạy khi boot.

### 📌 Level 5: Debugging, Profiling & Tối ưu hóa

Mục tiêu: Có kỹ năng tìm lỗi và tối ưu hệ thống chuyên sâu – đây là điểm khác biệt của fresher giỏi.

| Giai đoạn | Nội dung học | Thực hành | Tài liệu tham khảo |
| --- | --- | --- | --- |
| 5.1 | Debug kernel (KGDB, JTAG)<br>- Cấu hình kernel hỗ trợ KGDB<br>- Debug driver trực tiếp trên target | Sử dụng KGDB qua serial để break và theo dõi biến trong driver | [Kernel documentation on KGDB](https://www.kernel.org/doc/html/next/dev-tools/kgdb.html) |
| 5.2 | Profiling & Tracing<br>- ftrace, perf, eBPF (cơ bản)<br>- Phân tích thời gian thực thi, latency | Đo thời gian phục vụ ngắt của driver, tối ưu | BPF Performance Tools (B. Gregg) |
| 5.3 | Tối ưu bộ nhớ và khởi động<br>- Giảm kích thước kernel, rootfs<br>- Tối ưu initramfs<br>- Phân tích log boot (systemd-analyze) | Đưa thời gian boot của RPi xuống dưới 5 giây | [Embedded Linux Primer (C. Hallinan)](./Document/embedded-linux-primer.pdf) |
| 5.4 | Real-time Linux<br>- PREEMPT_RT patch<br>- Phân tích worst-case latency<br>- Viết driver đáp ứng thời gian thực | Cấu hình kernel RT, viết driver periodic task bằng hrtimer | [kernel.org/doc/html/latest/...](https://www.kernel.org/doc/html/next/core-api/real-time/index.html) |

Kiểm tra Level 5: Có thể profiling một driver đọc ADC và chỉ ra nút thắt cổ chai, đồng thời giảm độ trễ phục vụ ngắt từ vài trăm µs xuống dưới 50 µs.

### 📌 Level 6: Dự án tổng hợp – Từ ý tưởng đến sản phẩm

Mục tiêu: Làm một dự án đủ lớn để đưa vào CV, thể hiện toàn bộ kỹ năng đã học.

| Giai đoạn | Nội dung | Yêu cầu |
| --- | --- | --- |
| 6.1 | Chọn đề tài (ví dụ: Bộ điều khiển nhiệt độ WiFi, máy đo nhịp tim, robot tự hành) | Có giao diện web / app, giao tiếp với cảm biến, có driver tùy chỉnh |
| 6.2 | Thiết kế phân hệ | Chia làm bootloader, kernel driver, user-space daemon, web server |
| 6.3 | Xây dựng hệ thống bằng Yocto | Tạo layer riêng cho toàn bộ dự án |
| 6.4 | Viết tài liệu và test | Test tự động đơn vị, tích hợp, performance test |
| 6.5 | Trình bày và công khai trên GitHub | Code sạch, README, ảnh demo |
