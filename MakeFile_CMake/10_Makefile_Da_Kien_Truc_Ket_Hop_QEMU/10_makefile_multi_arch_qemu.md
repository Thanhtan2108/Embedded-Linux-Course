# Makefile Build Đa Kiến Trúc (Cross-Compile) Kết Hợp QEMU

Bài này là ví dụ ứng dụng thực tế, kết hợp lại các kiến thức đã học ở các bài Makefile trước (biến, `.PHONY`) với chủ đề cross-compile (xem chi tiết nguyên lý ở mục 15, tài liệu "Học ngôn ngữ lập trình C trên Linux"): dùng Makefile để tự động hóa việc build 1 chương trình C cho cả 2 kiến trúc ARM32 và ARM64, đồng thời tự động chạy thử bằng QEMU.

## Chuẩn bị

Cài đặt toolchain và QEMU (xem chi tiết mục 15.1–15.2 của tài liệu C):

```bash
sudo apt update
sudo apt install build-essential gcc-arm-linux-gnueabihf gcc-aarch64-linux-gnu qemu-user qemu-user-static -y
```

Chương trình mẫu `hello.c`:

```c
#include <stdio.h>

int main(void) {
    printf("Hello, Linux!\n");
    return 0;
}
```

## Makefile hoàn chỉnh

```makefile
SRC = hello.c

CC_ARM32 = arm-linux-gnueabihf-gcc
OUT_ARM32 = hello_arm32

CC_ARM64 = aarch64-linux-gnu-gcc
OUT_ARM64 = hello_arm64

.PHONY: all arm32 arm64 run-arm32 run-arm64 clean

all: arm32 arm64

arm32: $(SRC)
	$(CC_ARM32) -static $(SRC) -o $(OUT_ARM32)

arm64: $(SRC)
	$(CC_ARM64) -static $(SRC) -o $(OUT_ARM64)

run-arm32: arm32
	qemu-arm ./$(OUT_ARM32)

run-arm64: arm64
	qemu-aarch64 ./$(OUT_ARM64)

clean:
	rm -f $(OUT_ARM32) $(OUT_ARM64)
```

> Lưu ý: dòng lệnh (recipe) trong mỗi rule phải bắt đầu bằng ký tự **Tab**, không phải dấu cách (xem lại lỗi thường gặp ở bài "Makefile đơn giản").

## Giải thích các điểm đáng chú ý

- **Biến riêng cho từng kiến trúc** (`CC_ARM32`, `OUT_ARM32`, `CC_ARM64`, `OUT_ARM64`): tách biệt compiler và tên file output cho từng kiến trúc, thay vì dùng chung 1 biến `CC` như các bài trước — vì ở đây cần build **song song 2 phiên bản khác kiến trúc** từ cùng 1 file nguồn, chứ không phải chỉ build 1 chương trình duy nhất.
- **`arm32: $(SRC)`**: bổ sung `$(SRC)` làm dependency (bản gốc tài liệu tự học ban đầu không có dependency này) — để `make` biết rule này phụ thuộc vào `hello.c`, tự động build lại nếu sửa file nguồn. Nếu không khai báo dependency, `make` sẽ luôn chạy lại vì target `arm32` không tương ứng file nào — thực chất do đã khai báo trong `.PHONY` nên dù có hay không dependency `$(SRC)` thì `arm32` vẫn luôn chạy lại (xem lại bài `.PHONY`); tuy nhiên khai báo `$(SRC)` vẫn là thói quen tốt để thể hiện rõ ràng mối quan hệ phụ thuộc.
- **`run-arm32: arm32`**: target `run-arm32` phụ thuộc vào target `arm32` — nghĩa là gõ `make run-arm32` sẽ tự động build trước (nếu cần) rồi mới chạy QEMU, không cần gõ 2 lệnh riêng.
- **Tất cả target đều là `.PHONY`**: vì không có target nào trong số này tương ứng 1-1 với tên file thật sẽ được tạo ra đúng như tên target (ví dụ target `arm32` tạo ra file `hello_arm32`, tên khác nhau) — nên đánh dấu phony để tránh trường hợp `make` hiểu nhầm dựa theo tên trùng file (xem lại bài `.PHONY` để hiểu rõ lý do).

## Sử dụng

```bash
make              # build cả 2 kiến trúc (chạy target mặc định "all")
make arm32        # chỉ build ARM32
make run-arm32    # build (nếu cần) rồi chạy thử ARM32 bằng QEMU
make run-arm64    # build (nếu cần) rồi chạy thử ARM64 bằng QEMU
make clean        # xóa các file thực thi đã build
```

Kết quả mong đợi khi chạy `make run-arm32` hoặc `make run-arm64`:

```text
Hello, Linux!
```

## Bước tiếp theo — chạy trên board Raspberry Pi thật

Makefile ở trên chỉ dừng ở mức build và test bằng QEMU ngay trên máy Ubuntu. Khi cần đưa chương trình lên chạy trên board Pi thật (`scp`/`rsync` sang board, kiểm tra kiến trúc bằng `uname -m`, cấp quyền `chmod +x` rồi chạy), xem lại quy trình đầy đủ ở mục 15.3 của tài liệu "Học ngôn ngữ lập trình C trên Linux". Có thể mở rộng Makefile này thêm 1 target `deploy` gọi `scp` để tự động hóa luôn cả bước copy file lên Pi, ví dụ:

```makefile
PI_USER = pi
PI_HOST = 192.168.1.50
PI_DIR  = /home/pi

.PHONY: deploy-arm32
deploy-arm32: arm32
	scp $(OUT_ARM32) $(PI_USER)@$(PI_HOST):$(PI_DIR)/
```
