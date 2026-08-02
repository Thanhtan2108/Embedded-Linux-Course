# HƯỚNG DẪN CÀI ĐẶT VÀ GỠ BỘ GÕ TIẾNG VIỆT IBUS-UNIKEY TRÊN UBUNTU 26.04 LTS

Áp dụng cho Ubuntu Desktop 26.04 LTS (GNOME).

## PHẦN I. HƯỚNG DẪN CÀI ĐẶT

### Bước 1. Kiểm tra phiên bản Ubuntu

Mở Terminal (Ctrl + Alt + T) và chạy:

```bash
lsb_release -a
```

Ví dụ:

```text
Distributor ID: Ubuntu
Description:    Ubuntu 26.04 LTS
Release:        26.04
Codename:       resolute
```

### Bước 2. Cập nhật danh sách phần mềm

Trong Terminal chạy:

```bash
sudo apt update
```

Nếu có bản cập nhật hệ thống, nên cập nhật luôn:

```bash
sudo apt upgrade
```

Khởi động lại máy nếu hệ thống yêu cầu.

### Bước 3. Kiểm tra IBus đã được cài chưa

```bash
ibus version
```

Nếu hiển thị phiên bản, ví dụ:

```text
IBus 1.5.xx
```

thì IBus đã có sẵn.

Nếu báo:

```text
Command 'ibus' not found
```

thì cài:

```bash
sudo apt install ibus
```

### Bước 4. Cài bộ gõ tiếng Việt

Ubuntu 26.04 đã có gói ibus-unikey trong kho phần mềm chính nên chỉ cần:

```bash
sudo apt install ibus-unikey
```

Không cần thêm PPA.

### Bước 5. Khởi động lại IBus

Sau khi cài đặt xong chạy:

```bash
ibus restart
```

Nếu xuất hiện thông báo:

```text
IBus daemon is not running
```

thì chạy:

```bash
ibus-daemon -drx
```

### Bước 6. Thêm bộ gõ tiếng Việt

Mở:

```text
Settings

↓

Keyboard

↓

Input Sources

↓

Add Input Source (+)

↓

Vietnamese (Unikey)

↓

Add
```

### Bước 7. Chọn bộ gõ mặc định

Sau khi thêm thành công:

Chuyển "Vietnamese (Unikey)" lên đầu danh sách (nếu muốn dùng mặc định).

Có thể giữ thêm English (US).

### Bước 8. Chuyển đổi ngôn ngữ

Mặc định Ubuntu sử dụng:

```text
Super + Space
```

Có thể thay đổi trong:

```text
Settings

↓

Keyboard

↓

Keyboard Shortcuts

↓

Typing

↓

Switch Input Source
```

### Bước 9. Kiểm tra hoạt động

Mở:

- Text Editor

- Firefox

- VS Code

- Terminal

Chuyển sang:

- Vietnamese (Unikey)

Thử gõ:

- Xin chào

- Tiếng Việt

- Tôi đang sử dụng Ubuntu 26.04.

Nếu gõ đúng dấu là cài đặt thành công.

## PHẦN II. HƯỚNG DẪN GỠ CÀI ĐẶT

### Bước 1. Xóa bộ gõ khỏi Settings

Mở:

```text
Settings

↓

Keyboard

↓

Input Sources

↓

Chọn:

Vietnamese (Unikey)

↓

Nhấn:

Remove (-)
```

### Bước 2. Gỡ gói ibus-unikey

Mở Terminal:

```bash
sudo apt remove ibus-unikey
```

### Bước 3. Xóa các gói không còn sử dụng

```bash
sudo apt autoremove
```

### Bước 4. Khởi động lại IBus

```bash
ibus restart
```

Nếu không chạy:

```bash
ibus-daemon -drx
```

### Bước 5. Khởi động lại máy

```bash
sudo reboot
```

Sau khi khởi động lại, bộ gõ tiếng Việt sẽ không còn xuất hiện trong danh sách Input Sources.
