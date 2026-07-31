# HỆ THỐNG FILE SYSTEM TRÊN LINUX

Linux không dùng ổ đĩa theo cách thông thường như Windows. Ở Linux, mọi thứ đều là file, kể cả thư mục, thiết bị, và kết nối. Vì vậy khi học file system trên Linux, chúng ta cần hiểu cách hệ điều hành tổ chức dữ liệu theo một cấu trúc liên kết chặt chẽ.

![file_system](./images/file_system.png)

## 1. Bản chất cơ bản: mọi thứ là file

- File thường: chứa dữ liệu người dùng như văn bản, chương trình, hình ảnh.
- Thư mục: thực chất là một file đặc biệt, chứa danh sách các file khác và các thư mục con.
- Liên kết (link): biểu diễn cùng một nội dung bằng nhiều tên khác nhau.
- Thiết bị (device file): file đặc biệt đại diện cho thiết bị phần cứng, nằm trong `/dev`.
- Pipe, socket: file đặc biệt dùng cho giao tiếp giữa các tiến trình.

Với cách nghĩ này, Linux nhất quán: đọc file, ghi file, mở file là những thao tác chuẩn, dù đó là một tập tin văn bản hay một cổng âm thanh.

## 2. Cây thư mục (Filesystem Hierarchy)

Linux dùng một cây thư mục duy nhất bắt đầu từ gốc `/`. Cách tổ chức này tuân theo một chuẩn chung gọi là **FHS (Filesystem Hierarchy Standard)** — chuẩn quy định thư mục nào dùng để chứa loại dữ liệu gì, giúp các bản phân phối Linux khác nhau (Ubuntu, Debian, Fedora,...) đều có cấu trúc thư mục gốc tương tự nhau, dễ đoán vị trí file khi chuyển giữa các distro.

Có thể xem trực quan cây thư mục cấp cao nhất bằng lệnh `tree` (xem cách cài ở bài lệnh terminal cơ bản):

```bash
tree / -L 1
```

- `-L 1`: chỉ hiển thị 1 cấp độ thư mục tính từ `/`, tránh liệt kê toàn bộ hệ thống (rất nhiều file) gây tràn màn hình.

- `/`: là gốc của toàn bộ hệ thống.
- `/bin`, `/sbin`, `/usr/bin`, `/usr/sbin`: chứa các chương trình chạy hệ thống.
- `/etc`: cấu hình hệ thống.
- `/home`: thư mục người dùng.
- `/var`: dữ liệu thay đổi như log, spool.
- `/tmp`: file tạm.
- `/dev`: các file thiết bị.
- `/proc`, `/sys`: hệ thống ảo cung cấp thông tin về nhân và thiết bị.

Điểm quan trọng: hệ thống file không gắn với từng phân vùng riêng lẻ. Các phân vùng được gắn vào một điểm trong cây thư mục qua lệnh `mount`.

## 3. Inode và siêu dữ liệu

Mỗi file trong Linux được quản lý bởi một cấu trúc gọi là inode.

- Inode lưu thông tin: loại file, quyền truy cập, chủ sở hữu, kích thước, thời gian, và danh sách khối dữ liệu.
- Inode không chứa tên file. Tên file nằm trong thư mục và trỏ tới inode.
- Vì vậy, cùng một inode có thể có nhiều tên khác nhau bằng hard link.

Hiểu inode giúp nắm rõ cơ chế phân vùng, sao chép, và các thao tác duyệt file.

## 4. Giá trị thực tiễn của đường dẫn

- Đường dẫn tuyệt đối: bắt đầu bằng `/`, ví dụ `/home/user/document.txt`.
- Đường dẫn tương đối: so với thư mục hiện tại, ví dụ `docs/report.pdf`.
- `.` đại diện thư mục hiện tại.
- `..` đại diện thư mục cha.

Hiểu rõ đường dẫn giúp tránh nhầm lẫn khi di chuyển tệp giữa các thư mục hoặc gắn phân vùng.

## 5. Mount và điểm gắn kết

