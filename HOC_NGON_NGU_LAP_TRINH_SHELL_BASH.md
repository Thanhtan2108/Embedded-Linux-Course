# HỌC NGÔN NGỮ LẬP TRÌNH SHELL BASH

## Phân quyền và thực thi cho script

Gán quyền thực thi cho script

```bash
sudo chmod [quyền] tên_script.sh

# sudo chmod a+x tên_script
```

Thực thi

```bash
./tên_script.sh
```

## 1. Giới thiệu về Shell Bash

### Cấu trúc

```sh
#!/bin/bash

command ....

exit 0
```

### Cú pháp của Script Shell

Mỗi dòng lệnh trong script được viết trên 1 dòng riêng

Bắt đầu script bằng dòng shebang `#!/bin/bash` để chỉ định shell mà script sẽ sử dụng (trong trường hợp này là bash)

Kết thúc mỗi dòng lệnh bằng dấu `;` hoặc `không cần dấu ; nếu mỗi lệnh được viết trên 1 dòng riêng biệt`

### Biến trong Shell

Biến trong Shell được sử dụng để lưu trữ dữ liệu chuỗi, số hoặc kết quả của 1 lệnh

Để gán giá trị cho biến: `tên_biến=giá trị`

Để sử dụng giá trị của biến: `$tên_biến`

Một số quy định về biến trong shell:

- Tên bắt đầu bằng ký tự hoặc dấu gạch chân (\_)
- Không được có khoảng trắng trước và sau dấu bằng khi gán giá trị cho biến
- Biến có phân biệt chữ hoa và chữ thường
- Có thể khai báo 1 biến có giá trị NULL như sau : `var01=` hoặc `var01=""`
- Không dùng `?`, `*` để đặt tên biến

Ví dụ:

```sh
n=10 # khai báo và gán giá trị cho biến n
echo $n # in giá trị biến n ra
```

## 2. Lệnh nhập/xuất trong lập trình Shell

Trong script có thể thực hiện các phép tính đơn giản và tương tác với người dùng thông qua lệnh nhập/xuất

### Lệnh `echo`

#### 1. In chuỗi đơn giản

```sh
echo "Hello, world!"
```

- `echo` đơn giản in ra chuỗi được đặt trong dấu `" "`

#### 2. In giá trị của biến

```sh
name="Alice"
echo "Hello, $name!"
```

- Biến `$name` được thay thế bằng giá trị của nó khi in ra màn hình

#### 3. In chuỗi có chứa dấu `"`

```sh
echo "She said, \"Hello!\""
```

Hoặc

```sh
echo 'She said, "Hello!"'
```

