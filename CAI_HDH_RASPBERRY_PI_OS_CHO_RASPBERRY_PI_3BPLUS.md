# CÀI HỆ ĐIỀU HÀNH RASPBERRY PI OS CHO RASPBERRY PI 3B+

## 1. Cài phần mềm Raspberry Pi Imager

[Tải phần mềm tại đây](https://www.raspberrypi.com/software/)

## 2. Chuẩn bị thẻ SD card 16GB trở lên và 1 đầu đọc thẻ SD 3.0

## 3. Mở phần mềm Raspberry Pi Imager để tiến hành cài đặt

### 3.1. Device

Trên màn hình, bấm vào dòng chữ `Raspberry Pi 3` (dòng thứ ba trong danh sách).

Bấm `NEXT`

> Lưu ý: Dù Pi 3B+ hỗ trợ 64-bit, nhưng ở bước này chỉ cần chọn đúng model là đủ.

![device](./images/device.png)

### 3.2. OS

Chọn `Raspberry Pi OS (64-bit)` (dòng đầu tiên, có chữ Recommended) rồi bấm `NEXT`.

![OS](./images/OS.png)

### 3.3. Storage

Chọn vào dòng chữ `Kingston DataTraveler 3.0 USB Device` (để đánh dấu ổ đĩa đó) rồi bấm nút `NEXT` ở góc dưới bên phải màn hình.

> Lưu ý: `Kingston DataTraveler 3.0 USB Device` là tên của thẻ SD cắm vào, chọn cho đúng tên.

![storage](./images/storage.png)

### 3.4. Customisation

#### 3.4.1. Hostname

Nhập tên hostname vào ô trống (ví dụ: `pi`, chỉ dùng chữ, số và dấu gạch ngang), sau đó bấm nút `NEXT` để sang bước cấu hình tiếp theo.

Đây là tên của pi khi giao tiếp ra ngoài mạng Internet

![hostname](./images/hostname.png)

#### 3.4.2. Localisation

Ở Việt Nam:

- Capital city: Hanoi (Vietnam) ✔

- Time zone: Asia/Ho_Chi_Minh ✔

- Keyboard layout: us (bàn phím Mỹ, chuẩn cho người Việt) ✔

Bấm nút `NEXT` để sang bước tiếp theo (cấu hình User).

![localisation](./images/localisation.png)

#### 3.4.3. User

Tại đây, cần điền:

- Username: nhập `pi` (chỉ dùng chữ thường) (hoặc tên khác) - Tên này sẽ hiển thị trên terminal của Raspberry Pi.

- Password: nhập mật khẩu mong muốn (ví dụ: `raspberry` hoặc đặt mật khẩu riêng). Trong trường hợp này là `21.08`

- Confirm password: nhập lại đúng mật khẩu vừa gõ

Sau khi điền xong, bấm `NEXT`.

![user](./images/user.png)

#### 3.4.4. Wi-Fi

Tại bước này, bạn cần nhập mật khẩu của mạng WiFi vào ô `Password`, nhập lại vào ô `Confirm password`, rồi bấm `NEXT`.

> Lưu ý: Mật khẩu WiFi này là mật khẩu của router, KHÔNG phải mật khẩu đăng nhập `21.08`vừa đặt cho tài khoản `pi`.

![wi-fi](./images/wi-fi.png)

#### 3.4.5. Remote access

Tại bước này, hãy tích chọn (check) vào ô `Enable SSH` (nếu chưa được đánh dấu), giữ nguyên tùy chọn `Use password authentication` (đang được chọn như hình), rồi bấm `NEXT`.

![SSH](./images/SSH.png)

#### 3.4.5. Raspberry Pi Connect

`Raspberry Pi Connect` là dịch vụ truy cập từ xa mới của Raspberry Pi, nhưng để học nhúng Linux thì không nhất thiết phải dùng.

Không cần bật tính năng này, vì đã cấu hình `SSH` rồi, đủ để truy cập từ xa.

Bấm nút `SKIP CUSTOMISATION` (bỏ qua) vì không cần thiết, rồi bấm `NEXT` để sang bước ghi (Writing).

![Pi connect](./images/Pi%20connect.png)

### 3.5. Writting

Kiểm tra lại thông tin cho đúng, rồi bấm nút `WRITE` để bắt đầu ghi hệ điều hành vào USB.

Chờ đến khi hoàn thành.

![write image](./images/write%20image.png)

### 3.6. Done

Khi đã hoàn tất!

- Trên máy tính: Bấm nút `FINISH` để đóng phần mềm.

- Phần cứng: Rút USB ra khỏi laptop, cắm vào Raspberry Pi 3B+, cấp nguồn và bật lên. Pi sẽ tự động chạy hệ điều hành vừa cài.

## 4. Chuẩn bị nguồn cấp cho Pi

Raspberry Pi 3B+ cần nguồn điện có thông số kỹ thuật như sau:

- Điện áp (Voltage): 5V DC (yêu cầu chính xác là 5.1V). Điện áp đầu vào cho phép nằm trong khoảng 5V ± 5% (tức từ 4.75V đến 5.25V).

- Dòng điện (Current): Tối thiểu 2.5A. Nguồn 2A có thể đủ để khởi động, nhưng không đủ nếu bạn kết nối thêm các thiết bị ngoại vi (bàn phím, chuột, USB...) và có thể gây ra hiện tượng sụt áp, khiến Pi hoạt động không ổn định.

- Đầu nối (Connector): Micro USB.

- Công suất (Power): Khoảng 12.5W (5V x 2.5A).

💡 Lời khuyên khi chọn nguồn

- Nên dùng nguồn chính hãng: Tốt nhất bạn nên dùng nguồn Micro USB chính hãng 5.1V/2.5A của Raspberry Pi. Nó được thiết kế riêng, đảm bảo điện áp ổn định và dây dẫn chất lượng.

- Tránh dùng nguồn kém chất lượng: Nếu dùng nguồn không đạt chuẩn, điện áp có thể bị sụt dưới mức 4.63V (±5%). Khi đó, một biểu tượng tia sét màu vàng sẽ xuất hiện trên màn hình, báo hiệu Pi đang bị "thiếu điện" (undervoltage), dẫn đến giảm hiệu suất hoặc treo máy.

## 5. Dấu hiệu nhận biết Pi khởi động hay chưa

Có 2 dấu hiệu vật lý trực tiếp trên bo mạch để bạn biết Pi đã khởi động hay chưa:

### 5.1. Đèn báo nguồn PWR (màu ĐỎ)

- Vị trí: Nằm gần cạnh của bo mạch, gần chân cắm nguồn Micro USB.

- Trạng thái: Khi bạn cắm nguồn, đèn này sẽ sáng liên tục.

- Ý nghĩa: Pin đang được cấp nguồn ổn định (5V).

> Lưu ý: Nếu đèn đỏ nhấp nháy hoặc tắt, nghĩa là nguồn của bạn yếu (sụt áp), cần thay nguồn mạnh hơn.

### 5.2. Đèn báo hoạt động ACT (màu XANH LÁ)

- Vị trí: Nằm ngay cạnh đèn đỏ.

- Trạng thái:

  - Lúc cắm nguồn ban đầu: Đèn có thể sáng tĩnh hoặc không sáng.

  - Trong quá trình khởi động: Đèn sẽ nhấp nháy không đều (chớp chớp) – đây là dấu hiệu Pi đang đọc dữ liệu từ USB/Thẻ nhớ để boot hệ điều hành.

  - Sau khi khởi động xong: Đèn sẽ sáng tắt linh hoạt theo tác vụ (khi có hoạt động đọc/ghi dữ liệu).

✅ Kết luận:

Sau khi cắm nguồn:

- Nhìn đèn đỏ (PWR): Phải sáng liên tục.

- Nhìn đèn xanh (ACT): Nếu nó nhấp nháy liên tục trong khoảng 30-60 giây đầu, chắc chắn Pi đang chạy.

- Đợi khoảng 2 phút sau khi đèn xanh đã bớt nhấp nháy dữ dội (hoặc nhấp nháy chậm dần), bạn có thể thử lệnh trên CMD

```bash
ping pi.local
```

để kiểm tra kết nối mạng.

> Mẹo: Nếu chỉ có đèn đỏ sáng mà đèn xanh không hề nhấp nháy sau 1 phút, có thể USB chưa được ghi đúng cách hoặc Pi không nhận được bootloader.

## 6. Cách kết nối vào Pi khi không có màn rời, bàn phím và chuột

Vì đã cấu hình WiFi và SSH từ trước nên hoàn toàn có thể truy cập từ xa chỉ với laptop. Làm theo các bước sau:

### 6.1. Cấp nguồn cho Pi

Cắm nguồn vào Raspberry Pi 3B+. Chờ khoảng 1-2 phút để Pi khởi động hoàn toàn và kết nối WiFi tự động.

### 6.2. Tìm địa chỉ IP của Pi

Vì đã đặt `hostname` là `pi` (ở bước cấu hình trước), có thể dùng `hostname` để tìm IP mà không cần màn hình:

- Trên Windows: Mở Command Prompt (cmd) hoặc PowerShell, gõ lệnh:

```bash
ping pi.local
```

(Nếu không được, thử `ping pi`)

- Trên Mac/Linux: Mở Terminal, gõ:

```bash
ping pi.local
```

- Hoặc dùng phần mềm quét IP như `Advanced IP Scanner` (miễn phí) để tìm thiết bị có tên `pi` trong mạng hoặc có tên nhà sản xuất `Raspberry Pi Foundation`.

Địa chỉ IP sẽ có dạng `192.168.x.x` (ví dụ: `192.168.1.10`) hoặc IPv6. Ghi lại IP này.

### 6.3. Kết nối SSH từ laptop

- Trên Windows (dùng PowerShell hoặc CMD):

```bash
ssh pi@<địa_chỉ_IP>
```

Ví dụ: `ssh pi@192.168.1.10`

- Trên Mac/Linux (dùng Terminal):

Lệnh tương tự:

```bash
ssh pi@192.168.1.10
```

- Nếu không có SSH trên Windows: Bạn có thể cài [PuTTY](https://www.chiark.greenend.org.uk/~sgtatham/putty/latest.html), nhập IP Pi vào ô Host Name, chọn SSH, rồi bấm Open.

  - Host Name (or IP address): Nhập địa chỉ IP của Pi (ví dụ: `192.168.1.10`) hoặc nhập hostname là `raspberrypi.local`

  - Port: Giữ nguyên là `22`

  - Connection type: Chọn SSH (đang được chọn như hình)

  Sau đó bấm nút Open để bắt đầu kết nối. Lần đầu sẽ có cảnh báo, bạn bấm `Accept` (hoặc `Yes`) là được.

![PuTTY](./images/PuTTY.png)

### 6.4. Đăng nhập

Khi được hỏi:

- Password: nhập `21.08` (mật khẩu bạn đã đặt cho user `pi`).

Lần đầu kết nối, sẽ có thông báo về "fingerprint" – bạn gõ `yes` để xác nhận.

🎉 Thành công

Sẽ thấy dấu nhắc lệnh `pi@raspberrypi:~ $` – đây là terminal của Pi, bạn có thể bắt đầu gõ lệnh Linux để học nhúng.

### 6.4. Thực hiện chạy với termianl của pi lần đầu tiên

Kiểm tra địa chỉ IP của `pi`

```bash
hostname -I
```

-> Kết quả IPv4 và IPv6

```bash
192.168.1.37 2402:800:62c7:9518:ba27:ebff:fe59:a2a
```

Kiểm tra phiên bản hệ điều hành

```bash
uname -a
```

-> Kết quả

```bash
Linux pi 6.18.34+rpt-rpi-v8 #1 SMP PREEMPT Debian 1:6.18.34-1+rpt1 (2026-06-09) aarch64 GNU/Linux
```

Kiểm tra phiên bản kernel

```bash
uname -r
```

-> Kết quả

```bash
6.18.34+rpt-rpi-v8
```

Cập nhật hệ thống (quan trọng):

```bash
sudo apt update && sudo apt upgrade -y
```

Khi vẫn còn kết nối với wifi hiện tại (và đã SSH được), có thể thêm thông tin mạng wifi khác vào Pi, để khi mất kết nối wifi hiện tại, Pi sẽ tự động chuyển sang mạng wifi khác đó.

Vì bạn đang dùng Raspberry Pi OS Bookworm với NetworkManager, bạn có thể thêm mạng mới bằng lệnh (thực hiện khi đang ở nhà):

```bash
sudo nmcli device wifi connect "tên_wifi_khác" password "mật_khẩu_wifi_khác"
```

Lệnh này sẽ lưu thông tin mạng wifi khác vào NetworkManager. Từ nay, khi Pi khởi động và không thấy "Thanh Tan", nó sẽ tự động tìm và kết nối với wifi khác (nếu trong vùng phủ sóng).

## 7. Lập trình trên Pi

Khám phá GPIO (đặc trưng của nhúng)

- Cài thư viện Python GPIO:

```bash
sudo apt install python3-gpiozero python3-pigpio
```

- Cài thư viện C GPIO:

```bash
sudo apt update
sudo apt install pigpio
```

- Sau đó thử bật/tắt một đèn LED (cần mạch ngoài) hoặc đọc trạng thái nút nhấn.

Ví dụ:

- blink_led bằng Python

🔌 Kết nối phần cứng

Chân GPIO Kết nối

GPIO 17 (chân vật lý số 11) → Điện trở 220Ω → Anode (+ dài) của LED

GND (chân vật lý số 6 hoặc 9) → Cathode (- ngắn) của LED

📝 Code Python (dùng thư viện gpiozero)

Tạo file `led_blink.py`:

```bash
nano led_blink.py
```

Sao chép nội dung sau:

```python
from gpiozero import LED
from time import sleep

# Khởi tạo LED trên chân GPIO 17

led = LED(17)

print("Bắt đầu nhấp nháy LED (Ctrl+C để dừng)")
try:
    while True:
        led.on()        # Bật LED
        sleep(0.5)      # Chờ 0.5 giây
        led.off()       # Tắt LED
        sleep(0.5)      # Chờ 0.5 giây
except KeyboardInterrupt:
    print("Đã dừng chương trình")
finally:
    led.off()          # Tắt LED trước khi thoát
```

Chạy chương trình:

```bash
python3 led_blink.py
```

💡 Giải thích

- `LED(17)` tạo đối tượng điều khiển chân GPIO 17.
- `led.on()` đưa mức cao (3.3V) ra chân → LED sáng.
- `led.off()` đưa mức thấp (0V) → LED tắt.
- `sleep(0.5)` tạo trễ 0.5 giây.
- Vòng lặp `while True` làm LED nhấp nháy liên tục.
- `KeyboardInterrupt` bắt tổ hợp phím `Ctrl+C` để dừng và tắt LED sạch sẽ.

🔧 Nếu bạn muốn bật/tắt theo yêu cầu (không tự động)

Tạo file `led_control.py`:

```python
from gpiozero import LED

led = LED(17)

while True:
    cmd = input("Nhập 'on' để bật, 'off' để tắt, 'quit' để thoát: ")
    if cmd == 'on':
        led.on()
    elif cmd == 'off':
        led.off()
    elif cmd == 'quit':
        led.off()
        break
    else:
        print("Lệnh không hợp lệ!")
```

⚠️ Lưu ý an toàn: Không nối trực tiếp LED vào chân GPIO mà không có điện trở (sẽ làm hỏng LED và có thể hỏng chân GPIO).

Điện trở `220Ω–330Ω` là an toàn.

Đảm bảo chân dài của LED (anode) nối với GPIO, chân ngắn (cathode) nối với GND.

- blink_led bằng C

🔌 Kết nối phần cứng (giống như với Python)

Chân GPIO Kết nối

GPIO 17 (chân vật lý số 11) → Điện trở 220Ω → Anode (+ dài) của LED

GND (chân vật lý số 6 hoặc 9) → Cathode (- ngắn) của LED

📝 Hướng dẫn chi tiết từng bước

Bước 1: Cài đặt thư viện pigpio: Trên terminal của Raspberry Pi (qua SSH), chạy lệnh sau để cài đặt thư viện pigpio (nếu chưa cài):

```bash
sudo apt update
sudo apt install pigpio
```

Bước 2: Tạo file mã nguồn C, ví dụ led_blink.c:

```bash
nano led_blink.c
```

Bước 3: Viết code C

```c
# include <stdio.h>
# include <pigpio.h>  // Thư viện pigpio cho GPIO
# include <unistd.h>  // Thư viện cho hàm sleep

// Định nghĩa chân GPIO sử dụng (GPIO 17)
# define LED_PIN 17

int main(int argc, char *argv[]) {
    // Khởi tạo kết nối đến pigpio daemon
    // Trả về 0 nếu thành công, <0 nếu thất bại
    if (gpioInitialise() < 0) {
        fprintf(stderr, "Khởi tạo pigpio thất bại!\n");
        return 1;
    }

    // Thiết lập chân GPIO 17 là chân OUTPUT (xuất tín hiệu)
    gpioSetMode(LED_PIN, PI_OUTPUT);

    printf("Bắt đầu nhấp nháy LED (nhấn Ctrl+C để dừng)\n");

    // Vòng lặp vô hạn để nhấp nháy LED
    while (1) {
        gpioWrite(LED_PIN, 1);  // Bật LED (mức HIGH)
        sleep(1);               // Chờ 1 giây

        gpioWrite(LED_PIN, 0);  // Tắt LED (mức LOW)
        sleep(1);               // Chờ 1 giây
    }

    // Giải phóng tài nguyên pigpio (phần này sẽ không chạy vì vòng lặp vô hạn)
    gpioTerminate();
    return 0;
}
```

Giải thích code:

- `# include <pigpio.h>`: Khai báo sử dụng thư viện pigpio.
- `gpioInitialise()`: Hàm này phải được gọi đầu tiên để khởi tạo kết nối tới pigpio daemon.
- `gpioSetMode(LED_PIN, PI_OUTPUT)`: Thiết lập chân GPIO 17 là chân đầu ra (Output).
- `gpioWrite(LED_PIN, 1)`: Ghi giá trị 1 (mức điện áp cao) ra chân GPIO, làm LED sáng.
- `gpioWrite(LED_PIN, 0)`: Ghi giá trị 0 (mức điện áp thấp) ra chân GPIO, làm LED tắt.
- `sleep(1)`: Tạm dừng chương trình trong 1 giây.
- `gpioTerminate()`: Giải phóng tài nguyên và kết thúc kết nối pigpio.

Bước 4: Biên dịch chương trình: Để biên dịch code C, bạn cần liên kết với thư viện pigpio. Chạy lệnh sau:

```bash
gcc -o led_blink led_blink.c -lpigpio -lrt -lpthread
```

Giải thích lệnh biên dịch:

- `gcc`: Trình biên dịch C.
- `-o led_blink`: Đặt tên cho file thực thi đầu ra là led_blink.
- `led_blink.c`: File mã nguồn cần biên dịch.
- `-lpigpio -lrt -lpthread`: Liên kết chương trình với các thư viện cần thiết của pigpio.

Bước 5: Chạy chương trình bằng lệnh:

```bash
sudo ./led_blink
```

> Lưu ý: Bạn cần sử dụng sudo vì chương trình cần quyền truy cập phần cứng.

- Để dừng chương trình, nhấn tổ hợp phím `Ctrl + C`.

💡 So sánh với Python

Viết bằng C sẽ cho bạn hiệu suất cao hơn và khả năng kiểm soát phần cứng chi tiết hơn, rất phù hợp cho các ứng dụng nhúng yêu cầu thời gian thực. Tuy nhiên, code sẽ dài hơn và đòi hỏi bạn phải tự quản lý bộ nhớ cũng như biên dịch thủ công.

Làm quen với các lệnh cơ bản:

- `ls`, `cd`, `pwd` (quản lý thư mục)

- `nano` hoặc `vim` (soạn thảo file)

- `cat`, `grep`, `ps`, `top` (xem tiến trình, tìm kiếm)

Tìm hiểu về device tree và module kernel – đây là nền tảng của nhúng Linux.
