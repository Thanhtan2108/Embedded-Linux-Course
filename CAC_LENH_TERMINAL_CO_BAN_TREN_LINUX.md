# CÁC LỆNH TERMINAL CƠ BẢN TRÊN LINUX

## Mục lục

- [1. Cấu trúc hệ thống thư mục của Linux](#1-cấu-trúc-hệ-thống-thư-mục-của-linux)
- [2. Terminal và câu lệnh Linux](#2-terminal-và-câu-lệnh-linux)
- [3. Lệnh `sudo` và cách đặt mật khẩu cho tài khoản root](#3-lệnh-sudo-và-cách-đặt-mật-khẩu-cho-tài-khoản-root)
- [4. Lệnh in thư mục hiện hành (pwd) và lệnh thay đổi thư mục (cd) của Linux](#4-lệnh-in-thư-mục-hiện-hành-pwd-và-lệnh-thay-đổi-thư-mục-cd-của-linux)
- [5. Các lệnh quản lý file và thư mục trong Linux](#5-các-lệnh-quản-lý-file-và-thư-mục-trong-linux)
- [6. WILDCARD ? và \*](#6-wildcard--và-)
- [7. Các lệnh xem nội dung file](#7-các-lệnh-xem-nội-dung-file)
- [8. Định hướng nhập, xuất, cơ chế đường ống `>`, `<`, `>>`, `|`](#8-định-hướng-nhập-xuất-cơ-chế-đường-ống----)
- [9. Câu lệnh tìm kiếm `grep` trong Linux](#9-câu-lệnh-tìm-kiếm-grep-trong-linux)
- [10. Nén và giải nén](#10-nén-và-giải-nén)
- [11. Trình soạn thảo `vi`](#11-trình-soạn-thảo-vi)
- [12. Lệnh `cut` cắt và trích xuất](#12-lệnh-cut-cắt-và-trích-xuất)
- [13. Các câu lệnh về ngày giờ trong Linux](#13-các-câu-lệnh-về-ngày-giờ-trong-linux)
- [14. Các câu lệnh tắt và khởi động lại](#14-các-câu-lệnh-tắt-và-khởi-động-lại)
- [15. Quá trình khởi động HĐH Linux và các run levels](#15-quá-trình-khởi-động-hđh-linux-và-các-run-levels)
- [16. Các lệnh xem thông tin hệ thống](#16-các-lệnh-xem-thông-tin-hệ-thống)
- [17. Các lệnh thay đổi quyền, người, User và Group trong Linux](#17-các-lệnh-thay-đổi-quyền-người-user-và-group-trong-linux)
- [18. Cấu hình mạng trong Linux](#18-cấu-hình-mạng-trong-linux)
- [19. Cấu hình địa chỉ IP tĩnh tạm thời](#19-cấu-hình-địa-chỉ-ip-tĩnh-tạm-thời)
- [20. Cài đặt ứng dụng trên Ubuntu](#20-cài-đặt-ứng-dụng-trên-ubuntu)
- [21. Cài đặt bộ công cụ để biên dịch C/C++](#21-cài-đặt-bộ-công-cụ-để-biên-dịch-cc)
- [22. Cài đặt môi trường python3](#22-cài-đặt-môi-trường-python3)
- [23. Lệnh `find` — tìm kiếm file và thư mục](#23-lệnh-find--tìm-kiếm-file-và-thư-mục)
- [24. SSH, SCP, RSYNC — làm việc với máy từ xa](#24-ssh-scp-rsync--làm-việc-với-máy-từ-xa)
- [25. Quản lý tiến trình (process)](#25-quản-lý-tiến-trình-process)
- [26. Quản lý dịch vụ với `systemctl` và xem log với `journalctl`](#26-quản-lý-dịch-vụ-với-systemctl-và-xem-log-với-journalctl)
- [27. Biến môi trường và `PATH`](#27-biến-môi-trường-và-path)
- [28. `alias` và lịch sử lệnh (`history`)](#28-alias-và-lịch-sử-lệnh-history)
- [29. Trình soạn thảo `nano`](#29-trình-soạn-thảo-nano)
- [30. Cài đặt Visual Studio Code, Git và tích hợp với GCC](#30-cài-đặt-visual-studio-code-git-và-tích-hợp-với-gcc)
- [31. Device node trong `/dev` và quyền truy cập driver](#31-device-node-trong-dev-và-quyền-truy-cập-driver)
- [32. `sed` và `awk` — xử lý và biến đổi văn bản nâng cao](#32-sed-và-awk--xử-lý-và-biến-đổi-văn-bản-nâng-cao)
- [33. `vmstat` — theo dõi bộ nhớ và CPU theo thời gian](#33-vmstat--theo-dõi-bộ-nhớ-và-cpu-theo-thời-gian)
- [34. `strace` và `ltrace` — theo dõi system call và thư viện call của tiến trình](#34-strace-và-ltrace--theo-dõi-system-call-và-thư-viện-call-của-tiến-trình)

## 1. Cấu trúc hệ thống thư mục của Linux

Trong Windows, sẽ có ổ C, ổ D

Nhưng trong Linux không có phân chia ổ cứng như vậy mà có 1 tổ chức khác

\***Mọi thứ trong Linux đều là thư mục**

Hệ thống thư mục của Linux

![Hệ thống thư mục của Linux](./images/file_system.png)

\*[Đọc thêm tại đây](https://wiki.matbao.net/kb/co-ban-cau-truc-thu-muc-trong-linux/#12-lib-cac-tap-tin-thu-vien-cua-he-thong)

### Bảng mô tả các thư mục trong Linux

| Thư mục | Mô tả                                                                         |
| ------- | ----------------------------------------------------------------------------- |
| /       | Thư mục gốc (root) của hệ thống, chứa toàn bộ hệ thống tệp                    |
| /bin    | Chứa các lệnh (binary) cơ bản của hệ thống như `ls`, `cp`, `mv`, `cat`, etc.  |
| /sbin   | Chứa các lệnh quản trị hệ thống (system binary) yêu cầu quyền root            |
| /usr    | Chứa các chương trình, thư viện và tài liệu của người dùng                    |
| /home   | Thư mục chứa các tệp cá nhân của các người dùng thông thường                  |
| /root   | Thư mục home của người dùng root (quản trị viên)                              |
| /etc    | Chứa các tệp cấu hình của hệ thống                                            |
| /lib    | Chứa các thư viện (library) cần thiết cho các chương trình                    |
| /var    | Chứa các tệp dữ liệu biến đổi như log, email, database cache                  |
| /tmp    | Thư mục tạm thời, dùng để lưu trữ các tệp tạm                                 |
| /boot   | Chứa các tệp cần thiết để khởi động hệ thống                                  |
| /dev    | Chứa các tệp đại diện cho các thiết bị phần cứng như usb, thẻ nhớ, disk, v.v. |
| /proc   | Chứa thông tin về các tiến trình đang chạy và hệ thống                        |
| /sys    | Chứa thông tin về các thiết bị và module kernel                               |
| /opt    | Chứa các ứng dụng phần mềm bổ sung được cài đặt                               |
| /srv    | Chứa dữ liệu cho các dịch vụ hệ thống                                         |
| /media  | Điểm gắn kết cho các thiết bị lưu trữ di động                                 |
| /mnt    | Điểm gắn kết cho các hệ thống tệp tạm thời                                    |

### Các kiểu file

| Kiểu file     | Ký hiệu | Mô tả                                                                                                                 |
| ------------- | ------- | --------------------------------------------------------------------------------------------------------------------- |
| Regular files | `-`     | Các tệp thông thường chứa dữ liệu, văn bản, mã nguồn, v.v.                                                            |
| Directory     | `d`     | Thư mục, nơi chứa các tệp và thư mục khác                                                                             |
| Special files | Khác    | Các tệp đặc biệt như: character device (`c`), block device (`b`), symbolic link (`l`), socket (`s`), named pipe (`p`) |

> Các file ẩn trong Linux thường bắt đầu bằng dấu chấm (.) và không hiển thị khi liệt kê thư mục bằng lệnh `ls` mà không có tùy chọn `-a`. Ví dụ: `.bashrc`, `.config`, `.ssh`, v.v.

### Đường dẫn

| Loại đường dẫn | Mô tả                                                                                                   | Ví dụ                                                |
| -------------- | ------------------------------------------------------------------------------------------------------- | ---------------------------------------------------- |
| Absolute path  | Đường dẫn tuyệt đối bắt đầu từ thư mục gốc `/`, xác định vị trí tệp hoặc thư mục từ root                | `/home/user/Documents/file.txt`                      |
| Relative path  | Đường dẫn tương đối bắt đầu từ thư mục hiện tại, sử dụng `.` (thư mục hiện tại) hoặc `..` (thư mục cha) | `./Documents/file.txt` hoặc `../Downloads/image.png` |

## 2. Terminal và câu lệnh Linux

### Cú pháp cơ bản của câu lệnh Linux

```bash
command [options] [arguments]
```

### Lệnh `man` hoặc [cmd] --help

Lệnh `man` được sử dụng để xem tài liệu hướng dẫn (manual) cho các lệnh trong Linux.

Cú pháp:

```bash
man <tên_lệnh>
```

### Các phím tắt

#### Điều hướng

| Phím tắt | Mô tả |
| --- | --- |
| `Ctrl + A` | Di chuyển con trỏ đến đầu dòng |
| `Ctrl + E` | Di chuyển con trỏ đến cuối dòng |
| `Ctrl + U` | Xóa từ con trỏ đến đầu dòng |
| `Ctrl + K` | Xóa từ con trỏ đến cuối dòng |
| `Ctrl + B` | Di chuyển con trỏ sang trái một ký tự |
| `Ctrl + F` | Di chuyển con trỏ sang phải một ký tự |
| `Ctrl + L` | Xóa sạch màn hình Terminal — tương đương gõ lệnh `clear` |

#### Tùy chỉnh cửa sổ Terminal

| Phím tắt           | Mô tả                                             |
| ------------------ | ------------------------------------------------- |
| `Ctrl + Shift + +` | Phóng to cửa sổ Terminal                          |
| `Ctrl + Shift + -` | Thu nhỏ cửa sổ Terminal                           |
| `Ctrl + Shift + 0` | Khôi phục kích thước mặc định của cửa sổ Terminal |
| `Ctrl + Shift + T` | Mở tab mới trong Terminal                         |
| `Ctrl + Shift + W` | Đóng tab hiện tại trong Terminal                  |

#### Chế độ chọn và dán

| Phím tắt           | Mô tả                                |
| ------------------ | ------------------------------------ |
| `Ctrl + Shift + C` | Sao chép văn bản đã chọn             |
| `Ctrl + Shift + V` | Dán văn bản đã sao chép từ Clipboard |

## 3. Lệnh `sudo` và cách đặt mật khẩu cho tài khoản root

### Lệnh `sudo`

Lệnh `sudo` cho phép người dùng thực thi các lệnh với tư cách người dùng root (quản trị viên) mà không cần phải đăng nhập vào tài khoản root.

Cú pháp:

```bash
sudo <lệnh>
```

Ví dụ sử dụng `sudo`

```bash
sudo apt update          # Cập nhật danh sách gói
sudo apt install vim     # Cài đặt ứng dụng vim
sudo systemctl restart nginx  # Khởi động lại dịch vụ nginx
```

Lưu ý khi sử dụng `sudo`:

- Lệnh `sudo` sẽ yêu cầu nhập mật khẩu người dùng hiện tại (không phải mật khẩu root)
- Mật khẩu được nhớ trong một khoảng thời gian, thường là 15 phút, để không phải nhập lại
- Chỉ những người dùng trong nhóm `sudoers` mới có thể sử dụng lệnh `sudo`

### Cách đặt mật khẩu cho tài khoản root

#### Sử dụng lệnh `sudo passwd`

Để đặt hoặc thay đổi mật khẩu cho tài khoản root, sử dụng:

```bash
sudo passwd root
```

Lệnh sẽ yêu cầu:

1. Nhập mật khẩu của người dùng hiện tại
2. Nhập mật khẩu mới cho root
3. Nhập lại mật khẩu mới để xác nhận

Ví dụ đặt mật khẩu root

```bash
$ sudo passwd root
[sudo] password for user: <nhập_mật_khẩu_người_dùng>
New password: <nhập_mật_khẩu_mới_cho_root>
Retype new password: <nhập_lại_mật_khẩu>
passwd: password updated successfully
```

#### Đăng nhập vào tài khoản root

Sau khi đặt mật khẩu, có thể chuyển sang tài khoản root bằng:

```bash
su - root
```

hoặc đơn giản:

```bash
su -
```

Lệnh sẽ yêu cầu nhập mật khẩu root đã đặt ở trên.

#### Lưu ý về tài khoản root

- Tài khoản root có quyền toàn bộ trên hệ thống
- Nên hạn chế sử dụng tài khoản root trực tiếp, thay vào đó dùng `sudo` cho các lệnh cần quyền quản trị
- Không nên chia sẻ mật khẩu root với người khác

## 4. Lệnh in thư mục hiện hành (pwd) và lệnh thay đổi thư mục (cd) của Linux

### pwd

Lệnh `pwd` (print working directory) dùng để hiển thị đường dẫn thư mục hiện tại.

```bash
pwd
```

Ví dụ:

```bash
$ pwd
/home/user
```

### cd

Lệnh `cd` (change directory) dùng để chuyển đổi thư mục làm việc.

Cú pháp:

```bash
cd [đường_dẫn]
```

Ví dụ:

- `cd /home/user/Documents` : chuyển đến thư mục tuyệt đối.
- `cd ..` : quay lại thư mục cha.
- `cd ~` hoặc `cd` : về thư mục home của người dùng.
- `cd -` : quay về thư mục trước đó.

Lưu ý:

- `cd ./thumuc` dùng đường dẫn tương đối từ thư mục hiện tại.
- `cd ../..` đi lên hai cấp thư mục.

## 5. Các lệnh quản lý file và thư mục trong Linux

### Liệt kê danh sách file và thư mục

Lệnh `ls` (list) dùng để liệt kê các file và thư mục trong một thư mục nhất định.

Cú pháp:

```bash
ls [Option] [đường_dẫn]
```

Option:

- `-1`: Hiển thị danh sách file, mỗi file một dòng, chỉ tên (không kèm thông tin khác)
- `-l`: Hiển thị chi tiết thông tin file và thư mục
- `-a`: Hiển thị tất cả các file, kể cả file ẩn
- `-h`: Hiển thị kích thước file theo đơn vị dễ đọc (KB, MB, v.v. — dùng kèm `-l`, ví dụ `ls -lh`)
- `-R`: Liệt kê thư mục cha và các thư mục con bên trong thư mục cha đó (đệ quy)
- `-t`: Sắp xếp theo thời gian sửa đổi gần nhất
- `-r`: Sắp xếp theo thứ tự ngược lại (đảo ngược thứ tự sắp xếp hiện tại)
- `-S`: Sắp xếp theo kích thước file
- `-i`: Hiển thị số inode của file hoặc thư mục
- `-G`: (`--no-group`) Ẩn cột tên **nhóm sở hữu (group)** khi hiển thị dạng chi tiết `-l`
- `-L`: Dereference — nếu gặp symbolic link, hiển thị thông tin của file/thư mục mà link đó trỏ tới thay vì thông tin của bản thân link

Có thể kết hợp nhiều option với nhau, ví dụ: `ls -lah` sẽ hiển thị tất cả các file (bao gồm file ẩn) với thông tin chi tiết và kích thước dễ đọc.

### Tạo thư mục mới

Lệnh `mkdir` (make directory) dùng để tạo thư mục mới.

Cú pháp:

```bash
mkdir [Option] <tên_thư_mục>
```

Option:

- `-p`: Tạo thư mục con ngay cả khi thư mục cha chưa tồn tại, ví dụ: `mkdir -p /home/user/newfolder/subfolder`

### Xem cây thư mục

Cài đặt lệnh `tree` để hiển thị cấu trúc thư mục dạng cây.

```bash
sudo apt install tree  # Cài đặt lệnh tree trên Ubuntu/Debian
```

Lệnh `tree` hiển thị cấu trúc thư mục và các file bên trong theo dạng cây.

Cú pháp:

```bash
tree  [Option] [đường_dẫn]
```

Có thể chỉ định lấy số cấp độ hiển thị bằng option `-L`, ví dụ: `tree -L 2` sẽ hiển thị cây thư mục với 2 cấp độ.

### Xóa thư mục rỗng

Lệnh `rmdir` dùng để xóa thư mục rỗng.

Cú pháp:

```bash
rmdir [Option] <tên_thư_mục>
```

Option:

- `-p`: Xóa thư mục và các thư mục cha nếu chúng rỗng, ví dụ: `rmdir -p /home/user/oldfolder/subfolder`

### Tạo file mới rỗng

Lệnh `touch` dùng để tạo file mới rỗng.

Cú pháp:

```bash
touch <tên_file>
```

Nếu file đã tồn tại, lệnh `touch` sẽ cập nhật thời gian truy cập và sửa đổi của file đó.

> Dùng `echo` để tạo file mới với nội dung:

```bash
echo "Nội dung của file" >> ten_file.txt
```

### Xóa file/ thư mục có nội dung bên trong

Lệnh `rm` (remove) dùng để xóa file hoặc thư mục.

Cú pháp:

```bash
rm [Option] <tên_file>
```

Option:

- `-i`: Yêu cầu xác nhận trước khi xóa file
- `-f`: Bỏ qua xác nhận và xóa file mà không hỏi
- `-r`: Xóa thư mục và tất cả các file bên trong nó

Ví dụ:

- `rm file.txt` : xóa file `file.txt`
- `rm -i file.txt` : xóa file `file.txt` với xác nhận
- `rm -rf folder/` : xóa thư mục `folder/` và tất cả các file bên trong nó

> Quan trọng: luôn luôn cẩn thận khi sử dụng lệnh `rm -rf`, vì nó sẽ xóa vĩnh viễn dữ liệu mà không thể khôi phục. Tốt nhất là không sử dụng `-f` mà luôn thay bằng `-i` để xác nhận trước khi xóa.

### Xem nội dung file

Lệnh `cat` dùng để xem nội dung của file.

Cú pháp:

```bash
cat <tên_file>
```

### Copy

Lệnh `cp` dùng để copy file hoặc thư mục.

Cú pháp:

```bash
cp [Option] <đường_dẫn_file_nguồn> <đường_dẫn_file_đích>
```

Option:

- `-i`: Yêu cầu xác nhận trước khi ghi đè file
- `-f`: Bỏ qua xác nhận và ghi đè file mà không hỏi
- `-r`: Copy thư mục và tất cả các file bên trong nó

Ví dụ:

- `cp file1.txt file2.txt` : copy file `file1.txt` thành `file2.txt`
- `cp -r folder1/ folder2/` : copy thư mục `folder1/` thành `folder2/`

### Di chuyển hoặc đổi tên

Lệnh `mv` dùng để di chuyển file hoặc thư mục, hoặc đổi tên chúng.

Cú pháp:

```bash
mv [Option] <đường_dẫn_file_nguồn> <đường_dẫn_file_đích>
```

Option:

- `-i`: Yêu cầu xác nhận trước khi di chuyển hoặc đổi tên file
- `-f`: Bỏ qua xác nhận và di chuyển hoặc đổi tên file mà không hỏi

Ví dụ:

- `mv file1.txt file2.txt` : đổi tên file `file1.txt` thành `file2.txt`
- `mv folder1/ folder2/` : di chuyển thư mục `folder1/` đến vị trí `folder2/`

## 6. WILDCARD ? và \*

WILDCARD là các ký tự đặc biệt được sử dụng để thay thế cho một hoặc nhiều ký tự trong tên file hoặc thư mục.

- `?`: Thay thế cho `một ký tự` duy nhất bất kỳ.
- `*`: Thay thế cho `một chuỗi ký tự` bất kỳ.

> Nghĩa là lấy phần giống nhau, phần khác nhau thì dùng `?` hoặc `*` để thay thế.

## 7. Các lệnh xem nội dung file

### `cat`

Lệnh `cat` (concatenate) dùng để hiển thị toàn bộ nội dung của một hoặc nhiều file lên màn hình, hoặc nối nhiều file rồi ghi ra file mới.

Cú pháp:

```bash
cat <tên_file>
cat file1 file2 > file3   # nối file1 và file2 vào file3
```

Lưu ý: `cat` sẽ in toàn bộ nội dung, không dừng trang, nên không phù hợp với file lớn.

### `more`

Lệnh `more` hiển thị nội dung file theo từng trang, cho phép chuyển trang bằng phím Space, xuống một dòng bằng Enter, và thoát bằng `q`.

Cú pháp:

```bash
more <tên_file>
```

`more` hữu ích để đọc file dài khi không cần điều hướng ngược lại.

### `less`

`less` tương tự `more` nhưng mạnh mẽ hơn: hỗ trợ cả điều hướng lên/xuống, tìm kiếm `/từ_khoá`, mở file lớn nhanh và không tải toàn bộ file vào bộ nhớ.

Cú pháp:

```bash
less <tên_file>
# Phím hay dùng: Space (xuống trang), b (lên trang), / (tìm kiếm), n (tìm tiếp), q (thoát)
```

### `tail`

Lệnh `tail` hiển thị phần cuối của file. Mặc định hiển thị 10 dòng cuối, có thể theo dõi file log theo thời gian thực với option `-f`.

Cú pháp:

```bash
tail <tên_file>          # 10 dòng cuối
tail -n 20 <tên_file>    # 20 dòng cuối
tail -f <tên_file>       # theo dõi file liên tục (ví dụ: log)
```

### `head`

Lệnh `head` hiển thị phần đầu của file. Mặc định in 10 dòng đầu, có thể thay đổi số dòng bằng `-n`.

Cú pháp:

```bash
head <tên_file>          # 10 dòng đầu
head -n 20 <tên_file>    # 20 dòng đầu
```

Các lệnh trên thường được kết hợp với nhau hoặc với các lệnh như `grep`, `awk`, `sed` để trích xuất và xử lý nội dung file hiệu quả.

## 8. Định hướng nhập, xuất, cơ chế đường ống `>`, `<`, `>>`, `|`

### Định hướng xuất `>`

Lệnh `>` được sử dụng để định hướng xuất dữ liệu ra một file. Nếu file đã tồn tại, nó sẽ bị ghi đè.

### Định hướng xuất `>>`

Lệnh `>>` được sử dụng để định hướng xuất dữ liệu ra một file, nhưng thay vì ghi đè, nó sẽ thêm dữ liệu vào cuối file nếu file đã tồn tại.

### Định hướng nhập `<`

Lệnh `<` được sử dụng để định hướng nhập dữ liệu từ một file vào một lệnh.

### Cơ chế đường ống `|`

Lệnh `|` (pipe) được sử dụng để chuyển đầu ra của một lệnh thành đầu vào của lệnh tiếp theo. Điều này cho phép kết hợp nhiều lệnh lại với nhau để thực hiện các tác vụ phức tạp hơn.

Ví dụ:

```bash
ls | grep ".txt"    # liệt kê các file có đuôi .txt
cat file.txt | grep "từ_khoá"    # tìm kiếm từ khóa trong file
```

## 9. Câu lệnh tìm kiếm `grep` trong Linux

Lệnh `grep` được sử dụng để tìm kiếm các dòng chứa một chuỗi ký tự cụ thể trong một hoặc nhiều file.

Cú pháp:

```bash
grep [Option] "chuỗi_tìm_kiếm" <đường_dẫn_file>
```

Option:

- `-c`: đếm số lần xuất hiện của string(count)
- `-i`: tìm kiếm không phân biệt chữ hoa chữ thường
- `-v`: hiển thị các dòng không chứa chuỗi tìm kiếm
- `-n`: hiển thị số dòng chứa chuỗi tìm kiếm
- `-r` hoặc `-R`: tìm kiếm đệ quy trong toàn bộ thư mục con
- `-l`: chỉ hiển thị tên file có chứa chuỗi tìm kiếm (không hiển thị nội dung dòng)

Ví dụ:

```bash
grep "từ_khoá" file.txt              # tìm kiếm từ khóa trong file
grep -rn "TODO" ./src                # tìm đệ quy chuỗi "TODO" trong thư mục ./src, kèm số dòng
```

> `grep` chỉ **tìm** dòng chứa chuỗi, không thay đổi được nội dung. Khi cần **sửa/thay thế** nội dung (như `sed`) hoặc **trích cột, tính toán** trên dữ liệu dạng bảng (như `awk`), xem chi tiết ở [Mục 32 — `sed` và `awk`](#32-sed-và-awk--xử-lý-và-biến-đổi-văn-bản-nâng-cao) ở cuối tài liệu này.

## 10. Nén và giải nén

### Nén

Lệnh `gzip` được sử dụng để nén file hoặc thư mục thành định dạng `.gz`.

Cú pháp:

```bash
gzip [option] <tên_file>
```

Option:

- `-c`, `--stdout`: in kết quả nén ra màn hình thay vì ghi đè lên file gốc
- `-d`, `--decompress`: giải nén file `.gz`
- `-f`, `--force`: bắt buộc nén tệp tin mà không hỏi lại người dùng
- `-r`, `--recursive`: nén thư mục và tất cả các file bên trong nó

### Giải nén

Lệnh `gunzip` được sử dụng để giải nén file `.gz`.

Cú pháp:

```bash
gunzip [option] <tên_file.gz>
```

Option:

- `-r`, `--recursive`: giải nén thư mục và tất cả các file bên trong nó

### Nén và giải nén bằng lệnh `tar`

Lệnh `tar` được sử dụng để nén và giải nén các file và thư mục thành định dạng `.tar`, `.tar.gz`, hoặc `.tar.bz2`.

Cú pháp nén:

```bash
tar [option] <tên_file.tar.gz> <tên_file_or_directory>
```

Cú pháp giải nén:

```bash
tar [option] <tên_file.tar.gz>
```

Option:

- `-c` hoặc `--create`: tạo file nén
- `-x` hoặc `--extract`: giải nén file
- `-f` hoặc `--file`: chỉ định tên file nén
- `-v` hoặc `--verbose`: hiển thị chi tiết quá trình nén/giải nén
- `-z` hoặc `--gzip`: nén/giải nén bằng gzip
- `-j` hoặc `--bzip2`: nén/giải nén bằng bzip2
- `-r` hoặc `--append`: thêm file vào file nén đã tồn tại (chỉ hoạt động với `.tar` thuần, **không** dùng trực tiếp được trên `.tar.gz`/`.tar.bz2` đã nén)
- `-t` hoặc `--list`: liệt kê nội dung của file nén mà không giải nén

Ví dụ:

- Nén thư mục `myfolder` thành file `myfolder.tar.gz`:

```bash
tar -czvf myfolder.tar.gz myfolder
```

- Giải nén file `myfolder.tar.gz`:

```bash
tar -xzvf myfolder.tar.gz
```

### Phân biệt `gzip` và `tar`

| Tiêu chí | gzip | tar |
| --- | --- | --- |
| **Chức năng** | Nén file đơn lẻ | Đóng gói và nén thư mục + file |
| **Định dạng đầu ra** | `.gz` | `.tar` hoặc `.tar.gz` |
| **Xử lý nhiều file** | Chỉ nén từng file riêng lẻ | Đóng gói nhiều file/thư mục thành 1 file |
| **Bảo toàn cấu trúc thư mục** | Không | Có |
| **Cú pháp** | `gzip <file>` | `tar -czvf <file.tar.gz> <source>` |
| **Giải nén** | `gunzip <file.gz>` hoặc `gzip -d <file.gz>` | `tar -xzvf <file.tar.gz>` |
| **Trường hợp sử dụng** | Nén các file nhỏ lẻ | Sao lưu, chia sẻ toàn bộ dự án/thư mục |

## 11. Trình soạn thảo `vi`

Các lệnh cơ bản để làm việc với `vi`:

[Xem các lệnh sử dụng `vi`](./CAC_LENH_SU_DUNG_VI.md)

Tham khảo thêm ở hình:

![các lệnh cơ bản trong vi](./images/command_vi.png)

## 12. Lệnh `cut` cắt và trích xuất

Cú pháp:

```bash
cut [option] [file]
```

Option:

- `-d`, `--delimiter=DELIM` : xác định ký tự phân cách (delimiter) giữa các trường
- `-f`, `--fields=LIST` : Xác định các trường muốn trích xuất, các trường được phân cách bởi dấy phẩy
- `-c`, `--characters=LIST` : xác định các ký tự muốn trích xuất từ mỗi dòng
- `-b` : cắt theo từng byte

## 13. Các câu lệnh về ngày giờ trong Linux

### Lệnh ngày `date`

Lệnh xem thứ ngày tháng năm, giờ phút giây, múi giờ

Cú pháp:

```bash
date [option]
```

Xem các option bằng `man date`

### Lệnh `timedatectl`

Lệnh `timedatectl` để thiết lập thời gian cho hệ thống và thêm nhiều thông tin khác liên quan đến vị trí địa lý và thời gian

Xem thêm tại `man timedatectl`

## 14. Các câu lệnh tắt và khởi động lại

### Lệnh khởi động lại

Lệnh `reboot`

Cú pháp:

```bash
reboot
```

### Lệnh tắt máy

Lệnh để tắt/treo/restart máy

Cú pháp:

```bash
shutdown [option] [time] [wall]
```

Option:

- `-h` : shutdown
- `-r` : restart
- `-c` : cancel pending shutdown

Time:

- `now` : thực hiện ngay lập tức
- `hh:mm` : ấn định thời gian thực hiện
- `+m` : sau m phút thông báo

Wall: message thông báo

Ví dụ:

```bash
shutdown -r +10 "Khoi dong lai may tinh sau 10 phut"
```

## 15. Quá trình khởi động HĐH Linux và các run levels

### Quá trình khởi động HĐH Linux

Quá trình khởi động HĐH Linux

![quá trình khởi động Linux](../images/QuaTrinhKhoiDongHDHLinux.png)

### Run levels

Kết hợp với lệnh `init`

- Run Level 0 (init 0) : chế độ tắt máy
- Run Level 1 (init 1) : chế độ này chỉ sử dụng được 1 người dùng
- Run Level 2 (init 2) : chế độ đa người dùng nhưng không có dịch vụ NFS
- Run Level 3 (init 3) : chế độ đa người dùng, có đầy đủ dịch vụ, không có đồ họa
- Run Level 4 (init 4) : chưa được sử dụng
- Run Level 5 (init 5) : chế độ đồ họa
- Run Level 6 (init 6) : khởi động lại máy

> **Lưu ý cập nhật:** Ubuntu hiện đại (từ khi chuyển sang `systemd` thay cho SysV init) dùng khái niệm **target** thay vì runlevel thuần túy (ví dụ `multi-user.target` tương đương runlevel 3, `graphical.target` tương đương runlevel 5). Hệ thống vẫn giữ lệnh `init <số>` để tương thích ngược, nhưng cách quản lý hiện đại là qua `systemctl` (xem mục 26).

## 16. Các lệnh xem thông tin hệ thống

### Xem thông tin RAM

Xem tổng dung lượng, dung lượng hiện tại đang dùng, dung lượng còn trống. Có 2 lệnh đó là:

```bash
cat /proc/meminfo
```

  `cat` : để đọc nội dung file text

  `/proc/meminfo` : đây là đường dẫn tuyệt đối tới file chứa thông tin RAM có tên là meminfo

```bash
free [option]
```

Option:

| Option | chức năng |
| --- | --- |
| `-b` | hiển thị theo bytes |
| `-k` | hiển thị theo kilobytes |
| `-m` | hiển thị theo megabytes |
| `-g` | hiển thị theo gigabytes |
| `--tera` | hiển thị theo terabytes |
| `-h` | hiển thị theo kiểu tự động gom theo khối dữ liệu |

> `free` chỉ cho một "lát cắt" tức thời tại thời điểm gõ lệnh. Khi cần theo dõi **RAM/CPU/tiến trình biến động liên tục theo thời gian** (ví dụ để phát hiện tiến trình đang rò rỉ bộ nhớ hoặc gây nghẽn CPU), xem [Mục 33 — `vmstat`](#33-vmstat--theo-dõi-bộ-nhớ-và-cpu-theo-thời-gian) ở cuối tài liệu.

### Xem thông tin CPU

Cú pháp:

```bash
cat /proc/cpuinfo
```

### Hiển thị thông tin kernel

Hiển thị đầy đủ thông tin kernel

```bash
uname -a
```

Hiển thị thông tin kernel ngắn gọn

```bash
uname -r
```

### Xem dung lượng ổ cứng

Xem dung lượng ổ cứng đã dùng và còn trống bao nhiêu

```bash
df -h
```

- `-h` : in kích thước mà người dùng có thể đọc

### Xem thông tin tiến trình

```bash
top
```

### Xem dung lượng thư mục

```bash
du [option] [đường dẫn thư mục]
```

Option:

- `-s` : xuất kết quả theo summarize (tổng dung lượng)
- `-h` : in kích thước mà người dùng có thể đọc được

Ví dụ: xem dung lượng của thư mục `/etc`

```bash
du -sh /etc
```

### Xem tên server

```bash
hostname
```

### Xem địa chỉ IP hiện tại

Cài công cụ liên quan đến mạng

```bash
sudo apt install net-tools
```

```bash
ifconfig
```

## 17. Các lệnh thay đổi quyền, người, User và Group trong Linux

### Thay đổi quyền truy xuất trên thư mục/tệp tin

Cú pháp:

```bash
chmod [option] Mode file
```

Option:

- `-R` : áp dụng đối với thư mục làm cho lệnh `chmod` có tác dụng trên cả các thư mục con

Mode : quyền truy xuất mới trên tệp tin

- `u` : đại diện cho quyền của người sở hữu (owner)
- `g` : đại diện cho quyền của nhóm (group)
- `o` : đại diện cho quyền của mọi người dùng khác (others)
- `a` : đại diện cho tất cả (all = u+g+o)

Ký tự:

- `+` có nghĩa gán thêm quyền
- `-` có nghĩa rút bớt quyền
- `=` có nghĩa là gán (thay thế toàn bộ quyền cũ bằng quyền mới)

Ví dụ:

- `g+w` : thêm quyền ghi cho nhóm
- `o-rwx`: loại bỏ tất cả quyền của mọi người dùng khác
- `u=rwx,g=rx,o=r` : gán quyền cụ thể cho từng đối tượng cùng lúc

Ký tự đại diện cho phép thực hiện quyền của 1 file bất kỳ

- `r` : quyền đọc
- `w` : quyền ghi
- `x` : quyền cho phép thực thi

Trong Linux, quyền đọc (r), ghi (w), và thực thi (x) của file được biểu diễn bằng số trong hệ bát phân (octal) như sau:

- r (read) = 4
- w (write) = 2
- x (execute) = 1

Khi áp dụng cho chủ sở hữu (owner), nhóm (group), và người khác (others), ta sẽ có 3 chữ số.

| Quyền (rwx) | Giá trị số | Ý nghĩa quyền |
| --- | --- | --- |
| --- | 0 | Không có quyền |
| --x | 1 | Chỉ thực thi |
| -w- | 2 | Chỉ ghi |
| -wx | 3 | Ghi + thực thi |
| r-- | 4 | Chỉ đọc |
| r-x | 5 | Đọc + thực thi |
| rw- | 6 | Đọc + ghi |
| rwx | 7 | Đọc + ghi + thực thi |

Ví dụ:

- `chmod 644 file.txt` → Owner: rw- (6), Group: r-- (4), Others: r-- (4).
- `chmod 755 file.sh` → Owner: rwx (7), Group: r-x (5), Others: r-x (5).

> **Bổ sung — `chown` và `chgrp`:** `chmod` chỉ đổi *quyền*, không đổi *ai sở hữu* file. Muốn đổi chủ sở hữu/nhóm sở hữu thì dùng:
>
> ```bash
> sudo chown <user>:<group> file      # đổi cả owner lẫn group
> sudo chown <user> file              # chỉ đổi owner
> sudo chgrp <group> file             # chỉ đổi group
> sudo chown -R <user>:<group> thumuc # áp dụng đệ quy cho thư mục con
> ```
>
> **Bổ sung — quyền đặc biệt (SUID, SGID, sticky bit):** ngoài `rwx` cơ bản áp dụng cho owner/group/others, Linux còn có 3 loại quyền đặc biệt (đã giới thiệu khái niệm ở tài liệu File System, ở đây bổ sung lệnh cụ thể):
>
> - **SUID (set user ID)** — khi chạy file, tiến trình chạy với quyền của **owner** (chủ sở hữu file) thay vì quyền của người đang chạy nó. Thường thấy ở lệnh `passwd` (user thường vẫn đổi được mật khẩu vì `passwd` chạy với quyền root nhờ SUID).
>
>   ```bash
>   chmod u+s tenfile        # symbolic mode
>   chmod 4755 tenfile        # numeric mode — chữ số 4 ở đầu là bật SUID
>   ```
>
> - **SGID (set group ID)** — tương tự SUID nhưng áp dụng theo **group**; nếu đặt trên thư mục, file mới tạo trong thư mục đó sẽ tự động thuộc cùng group với thư mục cha (hữu ích khi nhiều user cùng làm chung 1 project).
>
>   ```bash
>   chmod g+s thumuc
>   chmod 2755 thumuc          # chữ số 2 ở đầu là bật SGID
>   ```
>
> - **Sticky bit** — thường đặt trên thư mục dùng chung (điển hình là `/tmp`): dù thư mục cho phép mọi người `write`, chỉ **chủ sở hữu của từng file** (hoặc root) mới được xóa file đó, người khác không thể xóa file của nhau dù có quyền ghi vào thư mục.
>
>   ```bash
>   chmod +t thumuc
>   chmod 1777 thumuc          # chữ số 1 ở đầu là bật sticky bit
>   ```
>
> Khi dùng `ls -l`, các quyền đặc biệt này hiển thị thay cho ký tự `x` ở đúng vị trí: `s` (SUID/SGID) hoặc `t` (sticky bit) — chữ thường nếu quyền thực thi `x` gốc vẫn còn, chữ hoa (`S`/`T`) nếu vị trí `x` gốc không có.

---

### User và Group

#### User

Có 2 loại:

- **user hệ thống** (system user): dùng để thực thi các module, service, script cần thiết phục vụ cho HĐH (ví dụ `www-data`, `sshd`, `root`). Thường có UID trong khoảng 1–999 (tùy distro), không dùng để đăng nhập tương tác.
- **user người dùng** (regular user): tài khoản để login và sử dụng HĐH. Trong nhóm này gồm:
  - **superuser** (root, uid = 0): toàn quyền trên hệ thống.
  - **regular user**: tài khoản thường, quyền giới hạn theo phân quyền file/thư mục.

##### Đặc điểm của user

- Tên mỗi user là duy nhất, chỉ có thể đặt bằng chữ thường (không dùng chữ hoa, không dùng ký tự đặc biệt hay khoảng trắng).
- User có username và password (password được mã hóa, lưu ở `/etc/shadow`, không lưu trực tiếp ở `/etc/passwd`).
- Mỗi user có 1 mã định danh duy nhất **UID** (User ID).
- Mỗi user có thể thuộc về nhiều nhóm: 1 nhóm chính (**primary group** — GID chính) và nhiều nhóm phụ (**secondary/supplementary groups**).
- Tài khoản superuser (root) có UID = GID = 0.

##### File `/etc/passwd`

Lưu thông tin cơ bản của tất cả user trên hệ thống. Mỗi dòng có cấu trúc 7 trường, phân cách bằng dấu `:`

```text
username:password:UID:GID:comment:home_dir:shell
```

Ví dụ:

```text
vana:x:1001:1001:Ngo Van A:/home/vana:/bin/bash
```

Giải thích từng trường:

| Trường | Ý nghĩa |
| --- | --- |
| `username` | Tên đăng nhập |
| `password` | Luôn là `x` — nghĩa là mật khẩu thật được lưu ở `/etc/shadow`, không nằm ở đây |
| `UID` | Mã định danh người dùng |
| `GID` | Mã định danh nhóm chính (primary group) của user |
| `comment` | Thông tin bổ sung (họ tên, phòng ban...), còn gọi là trường GECOS |
| `home_dir` | Đường dẫn thư mục cá nhân |
| `shell` | Shell mặc định khi đăng nhập (vd `/bin/bash`, hoặc `/usr/sbin/nologin` nếu không cho login) |

##### File `/etc/shadow`

Lưu thông tin mật khẩu đã mã hóa và các chính sách liên quan đến mật khẩu. File này **chỉ root mới đọc được** (bảo mật hơn `/etc/passwd`, vốn ai cũng đọc được). Cấu trúc mỗi dòng gồm 9 trường:

```text
username:password_hash:last_change:min:max:warn:inactive:expire:reserved
```

| Trường | Ý nghĩa |
| --- | --- |
| `username` | Tên đăng nhập |
| `password_hash` | Mật khẩu đã băm (hash); nếu là `!` hoặc `*` nghĩa là tài khoản bị khóa/không thể login bằng password |
| `last_change` | Số ngày kể từ 1/1/1970 tới lần đổi mật khẩu gần nhất |
| `min` | Số ngày tối thiểu giữa 2 lần đổi mật khẩu |
| `max` | Số ngày tối đa mật khẩu có hiệu lực trước khi bắt buộc đổi |
| `warn` | Số ngày cảnh báo trước khi mật khẩu hết hạn |
| `inactive` | Số ngày cho phép sau khi hết hạn mà vẫn được login trước khi khóa hẳn |
| `expire` | Ngày tài khoản hết hiệu lực (tính từ 1/1/1970) |
| `reserved` | Trường dự phòng, thường để trống |

#### Group

- Nhóm (group) là tập hợp nhiều user. Mỗi nhóm có tên duy nhất và có 1 mã định danh duy nhất (**GID**).
- Khi tạo 1 user (không dùng option `-g`) thì mặc định 1 group trùng tên user sẽ được tạo ra và gán làm primary group (gọi là **UPG – User Private Group**).
- Có 2 khái niệm cần phân biệt:
  - **Primary group**: nhóm chính, mỗi user chỉ có 1 primary group (ghi trong `/etc/passwd`).
  - **Secondary group**: các nhóm phụ, 1 user có thể thuộc nhiều secondary group cùng lúc (ghi trong `/etc/group`).

##### File `/etc/group`

Lưu thông tin các nhóm trên hệ thống. Cấu trúc mỗi dòng gồm 4 trường:

```text
group_name:password:GID:member_list
```

Ví dụ:

```text
serveradmin:x:1002:vana,vanb,vanc
```

| Trường | Ý nghĩa |
| --- | --- |
| `group_name` | Tên nhóm |
| `password` | Thường là `x` (mật khẩu nhóm hầu như không dùng nữa) |
| `GID` | Mã định danh nhóm |
| `member_list` | Danh sách username là thành viên phụ (secondary member) của nhóm, cách nhau bằng dấu `,` |

#### Các lệnh

##### Tạo user

Cú pháp:

```bash
sudo useradd [option] <username>
```

Option:

- `-c "thông tin người dùng"` : ghi chú thông tin (trường comment/GECOS)
- `-d <thư mục cá nhân>` : chỉ định home directory
- `-m` : tạo thư mục cá nhân (home directory) nếu chưa tồn tại
- `-g <nhóm>` : chỉ định primary group
- `-G <nhóm1>,<nhóm2>` : chỉ định thêm các secondary group
- `-s <shell>` : chỉ định shell đăng nhập, ví dụ `/bin/bash`
- `-u <uid>` : chỉ định UID cụ thể thay vì để hệ thống tự cấp

Ví dụ:

```bash
sudo useradd -m -c "Ngo Thanh Tan - Server Admin" -g serveradmin vana
```

> Sau khi `useradd`, user chưa có mật khẩu — cần đặt bằng `sudo passwd vana`.

##### Thay đổi thông tin cá nhân

Cú pháp:

```bash
sudo usermod [option] <username>
```

Option:

- Phần lớn các option giống `useradd` (`-c`, `-d`, `-g`, `-G`, `-s`, `-u`)
- `-l <ten_moi>` : đổi tên đăng nhập (login name)
- `-L` : khóa tài khoản (lock) — tương đương `passwd -l`
- `-U` : mở khóa tài khoản (unlock) — tương đương `passwd -u`
- `-aG <nhom>` : **thêm** user vào 1 secondary group mà **không** bị xóa khỏi các group phụ khác (lưu ý: nếu dùng `-G` mà không có `-a`, toàn bộ secondary group cũ sẽ bị ghi đè)

Ví dụ: chuyển vana từ nhóm serveradmin sang nhóm kinhdoanh (đổi **primary group**)

```bash
sudo usermod -g kinhdoanh vana
```

Ví dụ: thêm vana vào nhóm kinhdoanh nhưng vẫn giữ nhóm serveradmin (thêm **secondary group**)

```bash
sudo usermod -aG kinhdoanh vana
```

##### Xóa người dùng

Cú pháp:

```bash
sudo userdel [option] <username>
```

Option:

- `-r` : xóa luôn home directory và mail spool của user (nếu không dùng `-r`, thư mục cá nhân vẫn còn sau khi xóa user)

Ví dụ:

```bash
sudo userdel -r vana
```

##### Khóa/Mở khóa người dùng

Cú pháp:

```bash
sudo passwd -l <username>   # khóa (lock) tài khoản
sudo passwd -u <username>   # mở khóa (unlock) tài khoản
```

> Cơ chế: `passwd -l` thêm ký tự `!` vào trước password hash trong `/etc/shadow`, khiến việc xác thực bằng mật khẩu thất bại. `passwd -u` sẽ gỡ ký tự `!` đó ra.

##### Tạo nhóm

Cú pháp:

```bash
sudo groupadd [option] <tên_nhóm>
```

Option:

- `-g <gid>` : chỉ định GID cụ thể thay vì để hệ thống tự cấp
- `-r` : tạo group hệ thống (system group)

Ví dụ:

```bash
sudo groupadd kinhdoanh
```

##### Xóa nhóm

Cú pháp:

```bash
sudo groupdel <tên_nhóm>
```

> Lưu ý: không thể xóa nhóm nếu nhóm đó đang là **primary group** của một user nào đó — phải đổi primary group của user đó trước.

##### Chỉnh sửa GID

Cú pháp:

```bash
sudo groupmod -g <gid_moi> <tên_nhóm>
```

Ví dụ: đổi GID của nhóm `kinhdoanh` thành 2000

```bash
sudo groupmod -g 2000 kinhdoanh
```

##### Đổi tên nhóm

Cú pháp:

```bash
sudo groupmod -n <ten_moi> <ten_cu>
```

Ví dụ:

```bash
sudo groupmod -n kinhdoanh_mien_bac kinhdoanh
```

##### Xem thông tin về User và Group

```bash
id vana                 # xem UID, GID, primary group + tất cả secondary group của vana
groups vana              # xem tất cả nhóm mà vana là thành viên
whoami                   # xem user hiện tại đang đăng nhập
who                      # xem các user đang đăng nhập vào hệ thống
w                        # giống who nhưng có thêm thông tin đang làm gì
getent passwd vana       # tra thông tin user vana trong /etc/passwd (kể cả khi dùng LDAP/NIS)
getent group kinhdoanh   # tra thông tin nhóm kinhdoanh trong /etc/group
cat /etc/passwd          # xem toàn bộ danh sách user
cat /etc/group           # xem toàn bộ danh sách nhóm
compgen -u               # liệt kê tất cả username trên hệ thống (bash)
```

## 18. Cấu hình mạng trong Linux

### Các file cấu hình network

- `/etc/hosts` : dùng phân giải hostname không thể phân giải được. Có thể dùng thay DNS trong hệ thống mạng LAN

  - Có thể thiết lập 1 địa chỉ IP để làm phân giải 1 tên miền, làm trang web truy cập bằng IP đó

- `/etc/resolv.conf` : chỉ định DNS server để phân giải tên miền

### Các lệnh network

#### Xem địa chỉ IP

```bash
ifconfig
```

Hoặc

```bash
ip addr
```

> **Lưu ý:** `ifconfig`, `route` thuộc gói `net-tools` — bộ công cụ này đã **deprecated** (không còn phát triển) từ nhiều năm nay. Các bản Ubuntu hiện đại khuyến nghị dùng bộ công cụ `iproute2` (`ip addr`, `ip route`, `ip link`) thay thế. `ifconfig`/`route` vẫn hoạt động nếu cài `net-tools` nên phần lớn tài liệu cũ (kể cả bên dưới) vẫn dùng được, nhưng nên làm quen dần với `ip`.

#### Tắt mở card mạng

Bật card mạng

```bash
sudo ifconfig [tên card] up
```

Tắt card mạng

```bash
sudo ifconfig [tên card] down
```

Cách tương đương bằng `ip` (khuyến nghị):

```bash
sudo ip link set [tên card] up
sudo ip link set [tên card] down
```

#### Khởi động dịch vụ

- `#service network restart`

- `#/etc/init.d/network restart`

- `#systemctl restart network.service`

#### Xem thông tin gateway

```bash
route
```

Cách tương đương bằng `ip` (khuyến nghị):

```bash
ip route
```

## 19. Cấu hình địa chỉ IP tĩnh tạm thời

Cú pháp:

```bash
ifconfig <tên_card_mạng> <ip> netmask <netmask> up
```

Ví dụ:

```bash
sudo ifconfig eth0 192.168.1.100 netmask 255.255.255.0 up
```

> Lưu ý: việc cấu hình địa chỉ IP tĩnh bằng `ifconfig` chỉ có hiệu lực tạm thời và sẽ bị mất sau khi khởi động lại hệ thống. Để cấu hình vĩnh viễn, cần phải sửa file cấu hình hệ thống tương ứng, chẳng hạn như `/etc/netplan/`

## 20. Cài đặt ứng dụng trên Ubuntu

### Tải các ứng dụng, môi trường được quản lý từ `apt`

Trước tiên cần cập nhật hệ thống:

```bash
sudo apt update
sudo apt upgrade
```

Sử dụng lệnh:

```bash
sudo apt install <tên_ứng_dụng/môi trường>
```

> `apt` và `apt-get` gần như tương đương nhau (`apt-get install` cũng hoạt động y hệt), nhưng `apt` là lệnh mới hơn, gọn hơn, được khuyến nghị cho người dùng thông thường (có progress bar rõ ràng hơn). `apt-get`/`apt-cache` vẫn hữu ích khi viết script vì output ổn định hơn qua các phiên bản.

### Cài đặt từ file `.deb`

Tải file về:

```bash
wget -O <đường dẫn lưu file> <URL_ứng_dụng>
```

> Đường dẫn lưu file có thể được chỉ định cụ thể hoặc không cần chỉ định nếu đang đứng tại vị trí muốn lưu file.

Cài đặt file đã tải về:

```bash
sudo dpkg -i <đường dẫn đến file/tên_file.deb>
```

> Đường dẫn đến file có thể được chỉ định cụ thể hoặc không cần chỉ định nếu đang đứng tại vị trí muốn lưu file, lúc này chỉ cần chỉ định tên file.deb

Nếu cần cài đặt các gói phụ thuộc bị thiếu

```bash
sudo apt install -f
```

Hoặc sau khi tải 1 file.deb từ web, đúp chuột để cài đặt và chọn `Software Install` để cài đặt

Để xóa 1 ứng dụng được cài bằng file.deb, dùng **tên gói (package name)** đã được cài — không phải tên file `.deb`:

```bash
sudo dpkg -r <tên_gói>
```

> Ví dụ: nếu đã cài từ file `google-chrome-stable_current_amd64.deb`, thì tên gói thực tế là `google-chrome-stable`, lệnh gỡ đúng là `sudo dpkg -r google-chrome-stable`. Muốn biết chính xác tên gói đã cài, dùng `dpkg -l | grep <từ khóa>`.

Hoặc

```bash
sudo apt remove <tên ứng dụng>
```

## 21. Cài đặt bộ công cụ để biên dịch C/C++

```bash
sudo apt update
sudo apt install build-essential
```

Kiểm tra đã cài đặt thành công chưa:

```bash
gcc --version

g++ --version

gdb --version
```

Code C/C++ như bình thường

Biên dịch file code:

```bash
g++ <file_code.cpp> -o <file_thực_thi>
```

- Biên dịch thành công sẽ ra được file thực thi có màu xanh lá cây

Để chạy file thực thi

```bash
./<file_thực_thi>
```

Biên dịch nhiều file.cpp cùng lúc

```bash
g++ *.cpp -o <file_thực_thi>
```

## 22. Cài đặt môi trường python3

```bash
sudo apt install python3
```

Kiểm tra đã cài môi trường thành công chưa

```bash
python3 --version
```

## 23. Lệnh `find` — tìm kiếm file và thư mục

Khác với `grep` (tìm theo **nội dung bên trong** file), lệnh `find` dùng để tìm **file/thư mục** dựa trên tên, loại, kích thước, thời gian sửa đổi, v.v.

Cú pháp:

```bash
find <đường_dẫn_bắt_đầu> [option] [tiêu_chí]
```

Option/tiêu chí thường dùng:

- `-name "mẫu"` : tìm theo tên (phân biệt hoa thường), hỗ trợ wildcard `*`, `?`
- `-iname "mẫu"` : giống `-name` nhưng không phân biệt hoa thường
- `-type f` : chỉ tìm file thường (`d` = thư mục, `l` = symbolic link)
- `-size +100M` : tìm file lớn hơn 100MB (`-` là nhỏ hơn, không dấu là bằng)
- `-mtime -7` : tìm file được sửa đổi trong vòng 7 ngày gần đây
- `-maxdepth n` : giới hạn độ sâu tìm kiếm (chỉ tìm trong n cấp thư mục)
- `-exec <lệnh> {} \;` : thực thi một lệnh khác lên từng kết quả tìm được

Ví dụ:

```bash
find . -name "*.log"                     # tìm mọi file .log trong thư mục hiện tại và các thư mục con
find /home/user -type d -iname "project*"  # tìm thư mục có tên bắt đầu bằng "project" (không phân biệt hoa/thường)
find . -type f -size +50M                # tìm các file lớn hơn 50MB
find . -name "*.tmp" -exec rm {} \;      # tìm và xóa tất cả file .tmp
find . -mtime -1                         # tìm file/thư mục thay đổi trong 24h qua
```

> Mẹo: kết hợp `find` với `xargs` khi cần xử lý số lượng file lớn, ví dụ: `find . -name "*.txt" | xargs wc -l`.

## 24. SSH, SCP, RSYNC — làm việc với máy từ xa

Đây là nhóm lệnh dùng thường xuyên khi làm việc với thiết bị nhúng/server qua kết nối mạng (ví dụ SSH vào Raspberry Pi).

### `ssh` — kết nối shell từ xa

Cú pháp:

```bash
ssh <user>@<địa_chỉ_ip_hoặc_hostname>
```

Ví dụ:

```bash
ssh pi@192.168.1.50          # đăng nhập vào Raspberry Pi qua SSH
ssh -p 2222 pi@192.168.1.50  # chỉ định port khác (mặc định SSH dùng port 22)
```

Một số option hữu ích:

- `-p <port>` : chỉ định cổng kết nối (mặc định 22)
- `-i <đường_dẫn_key>` : chỉ định private key dùng để xác thực thay vì mật khẩu
- `-X` hoặc `-Y` : forward giao diện đồ họa (X11 forwarding)

### SSH key — đăng nhập không cần mật khẩu

```bash
ssh-keygen -t ed25519 -C "ghi_chú_của_key"   # tạo cặp khóa (public/private key)
ssh-copy-id <user>@<địa_chỉ_ip>              # copy public key sang máy remote để login không cần mật khẩu
```

### `scp` — copy file qua SSH

Cú pháp:

```bash
scp [option] <nguồn> <đích>
```

Ví dụ:

```bash
scp file.txt pi@192.168.1.50:/home/pi/                 # copy file từ máy local lên Raspberry Pi
scp pi@192.168.1.50:/home/pi/log.txt ./                 # copy file từ Raspberry Pi về máy local
scp -r myfolder/ pi@192.168.1.50:/home/pi/myfolder      # copy cả thư mục (-r đệ quy)
```

### `rsync` — đồng bộ file/thư mục hiệu quả hơn `scp`

`rsync` chỉ truyền phần dữ liệu thay đổi, nên nhanh hơn `scp` nhiều khi đồng bộ lại thư mục lớn (ví dụ đẩy code lên RPi nhiều lần trong quá trình phát triển).

Cú pháp:

```bash
rsync [option] <nguồn> <đích>
```

Ví dụ:

```bash
rsync -avz ./myproject/ pi@192.168.1.50:/home/pi/myproject/
```

- `-a` : chế độ archive, giữ nguyên quyền, thời gian, symlink, v.v.
- `-v` : verbose, hiển thị chi tiết
- `-z` : nén dữ liệu khi truyền (tiết kiệm băng thông)
- `--delete` : xóa ở đích những file không còn tồn tại ở nguồn (đồng bộ 2 chiều về nội dung)

## 25. Quản lý tiến trình (process)

### Xem tiến trình đang chạy

```bash
ps aux            # liệt kê toàn bộ tiến trình đang chạy trên hệ thống
ps aux | grep nginx   # lọc ra tiến trình có tên nginx
top                # xem tiến trình theo thời gian thực, sắp xếp theo CPU/RAM (đã có ở mục 16)
htop               # phiên bản giao diện đẹp hơn của top (cần cài: sudo apt install htop)
```

### Chạy tiến trình nền và quản lý job

```bash
long_command &     # thêm & để chạy lệnh ở chế độ nền (background), trả lại quyền điều khiển terminal ngay
jobs               # liệt kê các job đang chạy nền trong phiên terminal hiện tại
fg %1              # đưa job số 1 trở lại chạy nền trước (foreground)
bg %1              # tiếp tục chạy job số 1 ở chế độ nền sau khi bị dừng (Ctrl+Z)
Ctrl + Z           # tạm dừng (suspend) tiến trình đang chạy ở foreground
nohup long_command &   # chạy lệnh ở nền và không bị dừng khi đóng terminal/mất kết nối SSH
```

> Với các tác vụ chạy dài trên Raspberry Pi qua SSH (ví dụ build Yocto), `nohup ... &` hoặc dùng `tmux`/`screen` (terminal đa phiên, giữ session sống ngay cả khi mất kết nối SSH) sẽ hữu ích hơn nhiều so với chạy trực tiếp.

### Dừng/tắt tiến trình

```bash
kill <PID>          # gửi tín hiệu TERM (yêu cầu tiến trình tự thoát an toàn)
kill -9 <PID>        # gửi tín hiệu KILL (buộc tắt ngay lập tức, dùng khi kill thường không có tác dụng)
killall <tên_lệnh>   # tắt tất cả tiến trình theo tên (thay vì phải tìm PID)
pkill <mẫu_tên>      # tương tự killall nhưng hỗ trợ pattern
```

> Nên ưu tiên dùng `kill` (TERM) trước, chỉ dùng `kill -9` khi tiến trình không phản hồi, vì `-9` không cho tiến trình kịp dọn dẹp (lưu file, đóng kết nối...) trước khi bị tắt.
>
> Các lệnh trên (`ps`, `kill`,...) cho biết tiến trình **đang tồn tại** và **trạng thái** của nó, nhưng không cho biết tiến trình đang gọi những syscall/thư viện nào bên trong. Khi cần "nhìn xuyên" vào tiến trình để debug (ví dụ chương trình bị treo không rõ lý do, hoặc muốn xem nó mở file/socket nào), dùng `strace`/`ltrace` — xem [Mục 34](#34-strace-và-ltrace--theo-dõi-system-call-và-thư-viện-call-của-tiến-trình) ở cuối tài liệu.

## 26. Quản lý dịch vụ với `systemctl` và xem log với `journalctl`

Ubuntu hiện đại dùng `systemd` để quản lý các dịch vụ (service) chạy nền — đây là công cụ sẽ dùng rất nhiều khi làm embedded Linux/Yocto (quản lý service tự viết chạy trên board).

### `systemctl`

```bash
sudo systemctl start <tên_service>      # khởi động service
sudo systemctl stop <tên_service>       # dừng service
sudo systemctl restart <tên_service>    # khởi động lại service
sudo systemctl status <tên_service>     # xem trạng thái hiện tại của service
sudo systemctl enable <tên_service>     # cho service tự khởi động cùng hệ thống
sudo systemctl disable <tên_service>    # tắt tự khởi động cùng hệ thống
systemctl list-units --type=service     # liệt kê toàn bộ service đang có trên hệ thống
```

Ví dụ:

```bash
sudo systemctl status ssh      # kiểm tra dịch vụ SSH có đang chạy không
sudo systemctl enable ssh      # đảm bảo SSH tự chạy mỗi khi Raspberry Pi khởi động
```

### `journalctl` — xem log hệ thống

```bash
journalctl -u <tên_service>       # xem log của một service cụ thể
journalctl -u <tên_service> -f    # theo dõi log theo thời gian thực (giống tail -f)
journalctl -xe                    # xem log gần nhất kèm giải thích lỗi (hữu ích khi debug)
journalctl --since "10 min ago"   # xem log trong 10 phút gần nhất
```

## 27. Biến môi trường và `PATH`

### Xem và thiết lập biến môi trường

```bash
env                     # liệt kê toàn bộ biến môi trường hiện tại
echo $PATH               # xem giá trị của biến PATH
export TEN_BIEN=gia_tri  # thiết lập một biến môi trường (chỉ có hiệu lực trong phiên terminal hiện tại)
```

### `PATH` là gì?

`PATH` là một biến môi trường chứa danh sách các thư mục mà hệ thống sẽ tìm khi ta gõ tên một lệnh (ví dụ `ls`, `python3`) mà không chỉ rõ đường dẫn đầy đủ. Đây là lý do vì sao gõ `python3` chạy được ngay mà không cần gõ `/usr/bin/python3`.

```bash
echo $PATH
# /usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin
```

Muốn thêm một thư mục vào `PATH` (ví dụ thư mục chứa toolchain tự cài), thêm dòng sau vào cuối file `~/.bashrc`:

```bash
export PATH=$PATH:/đường/dẫn/thư/mục/mới
```

Sau khi sửa `~/.bashrc`, cần chạy lệnh sau để áp dụng ngay mà không cần mở terminal mới:

```bash
source ~/.bashrc
```

### File cấu hình shell hay gặp

- `~/.bashrc` : chạy mỗi khi mở một terminal mới (non-login shell) — nơi thường đặt alias, PATH, biến môi trường cá nhân
- `~/.profile` hoặc `~/.bash_profile` : chạy khi đăng nhập (login shell)
- `/etc/environment` : biến môi trường áp dụng cho toàn hệ thống, mọi user

## 28. `alias` và lịch sử lệnh (`history`)

### `alias` — đặt lệnh tắt cho câu lệnh dài

```bash
alias ll='ls -lah'                 # tạo alias tạm thời, chỉ có hiệu lực trong phiên hiện tại
unalias ll                          # gỡ alias
```

Muốn alias có hiệu lực vĩnh viễn, thêm dòng `alias ...` vào cuối file `~/.bashrc` rồi chạy `source ~/.bashrc`.

Ví dụ vài alias hay dùng:

```bash
alias ll='ls -lah'
alias gs='git status'
alias ..='cd ..'
```

### `history` — xem lại các lệnh đã gõ

```bash
history            # liệt kê lịch sử các lệnh đã dùng
history 20         # chỉ hiển thị 20 lệnh gần nhất
!123               # chạy lại lệnh có số thứ tự 123 trong history
!!                 # chạy lại lệnh vừa gõ trước đó
Ctrl + R           # tìm kiếm ngược trong lịch sử lệnh (gõ từ khóa, nhấn Ctrl+R liên tục để lướt kết quả)
```

## 29. Trình soạn thảo `nano`

Bên cạnh `vi`/`vim` (mục 11), `nano` là một trình soạn thảo terminal khác **dễ dùng hơn cho người mới** vì các phím tắt được hiển thị sẵn ở cuối màn hình, không cần nhớ chế độ (mode) như `vi`.

Cú pháp:

```bash
nano <tên_file>
```

Một số phím tắt hay dùng (`^` nghĩa là `Ctrl`):

- `Ctrl + O` : lưu file (Write Out)
- `Ctrl + X` : thoát nano
- `Ctrl + K` : cắt (cut) cả dòng hiện tại
- `Ctrl + U` : dán (paste) lại dòng vừa cắt
- `Ctrl + W` : tìm kiếm trong file

> Gợi ý: khi mới làm quen Linux, có thể dùng `nano` cho các tác vụ sửa file cấu hình nhanh, rồi học `vi`/`vim` dần sau vì `vi` gần như luôn có sẵn trên mọi hệ thống Linux/embedded kể cả bản tối giản, còn `nano` đôi khi không được cài mặc định.
>
> Một lựa chọn khác nếu cần **giao diện đồ họa** (không phải terminal thuần) để sửa file nhanh: `gedit` (trình soạn thảo văn bản mặc định trên GNOME/Ubuntu Desktop). Chỉ dùng được khi có màn hình desktop, không dùng được khi làm việc qua SSH thuần terminal (khác với `vi`/`nano`) — vì vậy `vi`/`nano` vẫn là lựa chọn chính khi làm việc với Raspberry Pi qua SSH.

## 30. Cài đặt Visual Studio Code, Git và tích hợp với GCC

### 30.1. Cài đặt Git và các gói phát triển cơ bản

Trước khi bắt đầu 1 project, nên cập nhật hệ thống và cài sẵn các gói nền tảng thường dùng trong 1 lệnh:

```bash
sudo apt update
sudo apt upgrade -y
sudo apt install -y git build-essential python3 python3-pip
```

- `git`: công cụ quản lý phiên bản mã nguồn (version control).
- `build-essential`: gồm `gcc`, `g++`, `make` và các thư viện cần thiết để biên dịch C/C++ (xem chi tiết ở mục 21).
- `python3`, `python3-pip`: môi trường Python3 và trình quản lý gói của nó (xem chi tiết ở mục 22).

### 30.2. Cài đặt Visual Studio Code

VS Code không có sẵn trong kho `apt` mặc định của Ubuntu, cần tải bản cài đặt `.deb` từ trang chủ Microsoft:

1. Truy cập trang chủ VS Code, chọn tải bản `.deb` cho Ubuntu/Debian.
2. Cài đặt file `.deb` vừa tải (xem lại cú pháp `dpkg -i` ở mục 20):

   ```bash
   sudo apt install -f
   sudo dpkg -i code_*.deb
   ```

   Hoặc đơn giản hơn: nhấp đúp vào file `.deb` vừa tải trong trình quản lý file đồ họa và chọn cài đặt.

3. Sau khi cài xong, có thể mở VS Code bằng lệnh `code` ngay trong Terminal:

   ```bash
   code .              # mở VS Code ngay tại thư mục hiện tại làm workspace (rất hay dùng)
   code tenfile.c      # mở thẳng 1 file cụ thể trong VS Code
   code                # mở VS Code không kèm thư mục/file nào
   ```

### 30.3. VS Code Terminal tích hợp (Integrated Terminal)

VS Code có sẵn 1 terminal tích hợp ngay trong cửa sổ editor, giúp gõ lệnh (`gcc`, `chmod`, `./chương_trình`,...) mà không cần chuyển sang cửa sổ Terminal riêng.

- Mở bằng menu `Terminal > New Terminal`, hoặc phím tắt `` Ctrl + ` `` (Ctrl + dấu backtick).
- Terminal tích hợp mặc định mở ngay tại thư mục gốc của workspace đang mở, hoạt động y hệt terminal thông thường.

### 30.4. Cài extension C/C++ cho VS Code

Vào tab **Extensions** (biểu tượng ô vuông ở thanh bên trái, hoặc `Ctrl+Shift+X`), tìm và cài extension **C/C++** (do Microsoft phát hành). Extension này cung cấp:

- Syntax highlighting (tô màu cú pháp) cho file `.c`/`.h`.
- IntelliSense: gợi ý code, xem nhanh khai báo hàm/biến khi di chuột qua.

### 30.5. Tự động hóa biên dịch bằng `tasks.json`

Thay vì phải gõ tay lệnh `gcc` mỗi lần muốn build, VS Code cho phép định nghĩa 1 **build task** để bấm `Ctrl+Shift+B` là tự động biên dịch.

Cách tạo: mở Command Palette (`Ctrl+Shift+P`), gõ `Tasks: Configure Default Build Task`, chọn `C/C++: gcc build active file` (nếu đã cài extension C/C++) — VS Code sẽ tự sinh ra file `.vscode/tasks.json` trong thư mục project. Có thể chỉnh sửa file này thủ công, ví dụ:

```json
{
    "version": "2.0.0",
    "tasks": [
        {
            "label": "build",
            "type": "shell",
            "command": "gcc",
            "args": ["-Wall", "-Wextra", "${file}", "-o", "${fileDirname}/${fileBasenameNoExtension}"],
            "group": {
                "kind": "build",
                "isDefault": true
            }
        }
    ]
}
```

- `${file}`: đường dẫn đầy đủ tới file đang mở.
- `${fileDirname}`: thư mục chứa file đang mở.
- `${fileBasenameNoExtension}`: tên file không kèm đuôi (ví dụ `main.c` → `main`) — dùng làm tên file thực thi đầu ra.
- `"group": { "kind": "build", "isDefault": true }`: đánh dấu đây là build task mặc định, để phím tắt `Ctrl+Shift+B` tự động chạy task này mà không cần chọn thêm.

Sau khi cấu hình xong, mỗi lần sửa code chỉ cần nhấn `Ctrl+Shift+B` — VS Code sẽ chạy `gcc` và hiển thị lỗi biên dịch (nếu có) ngay trong tab **Problems**, không cần rời khỏi editor để xem lỗi trên terminal.

> Đây là cách hữu ích để tăng tốc vòng lặp sửa-biên dịch-chạy khi code C trên VS Code, nhưng với project có nhiều file (`.c`/`.h`), nên chuyển sang dùng Makefile (xem 9 bài Makefile riêng) thay vì `tasks.json`, vì `tasks.json` phù hợp hơn cho việc build nhanh 1 file đơn lẻ.

## 31. Device node trong `/dev` và quyền truy cập driver

`/dev` chứa các **device file** (file thiết bị) — đại diện cho phần cứng trong hệ thống (xem lại khái niệm ở tài liệu File System). Khi tự viết 1 character device driver (chủ đề sẽ gặp khi học sâu hơn về embedded Linux/kernel module), cần tạo thủ công 1 device node để chương trình user-space có thể mở và giao tiếp với driver đó.

### Tạo device node bằng `mknod`

```bash
sudo mknod /dev/ten_device c so_major so_minor
```

- `c`: tạo device node kiểu **character device** (`b` nếu là **block device**, ví dụ ổ đĩa).
- `so_major`: số major — xác định driver nào sẽ xử lý request tới device node này (kernel dùng số này để tra đúng driver).
- `so_minor`: số minor — dùng để driver phân biệt nhiều thiết bị con khác nhau nếu 1 driver quản lý nhiều device.

### Cấp quyền để user thường truy cập được device node

Mặc định, device node vừa tạo thường chỉ **root** mới có quyền đọc/ghi. Muốn user thường mở và giao tiếp được với driver, cần cấp quyền:

```bash
sudo chmod 666 /dev/ten_device
```

- `666` = owner: rw-, group: rw-, others: rw- (đọc/ghi cho tất cả, không có quyền thực thi — hợp lý vì device node không phải là chương trình để chạy).

> Lưu ý: cách cấp quyền `666` thủ công này chỉ mang tính minh họa/thử nghiệm nhanh. Trong thực tế phát triển driver, quyền truy cập device node thường được cấu hình tự động và bền vững hơn thông qua **udev rules** (`/etc/udev/rules.d/`), để không phải chạy `chmod` thủ công mỗi lần khởi động lại hệ thống — đây là chủ đề sẽ gặp khi đi sâu hơn vào viết driver.

## 32. `sed` và `awk` — xử lý và biến đổi văn bản nâng cao

`grep` (mục 9) chỉ giúp **tìm** dòng chứa chuỗi. Khi cần **sửa nội dung ngay trong dòng tìm được** hoặc **trích xuất/tính toán theo cột** trong dữ liệu dạng bảng (log, file cấu hình, CSV...), cần tới `sed` và `awk`.

### 32.1. `sed` (Stream Editor) — biên tập văn bản theo dòng

`sed` đọc văn bản theo từng dòng, áp dụng 1 hoặc nhiều lệnh biên tập, rồi in kết quả ra `stdout` (mặc định **không** sửa file gốc).

Cú pháp cơ bản:

```bash
sed 'lệnh' file
```

Lệnh thay thế phổ biến nhất — `s` (substitute):

```bash
sed 's/cũ/mới/' file        # thay thế lần xuất hiện ĐẦU TIÊN của "cũ" trên MỖI dòng
sed 's/cũ/mới/g' file       # thay thế TOÀN BỘ (global) trên mỗi dòng
sed 's/cũ/mới/gi' file      # thêm 'i' để không phân biệt hoa/thường
sed '3s/cũ/mới/' file       # chỉ áp dụng cho dòng số 3
sed '2,5s/cũ/mới/g' file    # áp dụng cho khoảng dòng 2 đến 5
```

Sửa trực tiếp vào file gốc (in-place) bằng `-i`:

```bash
sed -i 's/cũ/mới/g' file          # ghi đè trực tiếp file, KHÔNG có bản sao lưu — cẩn thận
sed -i.bak 's/cũ/mới/g' file      # ghi đè nhưng tạo bản sao lưu file.bak trước khi sửa (an toàn hơn)
```

Một số lệnh `sed` hay dùng khác:

| Lệnh | Chức năng |
| --- | --- |
| `sed -n '5,10p' file` | chỉ in (print) dòng 5 đến 10, `-n` tắt in mặc định toàn bộ |
| `sed '3d' file` | xóa (delete) dòng số 3 |
| `sed '/pattern/d' file` | xóa các dòng khớp `pattern` |
| `sed -n '/start/,/end/p' file` | in các dòng nằm giữa 2 pattern `start` và `end` |
| `sed '/^$/d' file` | xóa các dòng trống |

Ví dụ thực tế — đổi tên biến trong file cấu hình (tương tự thao tác `:%s/cu/moi/gc` đã học trong `vi`, nhưng chạy được hàng loạt trên nhiều file qua terminal mà không cần mở editor):

```bash
sed -i 's/MACHINE ??= "raspberrypi3"/MACHINE ??= "raspberrypi3-64"/' conf/local.conf
```

### 32.2. `awk` — xử lý dữ liệu dạng bảng theo cột

`awk` coi mỗi dòng là một **record**, tự động tách thành các **field** (mặc định phân tách bằng khoảng trắng/tab), truy cập bằng `$1`, `$2`,... và `$0` là toàn bộ dòng.

Cú pháp cơ bản:

```bash
awk 'chương_trình' file
```

Ví dụ:

```bash
awk '{print $1}' file.txt          # in cột đầu tiên của mỗi dòng
awk '{print $1, $3}' file.txt      # in cột 1 và cột 3
awk -F':' '{print $1}' /etc/passwd # -F đổi ký tự phân tách cột thành ":" -> in ra danh sách username
awk '{print NR, $0}' file.txt      # NR = số thứ tự dòng hiện tại (Number of Record)
awk '{print NF}' file.txt          # NF = số field (cột) trên dòng hiện tại
```

Lọc theo điều kiện (kết hợp pattern + action, giống `grep` nhưng mạnh hơn vì so sánh được theo cột/số):

```bash
awk '$3 > 100 {print $1}' data.txt      # chỉ in cột 1 của các dòng có cột 3 lớn hơn 100
awk '/error/ {print}' app.log           # tương đương grep "error" app.log
awk '$1 == "root" {print $0}' /etc/passwd
```

Tính tổng/trung bình một cột — ứng dụng rất hay gặp khi phân tích log:

```bash
awk '{sum += $3} END {print "Tổng:", sum}' data.txt
awk '{sum += $3; count++} END {print "Trung bình:", sum/count}' data.txt
```

- `END { ... }`: khối lệnh chỉ chạy **một lần**, sau khi đã đọc hết toàn bộ file (ngược lại `BEGIN { ... }` chạy một lần trước khi đọc dòng đầu tiên — thường dùng để in tiêu đề hoặc khởi tạo biến).

### 32.3. So sánh nhanh khi nào dùng công cụ nào

| Nhu cầu | Công cụ phù hợp |
| --- | --- |
| Chỉ cần tìm dòng chứa chuỗi | `grep` |
| Thay thế/xóa nội dung theo dòng, theo pattern | `sed` |
| Trích xuất cột, tính toán, thống kê theo cột | `awk` |
| Cần logic phức tạp hơn (vòng lặp nhiều điều kiện lồng nhau) | Nên chuyển sang viết script Bash hoặc Python thay vì cố nhồi vào 1 dòng `awk`/`sed` |

> Ba lệnh `grep`, `sed`, `awk` thường được nối chuỗi với nhau qua pipe (`|`, xem mục 8) để lọc — sửa — trích xuất dữ liệu trong 1 lệnh duy nhất, đây là kỹ năng cực kỳ thực dụng khi phân tích log hệ thống hoặc log build Yocto.

## 33. `vmstat` — theo dõi bộ nhớ và CPU theo thời gian

`free` (mục 16) chỉ cho một "lát cắt" tại đúng thời điểm gõ lệnh. `vmstat` (Virtual Memory Statistics) cho phép xem các chỉ số bộ nhớ, tiến trình, CPU, I/O **liên tục theo khoảng thời gian lặp lại** — hữu ích để phát hiện hệ thống đang bị nghẽn ở đâu (CPU, RAM, hay đĩa).

Cài đặt (nếu chưa có, thường nằm trong gói `procps` đã cài sẵn trên Ubuntu):

```bash
sudo apt install procps
```

Cú pháp:

```bash
vmstat [tùy_chọn] [khoảng_thời_gian_giây] [số_lần_lặp]
```

Ví dụ:

```bash
vmstat            # in 1 lần duy nhất, số liệu trung bình từ lúc boot
vmstat 2          # in lại mỗi 2 giây, lặp vô hạn (Ctrl+C để dừng)
vmstat 2 5        # in mỗi 2 giây, chỉ lặp 5 lần rồi tự dừng
vmstat -a 2       # -a: hiển thị thêm bộ nhớ active/inactive
```

Ý nghĩa các cột output quan trọng nhất:

| Nhóm cột | Cột | Ý nghĩa |
| --- | --- | --- |
| `procs` | `r` | số tiến trình đang chờ chạy (runnable) — nếu liên tục lớn hơn số nhân CPU, hệ thống đang nghẽn CPU |
| `procs` | `b` | số tiến trình đang bị block (chờ I/O) |
| `memory` | `free` | bộ nhớ còn trống thực sự (KB) |
| `memory` | `buff`/`cache` | bộ nhớ dùng cho buffer/cache của kernel (không phải "mất", kernel sẽ tự giải phóng khi cần) |
| `swap` | `si`/`so` | swap in / swap out (KB/giây) — nếu 2 giá trị này liên tục khác 0, hệ thống đang thiếu RAM thật sự và phải dùng tới swap (rất chậm) |
| `io` | `bi`/`bo` | block nhận vào / gửi ra từ thiết bị khối (ổ đĩa), đơn vị block/giây |
| `cpu` | `us` | % CPU dùng cho tiến trình user-space |
| `cpu` | `sy` | % CPU dùng cho kernel (system) |
| `cpu` | `id` | % CPU rảnh (idle) |
| `cpu` | `wa` | % CPU chờ I/O (wait) — cao bất thường thường nghĩa là đĩa/thiết bị lưu trữ là điểm nghẽn |

> Trên Raspberry Pi (RAM chỉ 1GB như cấu hình bạn đang dùng), `vmstat 2` là công cụ rất hữu ích để theo dõi xem khi build hoặc chạy chương trình có bị đẩy vào swap (`si`/`so` khác 0) hay không — nếu có, đó là dấu hiệu cần tối ưu bộ nhớ hoặc giảm tải song song khi build Yocto.

## 34. `strace` và `ltrace` — theo dõi system call và thư viện call của tiến trình

`ps`/`top` (mục 25) cho biết tiến trình có đang chạy hay không, nhưng không cho biết **bên trong** nó đang làm gì ở mức syscall. `strace` và `ltrace` giải quyết đúng nhu cầu này, rất hữu ích khi debug chương trình C bị treo, bị lỗi quyền truy cập file, hoặc muốn hiểu 1 driver/thư viện hoạt động ra sao mà không có source code.

Cài đặt:

```bash
sudo apt install strace ltrace
```

### 34.1. `strace` — theo dõi system call (lời gọi tới kernel)

```bash
strace ./chuong_trinh                  # chạy chương trình và in ra mọi syscall nó gọi
strace -o log.txt ./chuong_trinh       # ghi kết quả trace ra file log.txt thay vì in ra màn hình
strace -p <PID>                        # gắn (attach) vào 1 tiến trình đang chạy sẵn theo PID
strace -e trace=open,read,write ./a.out # chỉ trace các syscall được chỉ định (lọc bớt output)
strace -c ./chuong_trinh               # -c: không in từng dòng, chỉ in bảng thống kê tổng số lần gọi và thời gian mỗi syscall
strace -f ./chuong_trinh               # -f: trace luôn cả các tiến trình con được fork ra
```

Output mẫu (rút gọn) khi mở 1 file không tồn tại:

```text
open("/khong/ton/tai.txt", O_RDONLY) = -1 ENOENT (No such file or directory)
```

Dòng này cho biết ngay chương trình đang cố mở file nào, với cờ gì, và lý do thất bại (`ENOENT`) — rất hữu ích để debug lỗi "chương trình không chạy được" mà không có thông báo lỗi rõ ràng.

### 34.2. `ltrace` — theo dõi lời gọi hàm thư viện (library call)

`ltrace` tương tự `strace` nhưng theo dõi lời gọi tới các hàm trong thư viện dùng chung (ví dụ `libc`: `malloc`, `printf`, `strcpy`...) thay vì syscall của kernel.

```bash
ltrace ./chuong_trinh              # in ra các lời gọi hàm thư viện (malloc, printf, strcpy,...)
ltrace -c ./chuong_trinh           # thống kê số lần gọi mỗi hàm thư viện, tương tự strace -c
```

### 34.3. Phân biệt nhanh 3 công cụ debug/trace

| Công cụ | Theo dõi cái gì | Khi nào dùng |
| --- | --- | --- |
| `gdb` (xem tài liệu C, mục 14) | Trạng thái nội bộ chương trình (biến, stack, breakpoint) | Debug logic sai, crash, cần dừng lại kiểm tra từng bước |
| `strace` | System call — giao tiếp với kernel (`open`, `read`, `write`, `ioctl`,...) | Chương trình lỗi liên quan tới file, quyền truy cập, device, mạng |
| `ltrace` | Library call — lời gọi hàm thư viện (`malloc`, `strcpy`,...) | Nghi ngờ lỗi ở tầng thư viện chuẩn, không cần đi sâu vào kernel |

> Với hướng embedded Linux/driver bạn đang theo đuổi, `strace -e trace=ioctl,open,read,write` sẽ là lệnh dùng rất thường xuyên sau này để xem chương trình user-space đang giao tiếp với device driver qua `/dev/...` như thế nào.
