# QUÁ TRÌNH HỌC EMBEDDED LINUX

## Lộ trình học

Xem tổng quan lộ trình học để hình dung được bức tranh toàn cảnh

[Xem tại đây](./LO_TRINH_HOC_EMBEDDED_LINUX_TU_SO_0.md)

## Để rõ ràng lộ trình, hãy follow theo sau

## 1. Cài đặt Linux

Đa phần sử dụng máy ảo `VMware` hoặc `VirtuaBox` để cài đặt linux làm máy ảo. Nhưng để khai phá toàn bộ hiệu năng phần cứng nên cài dual boot với HDH đang dùng

[Cài dual boot Ubuntu với Windows](./DUAL_BOOT_UBUNTU_VOI_WINDOWS.md)

Cài bộ gõ tiếng việt trên Ubuntu

[Cài bộ gõ Tiếng Việt](./CAI_BO_GO_TIENG_VIET_TREN_UBUNTU.md)

Khi dual boot, có 1 vấn đề gặp phải là việc đồng bộ thời gian giữa 2 HDH.

[Xem cách khắc phục](./DONG_BO_THOI_GIAN_GIUA_UBUNTU_DUAL_BOOT_WINDOWS.md)

Thiết lập 1 số cài đặt ban đầu

[Xem tại đây](./THIET-LAP-BAN-DAU-CHO-UBUNTU.md)

Tìm hiểu về HDH Linux

[Xem tại đây](./TIM-HIEU-HDH-LINUX.md)

## 2. Học thệ thống file trên linux

Cần hiểu rõ về tổ chức hệ thống file system trên linux trước khi đi sử dụng HDH linux

[Xem tại đây](./FILE_SYSTEM_LINUX.md)

## 3. Làm quen và sử dụng terminal trên Linux

Làm việc trên Linux thì việc sử dụng terminal gần như là điều bắt buộc. Do đó cần phải học cách sử dụng nó, Không cần quá cao siêu, chỉ đủ dùng để làm các tác vụ cơ bản là đã đủ đáp ứng phần lớn công việc.

[Học các lệnh terminal cơ bản tại đây](./CAC_LENH_TERMINAL_CO_BAN_TREN_LINUX.md)

[Tra cứu thêm các lệnh khác tại đây](./CHEAT_SHEET_COMMAND_LINUX.md)

## 4. Nghôn ngữ lập trình Bash Shell

Trên Linux, Bash Shell là 1 ngôn ngữ phổ biến và thường dùng nhất. Do đó cần học và sử dụng quen ngôn ngữ này là điều nên làm

[Học ngôn ngữ lập trình Bash Shell tại đây](./HOC_NGON_NGU_LAP_TRINH_SHELL_BASH.md)

## 5. Học ngôn ngữ lập trình C trên Linux

Làm việc với Embedded thì C là ngôn ngữ bắt buộc phải biết.

Điều kiện là phải học lập trình C cơ bản trên máy tính thông thường trước.

[Học ngôn ngữ lập trình C cơ bản tại đây](./C/Theory/README.md)

Sau đó học đến lập trình C trong Embedded để nắm thêm 1 số khái niệm và kiến thức

[Học C Embedded tại đây](./C_Embedded/Theory/)

Sau khi nắm 2 nền tảng trên thì học lập trình C cơ bản trên Linux

[Học lập trình C cơ bản trên Linux tại đây](./HOC_NGON_NGU_LAP_TRINH_C_TREN_LINUX.md)

## 6. Học Makefile và CMake

Ở giai đoạn 5 đã được gặp Makefile, để hiểu rõ hơn về Makefile cần học kỹ hơn. Sau đó học CMake cơ bản

[Học Makefile tại đây](./MakeFile_CMake/README.md)

## Học về các toolchain `Cross-compile`

Đây là công cụ quan trọng để chuẩn bị cho việc biên dịch chéo. Biên dịch 1 chương trình từ máy host sang máy target

Trước khi bắt đầu học cần [Xem khi nào dùng thư viện động/tĩnh tại đây](./KHI_NAO_DUNG_THU_VIEN_TINH_DONG.md)

Sau đó đi vào bài học

[Học Cross-compile toolchain tại đây](./CROSS_COMPILE_TOOLCHAIN_VA_SYSROOT.md)

## Biên dịch chéo 1 chương trình từ máy Host sang máy target

Sau quá trình học code C, học Makefile thì đã có thể code 1 chương trình C và biên dịch chéo nó từ máy host sang máy target

[Học quá trình code và biên dịch chéo tại đây](./CROSS_COMPILER_AND_MAKEFILE_AND_RUN_ON_PI.md)

[Xem lại quá trình biên dịch chéo cho đa kiến trúc trong quá trình học Makefile tại đây](./MakeFile/10_Makefile_Da_Kien_Truc_Ket_Hop_QEMU/10_makefile_multi_arch_qemu.md)

## Học U-Boot - Bootloader

Cần hiểu về U-Boot trên Linux

[Xem tại đây](./Uboot_In_Linux.md)

## Học Build Image

[Xem tại đây](./)

## Học Yocto Project

[Xem tại đây](./Yocto_Project/README.md)