- Dấu `\` được sử dụng để thoát khỏi dấu `"` trong chuỗi, tránh việc kết thúc chuỗi khi gặp dấu `"`

- Khi dùng `' '` thì ký tự trong đó sẽ hiểu là chuỗi và không được xử lý

#### 4. Sử dụng lệnh `echo` trong các biểu thức

```sh
echo "Today is $(date)"
```

Hoặc (cú pháp cũ, tương đương)

```sh
echo "Today is `date`"
```

- Cú pháp `$(biểu_thức)` dùng để thực thi 1 lệnh/biểu thức và chèn kết quả của nó vào trong chuỗi được in ra

- Cú pháp dấu nháy ngược `` `biểu_thức` `` (backtick) thực hiện chức năng tương tự `$()` để chèn kết quả của 1 lệnh vào trong chuỗi in ra, nhưng đây là cú pháp cũ (kế thừa từ sh). `$()` được khuyến nghị dùng thay thế vì dễ đọc hơn và **lồng nhau được** nhiều lớp (ví dụ `$(echo $(date))`), trong khi backtick lồng nhau phải escape rất rối (`` \` ``).

### Lệnh `read`

Lệnh `read` trong shell script được sử dụng để đọc dữ liệu từ bàn phím và lưu nó vào các biến

Cú pháp:

```sh
read [option] [variable...]
```

- option: các tùy chọn để tùy chỉnh các `read` hoạt động
- variable: danh sách các biến mà giá trị đọc từ bàn phím sẽ được gán vào

Ví dụ:

```sh
echo "Nhập tên của bạn:"
read name
echo "Xin chào $name!"
```

> **Sử dụng các option**

1/ `-p` : cho phép chỉ định 1 câu thông báo để hướng dẫn người dùng nhập dữ liệu

```sh
read -p "Nhập tên của bạn: " name
```

2/ `-s` : cho phép nhập mật khẩu mà không hiển thị dữ liệu đang nhập trên màn hình

```sh
read -sp "Nhập mật khẩu: " password
```

> Lưu ý: `-s` chỉ tắt việc hiển thị ký tự gõ vào, **không** tự thêm câu thông báo. Muốn vừa ẩn ký tự vừa có câu hỏi thì phải kết hợp với `-p` như trên — nếu chỉ viết `read -s "Nhập mật khẩu: " password` thì chuỗi `"Nhập mật khẩu: "` sẽ bị hiểu nhầm thành **tên biến thứ nhất** để gán giá trị, không phải câu thông báo.

3/ `-r` : đọc dữ liệu mà không thực hiện xử lý escape sequances (như \ và $)

```sh
read -r line
```

4/ `-a` : đọc dữ liệu và lưu vào 1 mảng

```sh
read -a names
```

5/ Tùy chọn kết hợp : các option có thể được kết hợp với nhau để đáp ứng như cầu cụ thể

```sh
read -rsp "nhập mật khẩu: " password
```

## 3. Thực hiện các phép tính trong Shell

### Tính toán trong Shell

#### Chú ý khi dùng dấu nháy

- `"` : nháy kép - bất cứ gì nằm trong dấu nháy kép được xem là những ký tự riêng biệt
- `'` : nháy đơn - những gì nằm trong dấu nháy đơn có ý nghĩa không đổi
- `` ` `` : nháy ngược (backtick) - thực thi lệnh bên trong nó, đây là cách viết cũ tương đương `$()`

#### Sử dụng `expr` để thực hiện phép toán giữa 2 số

- `expr` yêu cầu các toán hạng và toán tử được đặt trong các dấu cách

- Kết quả sẽ được in ra màn hình

Cú pháp:

```sh
expr số1 phép_toán số2
```

Ví dụ

```sh
expr 1 + 2
expr 3 - 1
expr 10 / 2
expr 20 % 3
expr 10 \* 3
echo `expr 6 + 3`
```

> Lưu ý: dấu `*` (nhân) khi dùng với `expr` **cần escape** thành `\*`, vì nếu không shell có thể hiểu `*` là wildcard (mở rộng thành danh sách tên file trong thư mục hiện tại) trước khi truyền cho `expr`. Các toán tử còn lại (`+`, `-`, `/`, `%`) không cần escape.

#### Sử dụng `let` để thực hiện phép toán có sự tham gia của biến

- Không yêu cầu dấu cách giữa các toán hạng và toán tử **trong cùng một biểu thức** — nếu có dấu cách, shell sẽ hiểu thành nhiều biểu thức/tham số riêng biệt và báo lỗi

- Kết quả được gán vào 1 biến

Cú pháp:

```sh
let biến=biểu_thức
```

Ví dụ:

```sh
let z=z+3       # đúng: không có khoảng trắng quanh biểu thức
let z+=3        # đúng: dính liền, tương đương z=z+3
let z=m*n       # đúng: có thể dùng tên biến trực tiếp, không cần dấu $ bên trong let
```

> Sai thường gặp: `let z += 3` (có khoảng trắng quanh `+=`) sẽ bị bash hiểu thành 3 tham số riêng biệt (`z`, `+=`, `3`) truyền cho lệnh `let` và báo lỗi. Luôn viết dính liền không dấu cách trong biểu thức của `let`.

#### Sử dụng `$((...))` để tính toán (cách hiện đại, khuyến nghị)

- Không yêu cầu dấu cách giữa các toán hạng và toán tử

- Kết quả có thể được gán vào 1 biến hoặc in ra màn hình

Cú pháp:

```sh
biến=$((biểu_thức_toán))
```

Ví dụ

```sh
z=$((z+3))
z=$((m*n))
echo $((5+3))        # có thể in trực tiếp ra màn hình, không cần gán vào biến
```

> **Phân biệt quan trọng — `$(( ))` khác hoàn toàn `$( )`:**
>
> - `$(( biểu_thức ))` (2 lớp ngoặc đơn) : tính toán số học (arithmetic expansion)
> - `$( lệnh )` (1 lớp ngoặc đơn) : thực thi một **lệnh** và lấy kết quả in ra của nó (command substitution)
>
> Nhầm lẫn hai cú pháp này là lỗi rất hay gặp. Viết `z=$(z+3)` sẽ khiến bash cố **chạy lệnh** `z+3` (không tồn tại) và báo lỗi `z+3: command not found`, hoàn toàn khác với `z=$((z+3))` là phép cộng hợp lệ.

#### Sự khác biệt

| Đặc điểm             | expr                                                                   | let                                                    | $(( ))                                                                                                 |
| -------------------- | ---------------------------------------------------------------------- | ------------------------------------------------------ | ------------------------------------------------------------------------------------------------------ |
| Loại                 | Lệnh ngoài/tiện ích của shell                                          | Lệnh nội bộ của bash                                   | Cú pháp nội bộ của bash                                                                                |
| Cú pháp khoảng trắng | Yêu cầu khoảng trắng giữa toán hạng và toán tử (ví dụ: expr 1 + 2)     | Không cần khoảng trắng (ví dụ: let x=1+2)              | Không cần khoảng trắng (ví dụ: x=$((1+2)))                                                             |
| Gán kết quả          | In ra màn hình, có thể gán bằng cách bắt lệnh (ví dụ: y=$(expr 1 + 2)) | Gán trực tiếp vào biến (ví dụ: let x=5+3)              | Có thể gán trực tiếp vào biến (ví dụ: x=$((5+3)))                                                      |
| Hỗ trợ số thực       | Hạn chế/không hỗ trợ tốt số thực (chủ yếu integer)                     | Chỉ hỗ trợ số nguyên                                   | Chủ yếu hỗ trợ số nguyên (bash xử lý số nguyên trong $(( ))); cho số thực cần dùng công cụ khác như bc |
| Thao tác nâng cao    | Hạn chế, dùng cho biểu thức đơn giản                                   | Hữu ích cho phép toán và toán tử gán rút gọn (+=, \*=) | Linh hoạt, thường được ưa chuộng trong script bash hiện đại                                            |

## 4. Truyền tham số

### Tham số lệnh

Là tham số được truyền khi thực hiện script - khi run file `.sh` ngay trên terminal

- Truyền giá trị tham số ngay trên dòng run file `.sh`

`$1`, `$2`, `$3`, ... là vị trí và nội dung của các tham số trên dòng lệnh theo thứ tự từ trái sang phải

`$@`, `$*` là danh sách tất cả các tham số trên dòng lệnh

- Mỗi tham số cách nhau bằng dấu cách, nếu muốn truyền 1 chuỗi tham số chứa dấu cách thì dùng thêm dấu `" "`

Ví dụ:

- Có 1 script được lưu trong file `hello.sh` như sau:

```sh
#!/bin/bash

