# Hướng Dẫn Toàn Diện Về `vi` Editor Trên Ubuntu

## 1. `vi` là gì?

`vi` (Visual Editor) là một trình soạn thảo văn bản dòng lệnh (text editor) có từ những năm 1976, được tích hợp sẵn trong hầu hết các hệ điều hành Unix/Linux. Trên Ubuntu hiện đại, lệnh `vi` thường thực chất là một **symlink trỏ đến `vim`** (Vi IMproved) — phiên bản cải tiến của vi với nhiều tính năng bổ sung (cú pháp màu, undo nhiều cấp, split window, plugin...).

Kiểm tra xem `vi` trên máy bạn có phải là `vim` không:

```bash
which vi
# Kết quả thường là: /usr/bin/vi -> /etc/alternatives/vi -> /usr/bin/vim.basic
vi --version
```

Nếu Ubuntu của bạn chưa có `vim` đầy đủ (chỉ có `vim-tiny`), có thể cài bản đầy đủ:

```bash
sudo apt update
sudo apt install vim
```

### Vì sao nên học `vi`?

- Có sẵn trên **hầu như mọi hệ thống Linux/Unix**, kể cả các bản tối giản, container, hay khi bạn SSH vào một server chưa cài gì thêm (rất hợp với việc bạn đang làm việc với Raspberry Pi qua SSH).
- Không cần chuột, thao tác hoàn toàn bằng bàn phím → nhanh khi đã quen.
- Nhẹ, khởi động tức thì, phù hợp để sửa file cấu hình nhanh trên embedded Linux/Yocto.

---

## 2. Các chế độ (Modes) trong `vi`

`vi` hoạt động dựa trên khái niệm **chế độ (mode)** — đây là điểm khác biệt lớn nhất so với các editor thông thường như Nano. Có 4 chế độ chính:

| Chế độ | Mục đích | Cách vào |
| --- | --- | --- |
| **Normal Mode** (Command Mode) | Di chuyển con trỏ, xóa, copy, paste, thực thi lệnh | Mặc định khi mở file, nhấn `Esc` để quay về từ mode khác |
| **Insert Mode** | Gõ/chèn văn bản như editor bình thường | `i`, `a`, `o`, `I`, `A`, `O`,... từ Normal mode |
| **Visual Mode** | Chọn (bôi đen) văn bản để thao tác hàng loạt | `v`, `V`, `Ctrl+v` từ Normal mode |
| **Command-line Mode (Ex Mode)** | Gõ lệnh để lưu, thoát, tìm-thay thế, cấu hình | Gõ `:` từ Normal mode |

**Sơ đồ chuyển đổi tổng quát:**

```text
        i, a, o, I, A, O, R
Normal  ───────────────────►  Insert
   ▲                             │
   │◄────────── Esc ─────────────┘

        v, V, Ctrl+v
Normal  ───────────────────►  Visual
   ▲                             │
   │◄────────── Esc ─────────────┘

        :
Normal  ───────────────────►  Command-line (Ex)
   ▲                             │
   │◄──── Enter hoặc Esc ────────┘
```

> **Lưu ý quan trọng:** Khi mở `vi`, bạn luôn bắt đầu ở **Normal Mode**. Người mới học thường gõ nhầm chữ ngay vì tưởng vào là gõ được — hãy nhớ nhấn `i` trước khi gõ, và `Esc` trước khi muốn thực hiện lệnh khác.

---

## 3. Mở file với `vi`

```bash
vi tenfile.txt          # Mở (hoặc tạo mới nếu chưa có) file
vi +20 tenfile.txt       # Mở và nhảy tới dòng 20
vi +/pattern tenfile.txt # Mở và tìm tới từ khóa "pattern"
vi file1 file2           # Mở nhiều file cùng lúc (chuyển bằng :n)
sudo vi /etc/fstab       # Mở file cần quyền root
```

---

## 4. NORMAL MODE — Chế độ lệnh (mặc định)

Đây là "trái tim" của vi. Mọi phím trong mode này đều là một lệnh, không phải ký tự nhập.

### 4.1. Di chuyển con trỏ (Navigation)

