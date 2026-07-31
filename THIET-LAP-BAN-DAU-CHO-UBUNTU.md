# THIẾT LẬP BAN ĐẦU CHO UBUNTU SAU KHI CÀI ĐẶT

## 1. Update hệ thống

```bash
sudo apt update
sudo apt upgrade
```

## 2. Cài gói ssh-server để cho phép kết nối ssh

```bash
sudo apt install openssh-server
```

## 3. Cài gói quản trị mạng cho ubuntu

```bash
sudo apt install net-tools
```

Sau đó dò ip của máy khi đã kết nối vào mạng Internet

```bash
ifconfig
```

## 4. Cài gói quản lý cây thư mục

```bash
sudo apt install tree
```

## 5. Cài các gói quan trọng để hỗ trợ biên dịch

```bash
sudo apt install gcc
sudo apt install make
sudo apt install vim # nên tập làm quen
```

## 6. Làm việc với `git` và `github` trong Linux

Cài `git`

```bash
sudo apt update
sudo apt install git
```

- Kiểm tra:

```bash
git --version
```

Cấu hình `git`

```bash
git config --global user.name "ten-tai-khoan-github"
git config --global user.email "email-dang-ky--tai-khoan-github"
git config --global init.defaultBranch main # tự động đặt tên cho main branch là `main` chứ không còn là `master` nữa
git config --global color.ui auto
```

- Kiểm tra

```bash
git config --global --list
```

Cài `Github CLI`

```bash
sudo apt install gh
```

- Kiểm tra:

```bash
gh --version
```

Đăng nhập Github

```bash
gh auth login
```

- Trên terminal xuất hiện:

```text
? What account do you want to log into?

> GitHub.com
  GitHub Enterprise Server
```

-> Chọn:

```text
GitHub.com
```

-> Nhấn `Enter`

- Nó sẽ hỏi tiếp

```text
? What is your preferred protocol for Git operations?

> HTTPS
  SSH
```

-> Nên chọn `SSH` vì:

- Sau này `git push` không cần đăng nhập username/password
- Là cách rất phổ biến trên Linux
- Phù hợp làm việc trên server hoặc môi trường công ty

-> Nhấn `Enter`

- Tiếp theo thường sẽ hỏi

```text
? Generate a new SSH key to add to your GitHub account? (Y/n)
```

-> Nhập `y` -> `Enter`

- Sau khi nhấn `y`, nó sẽ hỏi tiếp:

```text
? Enter a passphrase for your new SSH key (Optional)
```

nghĩa là có nhập mật khẩu `SSH` không?

-> Có 2 lựa chọn:

1/ khuyến cho người mới: Nhấn `Enter` : Không đặt `passphrase`

2/ Khuyến dùng khi làm trong công ty với những repo chứa mã nguồn quan trọng: Đặt `passphrase` -> Nhấn `Enter`

- Tiếp theo sẽ có hỏi

```text
? Title for your SSH key: (GitHub CLI)
```

nghĩa là có đặt tên cho SSH key này không?

> Nó chỉ là nhãn (label) để sau này vào `Github` sẽ biết key này thuộc máy nào

-> Có 2 cách:

1/ Nhấn `Enter` để dùng label mặc định `GitHub CLI`

2/ Đặt tên cho key: Thường đặt tên theo tên máy để sau này nhìn vào `Github` biết ngay key thuộc máy nào - `Ubuntu ASUS TUF A15`

- Tiếp đến sẽ hỏi cách đăng nhập

```text
? How would you like to authenticate GitHub CLI?  [Use arrows to move, type to filter]

> Login with a web browser
  Paste an authentication token
```

-> Khuyến dùng `Login with a web browser` -> Nhấn `Enter`

-> Sẽ xuất hiện mã code dùng 1 lần -> Copy mã này lại

-> Có yêu cầu nhấn `Enter` để mở trình duyệt -> Nhấn `Enter`

-> Nhập mã code đã copy -> Nhấn `Continue` -> Nhấn `Authorize github`

-> Chờ cho đến khi trên terminal có thông báo như bên dưới và có mail xác nhận gửi về

```text
✓ Authentication complete.
- gh config set -h github.com git_protocol ssh
✓ Configured git protocol
✓ Uploaded the SSH key to your GitHub account: /home/thanhtan/.ssh/id_ed25519.pub
✓ Logged in as Thanhtan2108
```

=> Đăng nhập thành công

Kiểm tra SSH

```bash
ssh -T git@github.com
```

- Nếu thấy dạng

```text
Hi Thanhtan2108! You've successfully authenticated...
```

=> là SSH đã hoạt động

Sau đó, làm việc với `git` và `github` bình thường như trên windows

> **Quan trọng:**
>
> Vì đã thiết lập `SSH` thay cho `HTTPS` nên trong quá trình push lần đầu lên `Github`, có lệnh chỉ định đường dẫn URL đến repo. Ta thay
> `git remote add origin https://github.com/...`
> thành
> `git remote add origin git@github.com:...`
>
> Lưu ý: làm việc với `git` thì dùng lệnh có `git ...`. Làm việc với github thì dùng lệnh có `gh ...`