# không sử dụng `read` để đọc giá trị được nhập từ bàn phím

# Dùng `$1` để thay thế giá trị được nhập từ terminal ngay khi run script này
echo "Hello, $1!"
```

- Cấp quyền thực thi cho script

```bash
chmod +x hello.sh
```

> Chỉ cần cấp quyền **thực thi** (`+x`) là đủ để chạy script bằng `./hello.sh`. Dùng `chmod 777` (cấp full quyền đọc/ghi/thực thi cho tất cả mọi người) là quá rộng và không cần thiết — nên tránh, đặc biệt trên máy dùng chung hoặc server.

- Sau đó run file này, có 2 trường hợp xảy ra:
  - TH1: run mà không truyền giá trị trên terminal để thay `$1`

  ```bash
  ./hello.sh
  ```

  -> Lúc này sẽ in ra kết quả không có giá trị gì thay thế cho `$1`

  ```bash
  Hello, !
  ```

  - TH2: run nhưng có truyền giá trị từ terminal để thay `$1` (giá trị thay cho `$1` là `TAN` hoặc `NGO THANH TAN`)

  ```bash
  ./hello.sh TAN
  ```

  ```bash
  ./hello.sh "NGO THANH TAN"
  ```

  -> Lúc này sẽ in ra kết quả kèm theo giá trị thay thế cho `$1`

  ```bash
  Hello, TAN!
  ```

  ```bash
  Hello, NGO THANH TAN!
  ```

### Phân biệt `"$@"` và `"$*"` khi có dấu ngoặc kép

Đây là một lỗi rất hay gặp khi tham số truyền vào chứa khoảng trắng:

- `"$@"` : mở rộng thành **danh sách các tham số riêng biệt**, mỗi tham số giữ nguyên ranh giới ban đầu — dùng đúng khi muốn forward lại từng tham số cho lệnh khác
- `"$*"` : mở rộng thành **một chuỗi duy nhất**, các tham số được nối lại bằng ký tự đầu của biến `IFS` (mặc định là dấu cách)

```sh
#!/bin/bash
# gọi: ./test.sh "a b" c

for p in "$@"; do
    echo "with \$@: [$p]"
done
# with $@: [a b]
# with $@: [c]

for p in "$*"; do
    echo "with \$*: [$p]"
done
# with $*: [a b c]   -> chỉ 1 dòng, mất ranh giới tham số gốc
```

> Quy tắc: hầu hết trường hợp nên dùng `"$@"` (có ngoặc kép) khi cần lặp qua hoặc forward tham số, để không làm vỡ các tham số chứa khoảng trắng.

## 5. Câu lệnh điều kiện và các phép toán so sánh

### Các toán tử so sánh số học

- `-eq` : bằng nhau
- `-ne` : không bằng nhau
- `-lt` : nhỏ hơn
- `-gt` : lớn hơn
- `-le` : nhỏ hơn hoặc bằng
- `-ge` : lớn hơn hoặc bằng

### Toán tử so sánh chuỗi

- `=` hoặc `==` : hai chuỗi bằng nhau
- `!=` : hai chuỗi khác nhau
- `-z chuỗi` : chuỗi rỗng (độ dài = 0)
- `-n chuỗi` : chuỗi không rỗng

```sh
name="Tan"
if [ -z "$name" ]; then
    echo "Chưa nhập tên"