| Lệnh | Chức năng |
| --- | --- |
| `h` / `j` / `k` / `l` | Trái / Xuống / Lên / Phải (thay cho phím mũi tên) |
| `0` | Về đầu dòng |
| `^` | Về ký tự đầu tiên không phải khoảng trắng trong dòng |
| `$` | Về cuối dòng |
| `w` | Nhảy tới đầu từ tiếp theo |
| `b` | Nhảy về đầu từ trước đó |
| `e` | Nhảy tới cuối từ hiện tại/tiếp theo |
| `gg` | Về dòng đầu tiên của file |
| `G` | Về dòng cuối cùng của file |
| `:n` hoặc `nG` | Nhảy tới dòng số `n` (ví dụ `:25` hoặc `25G`) |
| `Ctrl+f` | Cuộn xuống 1 trang (forward) |
| `Ctrl+b` | Cuộn lên 1 trang (backward) |
| `Ctrl+d` | Cuộn xuống nửa trang |
| `Ctrl+u` | Cuộn lên nửa trang |
| `%` | Nhảy tới dấu ngoặc đóng/mở tương ứng `(){}[]` |
| `{` / `}` | Nhảy tới đoạn văn (paragraph) trước/sau |

### 4.2. Chèn văn bản (chuyển sang Insert Mode)

| Lệnh | Chức năng |
| --- | --- |
| `i` | Chèn trước con trỏ |
| `I` | Chèn ở đầu dòng |
| `a` | Chèn sau con trỏ (append) |
| `A` | Chèn ở cuối dòng |
| `o` | Mở dòng mới bên dưới và chèn |
| `O` | Mở dòng mới bên trên và chèn |
| `R` | Ghi đè (Replace mode) liên tục |

### 4.3. Xóa (Delete/Cut)

| Lệnh | Chức năng |
| --- | --- |
| `x` | Xóa 1 ký tự tại con trỏ |
| `X` | Xóa 1 ký tự trước con trỏ |
| `dd` | Xóa toàn bộ dòng hiện tại |
| `ndd` | Xóa `n` dòng, ví dụ `3dd` xóa 3 dòng |
| `dw` | Xóa từ hiện tại (đến đầu từ tiếp theo) |
| `d$` hoặc `D` | Xóa từ vị trí con trỏ tới cuối dòng |
| `d0` | Xóa từ vị trí con trỏ về đầu dòng |
| `dG` | Xóa từ dòng hiện tại tới cuối file |
| `dgg` | Xóa từ dòng hiện tại về đầu file |

> Trong `vi`, thao tác xóa (`d`, `x`,...) thực chất là **cắt (cut)** — nội dung bị xóa được lưu vào bộ nhớ tạm và có thể dán lại bằng `p`/`P`.

### 4.4. Copy (Yank) và Dán (Paste)

| Lệnh | Chức năng |
| --- | --- |
| `yy` | Copy (yank) toàn bộ dòng hiện tại |
| `nyy` | Copy `n` dòng, ví dụ `4yy` |
| `yw` | Copy 1 từ |
| `y$` | Copy từ con trỏ đến cuối dòng |
| `p` | Dán **sau** dòng/ký tự hiện tại |
| `P` | Dán **trước** dòng/ký tự hiện tại |

### 4.5. Undo / Redo

| Lệnh | Chức năng |
| --- | --- |
| `u` | Undo (hoàn tác) |
| `Ctrl+r` | Redo (làm lại) |
| `U` | Hoàn tác toàn bộ thay đổi trên 1 dòng vừa sửa |
| `.` | Lặp lại lệnh vừa thực hiện (rất hữu ích) |

### 4.6. Thay thế nhanh (Replace)

| Lệnh | Chức năng |
| --- | --- |
| `r` + ký tự | Thay thế 1 ký tự tại con trỏ bằng ký tự mới |
| `cw` | Xóa từ hiện tại và chuyển sang Insert để gõ từ mới (change word) |
| `cc` | Xóa toàn bộ dòng và chuyển sang Insert để gõ lại (change line) |
| `C` | Xóa từ con trỏ đến cuối dòng và chuyển sang Insert |
| `~` | Đổi hoa/thường ký tự tại con trỏ |