Khi cắm ổ đĩa, ổ USB, phân vùng cứng, Linux gắn chúng vào cây thư mục.

- Lệnh `mount` dùng để gắn phân vùng vào một thư mục trống (mount point).
- Lệnh `umount` dùng để tách.
- `/etc/fstab` lưu cấu hình gắn phân vùng tự động khi khởi động.

Kết quả: một phân vùng có thể xuất hiện ở nhiều điểm khác nhau, nhưng với cùng một đường dẫn trong cây thư mục.

## 6. Các kiểu file system phổ biến

Linux hỗ trợ nhiều loại file system. Một vài loại hay dùng:

- `ext4`: phổ biến, ổn định, hỗ trợ journaling. **Đây là filesystem mặc định của Ubuntu cho phân vùng gốc (`/`)** khi cài đặt theo cấu hình tiêu chuẩn.
- `ext3`: kiểu cũ hơn của ext4.
- `ext2`: không có journaling, dùng cho thiết bị flash hoặc phân vùng khởi động.
- `XFS`: tốt cho dữ liệu lớn, hiệu suất cao.
- `btrfs`: hỗ trợ snapshot, nén, quản lý nhật ký.
- `FAT`, `NTFS`: thường dùng khi chia sẻ với Windows.

Mỗi loại file system có cách quản lý inode, khối dữ liệu và cách chống lỗi khác nhau. Nhưng về mặt người dùng, Linux vẫn truy cập chúng qua cùng một giao diện file.

## 7. Quyền truy cập file

Quyền truy cập là thành phần quan trọng của Linux filesystem.

- Ba kiểu quyền: đọc (r), ghi (w), thực thi (x).
- Ba nhóm đối tượng: chủ sở hữu (owner), nhóm (group), và người khác (others).
- Mỗi file có `permission bits` quyết định ai được làm gì.

Ví dụ: `chmod 755 file` nghĩa là chủ sở hữu có toàn quyền, nhóm và người khác chỉ đọc và chạy.

Ngoài quyền cơ bản, Linux còn có:

- SUID, SGID: cho phép chạy file với quyền của chủ sở hữu hoặc nhóm.
- sticky bit: thường dùng với `/tmp` để hạn chế xóa file của nhau.
- ACL: quyền chi tiết hơn khi cần.

## 8. VFS - Virtual File System

Để hỗ trợ đa dạng file system, Linux dùng một lớp trừu tượng gọi là VFS.

- VFS định nghĩa cách truy cập file chung: mở, đọc, ghi, đóng.
- Mỗi file system cụ thể triển khai cách riêng của mình, nhưng vẫn tuân theo giao diện VFS.
- Do vậy, người dùng không cần quan tâm file system vật lý là ext4, XFS hay NFS, khi thao tác file cơ bản đều giống nhau.

## 9. File system ảo trong Linux

Ngoài file system lưu trên đĩa, Linux còn có file system ảo để cung cấp dữ liệu hệ thống.

- `/proc`: chứa thông tin tiến trình và nhân, không có dữ liệu thực.
- `/sys`: thông tin phần cứng và driver.
- `tmpfs`: bộ nhớ tạm trên RAM.

Những hệ thống này giúp ta đọc thông tin về hệ thống bằng cách mở file.

## 10. Tóm tắt quan trọng

- Linux xem mọi thứ là file, kể cả thư mục và thiết bị.
- Toàn bộ hệ thống file là một cây duy nhất bắt đầu từ `/`.
- Inode lưu siêu dữ liệu, còn tên file nằm trong thư mục.
- Phân vùng được gắn vào cây thư mục bằng `mount`.
- Quyền truy cập và người dùng là yếu tố quyết định an toàn.
- VFS cho phép Linux dùng nhiều loại file system khác nhau qua cùng một cơ chế truy cập.

Với góc nhìn này, bạn có nền tảng tốt để học sâu hơn: quản lý phân vùng, thiết lập hệ thống file, tối ưu hiệu năng, và giải thích cho người khác vì sao Linux hoạt động như vậy.