elif [ "$name" = "Tan" ]; then
    echo "Xin chào Tan!"
fi
```

### Toán tử kiểm tra file/thư mục

- `-e đường_dẫn` : tồn tại (file hoặc thư mục)
- `-f đường_dẫn` : tồn tại và là file thường
- `-d đường_dẫn` : tồn tại và là thư mục
- `-r đường_dẫn` : có quyền đọc
- `-w đường_dẫn` : có quyền ghi
- `-x đường_dẫn` : có quyền thực thi
- `-s đường_dẫn` : tồn tại và có kích thước lớn hơn 0 (không rỗng)

```sh
if [ -f "input.txt" ]; then
    echo "File tồn tại"
else
    echo "Không tìm thấy file"
fi
```

### `[ ]` và `[[ ]]` — nên dùng cái nào?

- `[ ]` : tương đương lệnh `test`, tuân theo chuẩn POSIX, chạy được trên mọi shell (kể cả `sh` tối giản trên thiết bị nhúng) — nhưng dễ lỗi cú pháp hơn, ví dụ so sánh chuỗi có khoảng trắng bắt buộc phải đặt trong `" "`.
- `[[ ]]` : cú pháp mở rộng **riêng của bash** (không có trên `sh`/`dash`), an toàn hơn khi làm việc với chuỗi (không cần escape nhiều), hỗ trợ `&&`/`||` ngay bên trong, và hỗ trợ so khớp regex bằng `=~`.

```sh
# [[ ]] không cần ngoặc kép quanh biến vẫn an toàn với chuỗi có khoảng trắng
name="Ngo Thanh Tan"
if [[ $name == "Ngo Thanh Tan" ]]; then
    echo "Trùng khớp"
fi

# hỗ trợ regex
if [[ "$name" =~ ^Ngo ]]; then
    echo "Tên bắt đầu bằng Ngo"
fi
```

> Trên máy Ubuntu thường dùng `#!/bin/bash` thì `[[ ]]` dùng thoải mái. Nhưng nếu script chạy trên môi trường nhúng dùng `sh`/`dash` (busybox chẳng hạn — dễ gặp khi làm Yocto/embedded Linux) thì phải dùng `[ ]` vì `[[ ]]` có thể không tồn tại.

### Câu điều kiện `if`

Cú pháp:

```sh
if [ value1 toán_tử_so_sánh value2 ]; then
    # do command
else
    # do command
fi
```

> Lưu ý cú pháp bắt buộc: vì `[` thực chất là **một lệnh** (tương đương lệnh `test`), nên bắt buộc phải có dấu cách ngay sau `[` và ngay trước `]`. Viết liền `18]` (thiếu dấu cách trước `]`) sẽ báo lỗi `[: missing ']'`.

Ví dụ:

```sh
#!/bin/bash

age=20

if [ $age -gt 18 ]; then
    echo "Bạn đã trưởng thành!"
else
    echo "Bạn chưa trưởng thành!"
fi
```

```sh
#!/bin/bash

# Nhập dữ liệu
read -p "Nhap vao so nguyen: " number

# Kiểm tra số chẵn/lẻ
if [ $((number%2)) -eq 0 ]; then
    echo "$number là số chẵn!"
else
    echo "$number là số lẻ!"
fi
```

```sh
#!/bin/bash

# giai phuong trinh bac 1: ax + b = 0

read -p "nhap so a: " a
read -p "nhap so b: " b

# giai phuong trinh
if [ $a -eq 0 ]; then
    if [ $b -eq 0 ]; then
        echo "phuong trinh co vo so nghiem"
    else
        echo "phuong trinh vo nghiem"
    fi
else
    # scale = 2: lấy sau dấy phẩy động 2 số

    # bc (Basic Calculator) là một chương trình tính toán trong Linux/Unix, hỗ trợ số thực, số thập phân, và nhiều phép toán nâng cao.

    # `| bc`, toàn bộ text echo "scale=2; -$b/$a" sẽ được lưu vào bc để tính toán, tính toán xong thì giá trị của bc sẽ gán vào x
    x=$(echo "scale=2; -$b/$a" | bc)
    echo "nghiem cua phuong trinh la x = $x"
fi
```