### 4.7. Tìm kiếm trong Normal Mode

| Lệnh | Chức năng |
| --- | --- |
| `/tukhoa` + Enter | Tìm xuôi xuống (forward) theo `tukhoa` |
| `?tukhoa` + Enter | Tìm ngược lên (backward) theo `tukhoa` |
| `n` | Lặp lại tìm kiếm cùng chiều |
| `N` | Lặp lại tìm kiếm ngược chiều |
| `*` | Tìm từ đang đứng dưới con trỏ (xuôi) |
| `#` | Tìm từ đang đứng dưới con trỏ (ngược) |

---

## 5. INSERT MODE — Chế độ chèn văn bản

Sau khi vào bằng `i`, `a`, `o`, `I`, `A`, `O`, hoặc `R`, bạn gõ văn bản **giống editor bình thường**.

| Phím | Chức năng |
| --- | --- |
| Gõ chữ bình thường | Chèn văn bản tại vị trí con trỏ |
| `Backspace` | Xóa ký tự trước con trỏ |
| `Enter` | Xuống dòng mới |
| `Tab` | Chèn tab hoặc khoảng trắng (tùy cấu hình) |
| `Ctrl+w` | Xóa từ vừa gõ (word trước con trỏ) |
| `Esc` | **Thoát khỏi Insert Mode, quay về Normal Mode** |

> **Quy tắc vàng:** Chỉ gõ văn bản khi đang ở Insert Mode. Sau khi gõ xong, luôn nhấn `Esc` trước khi thực hiện thao tác điều hướng/lệnh khác.

---

## 6. VISUAL MODE — Chế độ chọn văn bản

Dùng để bôi đen (select) một vùng văn bản rồi áp dụng lệnh (xóa, copy, thụt lề...) lên toàn vùng đó.

| Lệnh vào Visual | Chức năng |
| --- | --- |
| `v` | Visual theo ký tự (character-wise) |
| `V` | Visual theo dòng (line-wise) |
| `Ctrl+v` | Visual theo khối (block-wise) — hữu ích khi sửa cột thẳng hàng, ví dụ code C |

### Sau khi đã chọn vùng (đang trong Visual Mode)

| Lệnh | Chức năng |
| --- | --- |
| `d` | Xóa vùng đã chọn |
| `y` | Copy vùng đã chọn |
| `c` | Xóa vùng đã chọn và chuyển sang Insert |
| `>` | Thụt lề phải (indent) |
| `<` | Thụt lề trái (unindent) |
| `u` | Chuyển vùng chọn thành chữ thường |
| `U` | Chuyển vùng chọn thành chữ hoa |
| `Esc` | Thoát Visual Mode, quay về Normal Mode |

---

## 7. COMMAND-LINE MODE (Ex Mode) — Chế độ dòng lệnh

Gõ `:` từ Normal Mode để vào, sau đó gõ lệnh và nhấn `Enter`.

### 7.1. Lưu và thoát

| Lệnh | Chức năng |
| --- | --- |
| `:w` | Lưu (write/save) file |
| `:w tenfile` | Lưu thành file mới với tên `tenfile` |
| `:q` | Thoát (quit) — chỉ được nếu không có thay đổi chưa lưu |
| `:q!` | Thoát **không lưu**, bỏ mọi thay đổi |
| `:wq` hoặc `:x` | Lưu rồi thoát |
| `ZZ` (Normal Mode, không cần `:`) | Lưu và thoát nhanh |
| `:wq!` | Lưu và thoát, ép buộc (khi file chỉ đọc) |
| `:w !sudo tee %` | Lưu file cần quyền root khi mở `vi` không có `sudo` từ đầu |

### 7.2. Tìm kiếm và thay thế (Search & Replace)

| Lệnh | Chức năng |
| --- | --- |
| `:s/cu/moi/` | Thay thế **lần xuất hiện đầu tiên** của `cu` bằng `moi` trên dòng hiện tại |
| `:s/cu/moi/g` | Thay thế **toàn bộ** `cu` bằng `moi` trên dòng hiện tại |
| `:%s/cu/moi/g` | Thay thế **toàn bộ file** |
| `:%s/cu/moi/gc` | Thay thế toàn file, có xác nhận (confirm) từng lần |
| `:10,20s/cu/moi/g` | Thay thế trong khoảng dòng 10 đến 20 |