```sh
#!/bin/bash

# giai phuong trinh bac 2: ax^2 + bx + c = 0

read -p "Nhap so a: " a
read -p "Nhap so b: " b
read -p "Nhap so c: " c

# Khi viết:
# echo "$a == 0" | bc -l
# thì `bc` sẽ nhận chuỗi "a == 0" làm biểu thức.
# Cách hoạt động:
# `==` là toán tử so sánh bằng trong bc.
# Nếu biểu thức đúng, `bc` trả về giá trị 1.
# Nếu biểu thức sai, `bc` trả về giá trị 0.
if [ "$(echo "$a == 0" | bc -l)" -eq 1 ]; then
    if [ "$(echo "$b == 0" | bc -l)" -eq 1 ]; then
        if [ "$(echo "$c == 0" | bc -l)" -eq 1 ]; then
            echo "Phuong trinh co vo so nghiem"
        else
            echo "Phuong trinh vo nghiem"
        fi
    else
        x=$(echo "scale=6; -$c/$b" | bc -l)
        echo "Nghiem cua phuong trinh la x = $x"
    fi
else
    delta=$(echo "scale=6; $b*$b - 4*$a*$c" | bc -l)

    if [ "$(echo "$delta < 0" | bc -l)" -eq 1 ]; then
        echo "Phuong trinh vo nghiem"
    elif [ "$(echo "$delta == 0" | bc -l)" -eq 1 ]; then
        x=$(echo "scale=6; -$b/(2*$a)" | bc -l)
        echo "Phuong trinh co nghiem kep x = $x"
    else
        x1=$(echo "scale=6; (-$b+sqrt($delta))/(2*$a)" | bc -l)
        x2=$(echo "scale=6; (-$b-sqrt($delta))/(2*$a)" | bc -l)
        echo "Phuong trinh co 2 nghiem phan biet x1 = $x1; x2 = $x2"
    fi
fi
```

### Câu lệnh `case ... esac`

Khi cần so khớp một biến với nhiều giá trị, `case` gọn và dễ đọc hơn dùng chuỗi `if/elif/elif...`.

Cú pháp:

```sh
case biến in
    mẫu1)
        # lệnh
        ;;
    mẫu2)
        # lệnh
        ;;
    *)
        # mặc định, khi không khớp mẫu nào
        ;;
esac
```

Ví dụ:

```sh
#!/bin/bash

read -p "Nhap 1 ky tu (y/n): " answer

case $answer in
    y|Y)
        echo "Bạn đã chọn Yes"
        ;;
    n|N)
        echo "Bạn đã chọn No"
        ;;
    *)
        echo "Lựa chọn không hợp lệ"
        ;;
esac
```

> `|` trong mẫu dùng để gộp nhiều giá trị khớp cùng 1 nhánh (ví dụ `y|Y` khớp cả `y` và `Y`). Mẫu cũng hỗ trợ wildcard như `*.txt)`.

## 6. Vòng lặp

Vòng lặp cho phép thực thi một đoạn lệnh nhiều lần. Dưới đây mỗi kiểu vòng lặp kèm ví dụ thực tế để dễ hiểu và áp dụng.

- for: lặp theo danh sách hoặc dải số

```sh
# lặp theo danh sách: in lời chào cho từng tên
for name in Alice Bob Charlie; do
    echo "Hello, $name"
done

# lặp theo dải số (bash brace expansion): tạo file test1..test5.txt
for i in {1..5}; do
    touch "test${i}.txt"
done

# lặp theo dải số với bước nhảy: in các số lẻ 1,3,5,7,9
for i in {1..10..2}; do
    echo $i
done

# dùng seq khi cần dải số lớn hoặc biến động
for i in $(seq 1 5); do
    echo "Item $i"
done
```

- while: lặp khi điều kiện đúng

```sh
# đếm các file .log và dừng khi >= 5
count=0
while [ $count -lt 5 ]; do
    echo "count=$count"
    # mô phỏng tạo file log
    touch "log_$count.log"
    count=$((count+1))
done
```

- until: lặp cho tới khi điều kiện đúng (ngược với while)

```sh
# chờ service sẵn sàng, kiểm tra tối đa 10 lần
tries=0
until nc -z localhost 8080 || [ $tries -ge 10 ]; do
    echo "waiting for service... try=$tries"
    sleep 1
    tries=$((tries+1))
done
if [ $tries -ge 10 ]; then
    echo "service failed to start"
fi
```

- Cú pháp điều khiển vòng lặp (break/continue)

```sh
# ví dụ: in các số lẻ <5, thoát nếu gặp 7
for i in {1..10}; do
    if [ $i -eq 7 ]; then
        break   # thoát vòng for khi i==7
    fi
    if [ $((i%2)) -eq 0 ]; then
        continue  # bỏ số chẵn
    fi
    echo $i
done
```

## 7. Mảng

Bash hỗ trợ mảng chỉ mục (indexed arrays) và mảng kết hợp (associative arrays nếu bật bash 4+). Các ví dụ thực tế:

- Khai báo, gán, truy cập

```sh
# indexed array: danh sách tên dùng cho lặp
arr=(one two three)
echo "first=${arr[0]}"    # one
echo "all=${arr[@]}"      # one two three
echo "count=${#arr[@]}"   # 3

# gán phần tử mới
arr[3]=four
echo "arr[3]=${arr[3]}"   # four

# associative array (bash 4+)
declare -A user
user[name]=Alice
user[age]=30
echo "${user[name]} is ${user[age]} years old"
```

- Duyệt và thao tác

```sh
# in index và value
for i in "${!arr[@]}"; do
    echo "index=$i value=${arr[i]}"
done

# nối phần tử thành chuỗi
joined=$(IFS=","; echo "${arr[*]}")
echo "joined=$joined"

# xóa phần tử
unset 'arr[1]'
echo "after unset: ${arr[@]}"

# cắt (slice)
slice=("${arr[@]:1:2}")
echo "slice=${slice[@]}"
```

## 8. Hàm

Hàm (function) giúp tái sử dụng mã. Ví dụ thực tế kèm minh họa tham số, giá trị trả về, và truyền mảng.

```sh
# khai báo và dùng tham số
greet() {
    local name="$1"
    echo "Hello, $name"
}
greet "Tuan"

# hàm trả về mã lỗi
check_even() {
    local n=$1
    if [ $((n%2)) -eq 0 ]; then
        return 0
    else
        return 1
    fi
}
check_even 3
echo "is even? exit=$?"  # 1 => false

# nhận mảng qua tham số: truyền "${arr[@]}"
sum_array() {
    local arr=("$@")
    local sum=0
    for v in "${arr[@]}"; do
        sum=$((sum+v))
    done
    echo $sum
}
nums=(1 2 3 4)
total=$(sum_array "${nums[@]}")
echo "total=$total"
```

### Biến `$?` — mã thoát (exit code) của lệnh vừa chạy

Mọi lệnh/hàm trong bash khi kết thúc đều trả về một **mã thoát** (số nguyên từ 0-255), lưu vào biến đặc biệt `$?` ngay sau khi lệnh đó chạy xong:

- `0` : thành công
- Khác `0` : thất bại (mỗi lệnh tự quy định ý nghĩa mã lỗi cụ thể)

```sh
ls /thu_muc_khong_ton_tai
echo "exit code = $?"   # sẽ khác 0 vì lệnh ls thất bại

mkdir /tmp/test_dir
echo "exit code = $?"   # 0 nếu tạo thư mục thành công
```

> `$?` chỉ giữ giá trị của lệnh **ngay trước đó** — nếu chạy thêm lệnh khác (kể cả `echo`) thì `$?` sẽ bị ghi đè. Cần dùng thì phải kiểm tra/lưu lại ngay sau lệnh muốn theo dõi.

## 9. Nhập xuất dữ liệu từ file và sắp xếp mảng

- Đọc file dòng theo dòng: in ra số dòng có chứa 'error'

```sh
count=0
while IFS= read -r line; do
    if [[ $line == *error* ]]; then
        count=$((count+1))
    fi
done < input.txt
echo "errors=$count"
```

- Đọc file vào mảng và xử lý: loại bỏ dòng rỗng rồi in

```sh
mapfile -t lines < input.txt
filtered=()
for l in "${lines[@]}"; do
    [[ -n "$l" ]] && filtered+=("$l")
done
echo "first line: ${filtered[0]}"
```

- Ghi dữ liệu vào file (ghi đè / nối)

```sh
echo "header" > out.txt       # ghi đè
echo "line2" >> out.txt      # nối

# redirect nhiều lệnh
cat > out2.txt <<EOF
line1
line2
EOF
```

- Sắp xếp dữ liệu và lưu vào mảng

```sh
# sắp xếp file theo thứ tự chuỗi
readarray -t sorted < <(sort input.txt)
for i in "${sorted[@]}"; do
    echo "$i"
done

# sắp xếp số học chính xác
readarray -t nums < <(sort -n numbers.txt)
echo "min=${nums[0]} max=${nums[-1]}"
```

## 10. Debug trong lập trình Shell Bash

- Kích hoạt chế độ debug khi chạy script:
  - bash -x script.sh (hiện lệnh và tham số trước khi thực thi)
  - bash -v script.sh (hiện nội dung script khi đọc)

- Bật debug cục bộ trong script

```sh
set -x   # bật
# đoạn mã nghi ngờ
set +x   # tắt
```

- Ví dụ cụ thể: in trace và lưu log

```sh
#!/bin/bash
exec 3>&1 1>debug.log 2>&1
set -x
echo "This will be traced to debug.log"
set +x
exec 1>&3 3>&-
```

- Một số mẹo debug thực tế:
  - dùng echo/printf để in biến trước và sau lệnh nguy cơ
  - kiểm tra mã thoát của lệnh bằng $? ngay sau lệnh
  - dùng trap để báo lỗi kèm dòng xảy ra