### 7.3. Làm việc với nhiều dòng / file

| Lệnh | Chức năng |
| --- | --- |
| `:n` | Chuyển sang file kế tiếp (khi mở `vi file1 file2`) |
| `:prev` | Quay lại file trước đó |
| `:e tenfile` | Mở (edit) file khác |
| `:r tenfile` | Chèn (read) nội dung file khác vào vị trí con trỏ |
| `:sp tenfile` | Chia màn hình ngang (split), mở thêm file |
| `:vsp tenfile` | Chia màn hình dọc (vertical split) |
| `Ctrl+w` rồi `w` | Chuyển qua lại giữa các split window |

### 7.4. Hiển thị và cấu hình (thường dùng khi debug/config)

| Lệnh | Chức năng |
| --- | --- |
| `:set nu` | Hiện số dòng (number) |
| `:set nonu` | Ẩn số dòng |
| `:set list` | Hiện ký tự ẩn (tab, cuối dòng) |
| `:set ic` | Tìm kiếm không phân biệt hoa/thường (ignorecase) |
| `:set hlsearch` | Bôi màu kết quả tìm kiếm |
| `:syntax on` | Bật tô màu cú pháp (syntax highlighting) — cần `vim` |
| `:set tabstop=4` | Đặt độ rộng tab = 4 |
| `:set autoindent` | Tự động thụt lề theo dòng trước |

---

## 8. Các lệnh kết hợp thường dùng (Combo hữu ích)

vi cho phép ghép **[số lần] + [lệnh] + [đối tượng di chuyển]**, ví dụ:

| Combo | Ý nghĩa |
| --- | --- |
| `3dw` | Xóa 3 từ |
| `5dd` | Xóa 5 dòng |
| `2yy` | Copy 2 dòng |
| `d/tukhoa` + Enter | Xóa từ vị trí con trỏ đến chỗ tìm thấy `tukhoa` |
| `ci"` | Xóa nội dung bên trong cặp `"..."` và vào Insert (rất hay dùng khi sửa code) |
| `di(` | Xóa nội dung bên trong cặp `(...)` |
| `yi{` | Copy nội dung bên trong cặp `{...}` |

---

## 9. Bảng tóm tắt nhanh (Cheat Sheet)

```text
THOÁT VI KHẨN CẤP KHI BỊ "KẸT":
  Esc  →  :q!  →  Enter        (thoát không lưu)
  Esc  →  :wq  →  Enter        (lưu và thoát)

CHUYỂN MODE:
  i / a / o / I / A / O   → vào Insert Mode
  v / V / Ctrl+v          → vào Visual Mode
  :                       → vào Command-line Mode
  Esc                     → luôn quay về Normal Mode

THAO TÁC HAY DÙNG NHẤT:
  dd    xóa dòng          yy    copy dòng       p    dán
  u     undo              Ctrl+r  redo          .    lặp lệnh trước
  /tu   tìm xuôi          n     tìm tiếp         :wq  lưu & thoát
```

---

## 10. Gợi ý thực hành cho bạn (dựa trên hướng bạn đang học)

Vì bạn đang làm việc với Yocto/Raspberry Pi qua SSH, `vi`/`vim` sẽ là công cụ chính để sửa các file cấu hình như `local.conf`, `.bbappend`, `device tree overlay`, hay file service của systemd. Một vài mẹo thực tế:

- Dùng `vi +/pattern file` để nhảy thẳng tới dòng cần sửa trong file cấu hình dài (ví dụ tìm `MACHINE ??=` trong `local.conf`).
- Dùng `:set nu` để bật số dòng khi cần đối chiếu log lỗi build với số dòng trong file recipe.
- Dùng `:%s/cu/moi/gc` khi đổi tên biến trong nhiều file recipe để tránh sửa nhầm.
- Tập thói quen gõ `Esc` trước khi lưu — lỗi phổ biến nhất của người mới là gõ `:wq` khi vẫn đang ở Insert Mode, khiến ký tự `:wq` bị chèn thẳng vào văn bản.