```sh
trap 'echo "Error at line $LINENO, exit=$?"; exit 1' ERR

# ví dụ: lệnh có thể fail
cp missing.file /tmp/ || true
```

- Kiểm tra cú pháp mà không chạy: bash -n script.sh
- Sử dụng shellcheck (công cụ tĩnh) để tìm lỗi phong cách và bug

## 11. Xử lý tham số dòng lệnh chuyên nghiệp với `getopts`

Mục 4 đã giới thiệu cách đọc tham số theo vị trí (`$1`, `$2`...). Cách đó chỉ phù hợp khi tham số ít và thứ tự cố định. Khi cần script nhận tham số kiểu có flag (ví dụ `-f file.txt -v -o output.txt`, giống các lệnh Linux chuẩn), nên dùng `getopts`.

Cú pháp:

```sh
while getopts "chuỗi_option" opt; do
    case $opt in
        a) # xử lý khi gặp -a
           ;;
        b) # xử lý khi gặp -b, $OPTARG là giá trị đi kèm -b
           ;;
        \?) echo "Option không hợp lệ: -$OPTARG" ;;
    esac
done
```

- Trong chuỗi option, chữ cái đứng một mình (ví dụ `a`) là flag không cần giá trị đi kèm (`-a`)
- Chữ cái theo sau bởi dấu `:` (ví dụ `f:`) nghĩa là option đó **bắt buộc phải có giá trị** đi kèm (`-f giá_trị`), giá trị được lưu vào biến `$OPTARG`

Ví dụ đầy đủ:

```sh
#!/bin/bash

verbose=0
outfile="output.txt"

while getopts "vf:o:" opt; do
    case $opt in
        v) verbose=1 ;;
        f) infile="$OPTARG" ;;
        o) outfile="$OPTARG" ;;
        \?) echo "Sai cú pháp. Dùng: $0 [-v] -f <file_vào> [-o <file_ra>]"; exit 1 ;;
    esac
done

echo "infile=$infile outfile=$outfile verbose=$verbose"
```

Chạy thử:

```bash
./script.sh -v -f input.txt -o result.txt
```

---

Phần trên bổ sung ví dụ thực tế cho các mục 5-11 để dễ nắm bắt và áp dụng vào code thật.

## 12. Bài thực hành tổng hợp: script tự động hóa backup và giám sát log

Các mục 1–11 đã trang bị đủ cú pháp cần thiết (biến, điều kiện, vòng lặp, hàm, tham số dòng lệnh, `getopts`). Phần này ứng dụng lại toàn bộ vào 2 bài thực hành thực dụng, đúng như gợi ý thực hành ở roadmap Linux nâng cao (mục 0.1): viết script tự động hóa backup và script giám sát log.

### 12.1. Script tự động backup thư mục

```bash
#!/bin/bash
# backup.sh - nen 1 thu muc thanh file .tar.gz kem theo timestamp, tu dong xoa ban backup cu

# Kiem tra du tham so dau vao chua
if [ $# -ne 2 ]; then
    echo "Cach dung: $0 <thu_muc_can_backup> <thu_muc_luu_ban_backup>"
    exit 1
fi

SRC_DIR="$1"
DEST_DIR="$2"
TIMESTAMP=$(date +%Y%m%d_%H%M%S)   # xem lai lenh `date` o tai lieu terminal, muc 13
BACKUP_FILE="$DEST_DIR/backup_${TIMESTAMP}.tar.gz"
SO_NGAY_GIU_LAI=7                  # chi giu lai ban backup trong 7 ngay gan nhat

# Kiem tra thu muc nguon co ton tai khong (toan tu -d, xem lai muc 5)
if [ ! -d "$SRC_DIR" ]; then
    echo "Loi: thu muc nguon '$SRC_DIR' khong ton tai"
    exit 1
fi

# Tao thu muc dich neu chua co
mkdir -p "$DEST_DIR"

# Nen thu muc thanh file .tar.gz (xem lai lenh tar o tai lieu terminal, muc 10)
tar -czf "$BACKUP_FILE" -C "$(dirname "$SRC_DIR")" "$(basename "$SRC_DIR")"

if [ $? -eq 0 ]; then   # $? la ma thoat cua lenh vua chay (xem lai muc 8)
    echo "Backup thanh cong: $BACKUP_FILE"
else
    echo "Backup that bai!"
    exit 1
fi

# Xoa cac ban backup cu hon SO_NGAY_GIU_LAI ngay (ket hop lenh find, xem tai lieu terminal muc 23)
find "$DEST_DIR" -name "backup_*.tar.gz" -mtime +$SO_NGAY_GIU_LAI -exec rm {} \;

echo "Da don dep cac ban backup cu hon $SO_NGAY_GIU_LAI ngay"
```

Cách dùng:

```bash
chmod +x backup.sh
./backup.sh /home/nthan/projects /home/nthan/backups
```

Giải thích các điểm đáng chú ý:

- `$(dirname "$SRC_DIR")` và `$(basename "$SRC_DIR")`: tách đường dẫn thành "thư mục cha" và "tên thư mục con", dùng cùng cờ `-C` của `tar` để khi giải nén lại không bị kèm theo cả đường dẫn tuyệt đối gốc.
- `find ... -mtime +7 -exec rm {} \;`: tìm các file có thời gian sửa đổi cách đây **hơn** 7 ngày rồi xóa — đây là cách tự động dọn dẹp backup cũ rất phổ biến trong production.
- Script kiểm tra `$?` sau bước quan trọng (`tar`) để biết lệnh trước có chạy thành công hay không trước khi tiếp tục — thói quen bắt buộc trong script tự động hóa, tránh việc script "âm thầm" chạy tiếp dù bước trước đã lỗi.

**Tự động hóa chạy định kỳ bằng `cron`:** để backup tự chạy mỗi ngày mà không cần gọi tay, đăng ký vào crontab của user:

```bash
crontab -e
# Them dong sau vao cuoi file de chay backup.sh moi ngay luc 2h sang:
0 2 * * * /home/nthan/backup.sh /home/nthan/projects /home/nthan/backups >> /home/nthan/backup.log 2>&1
```

- Cú pháp 5 trường đầu của `cron` theo thứ tự: phút - giờ - ngày trong tháng - tháng - ngày trong tuần (`*` nghĩa là "mọi giá trị").
- `>> file.log 2>&1`: nối (append) cả `stdout` lẫn `stderr` vào 1 file log duy nhất (xem lại cơ chế redirection ở tài liệu terminal, mục 8), để có thể xem lại lịch sử chạy backup tự động sau này.

### 12.2. Script giám sát log (log monitor) — cảnh báo khi log xuất hiện từ khóa lỗi

```bash
#!/bin/bash
# monitor_log.sh - theo doi 1 file log, canh bao ra man hinh khi phat hien tu khoa loi

LOG_FILE="$1"
TU_KHOA="${2:-ERROR}"   # ${var:-default}: dung "ERROR" neu tham so 2 khong duoc truyen vao

if [ -z "$LOG_FILE" ]; then   # -z: chuoi rong (xem lai muc 5)
    echo "Cach dung: $0 <duong_dan_file_log> [tu_khoa_can_canh_bao]"
    exit 1
fi

if [ ! -f "$LOG_FILE" ]; then
    echo "Loi: file log '$LOG_FILE' khong ton tai"
    exit 1
fi

echo "Dang giam sat '$LOG_FILE', canh bao khi gap tu khoa '$TU_KHOA' (Ctrl+C de dung)..."

# tail -F: theo doi file lien tuc, tu dong bam theo neu file bi xoay vong (log rotate)
tail -F "$LOG_FILE" | while read -r dong; do
    if echo "$dong" | grep -qi "$TU_KHOA"; then
        # -q: khong in ket qua grep, chi can biet co khop hay khong (ma thoat cua grep)
        echo "[CANH BAO $(date +%H:%M:%S)] Phat hien '$TU_KHOA': $dong"
    fi
done
```

Cách dùng:

```bash
chmod +x monitor_log.sh
./monitor_log.sh /var/log/syslog "error"
```

Giải thích các điểm đáng chú ý:

- `tail -F` (viết hoa) khác `tail -f` (viết thường, đã học ở tài liệu terminal mục 7): `-F` vẫn tiếp tục theo dõi đúng file dù file bị đổi tên/xoay vòng (log rotation, cơ chế logrotate hay dùng trên server để tránh file log phình quá to) — an toàn hơn `-f` cho việc giám sát dài hạn.
- `tail -F "$LOG_FILE" | while read -r dong; do ... done`: nối `tail` với vòng lặp `while` qua pipe — mỗi dòng log mới xuất hiện sẽ được đọc và kiểm tra ngay lập tức, không cần polling (kiểm tra lặp lại thủ công theo chu kỳ).
- `${2:-ERROR}`: cú pháp tham số mặc định — nếu người dùng không truyền tham số thứ 2 (từ khóa cần cảnh báo), script tự dùng `"ERROR"` làm giá trị mặc định.

> Hai script trên minh họa cách ghép nối kiến thức đã học (biến, điều kiện, tham số dòng lệnh, vòng lặp, hàm dựng sẵn của hệ thống) thành công cụ thực dụng — đây chính là kỹ năng cốt lõi của một kỹ sư Linux: viết script nhỏ, đáng tin cậy, để tự động hóa các tác vụ lặp đi lặp lại thay vì làm thủ công.
