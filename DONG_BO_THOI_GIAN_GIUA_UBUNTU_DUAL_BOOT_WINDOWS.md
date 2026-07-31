# CÁCH ĐỒNG BỘ THỜI GIAN GIỮA UBUNTU VÀ WINDOWS KHI DUAL BOOT

## 1. Tạo Registry thật chính xác

Bấm `Windows + R`, gõ `regedit` → `Enter`.

Đi đến đúng đường dẫn: `HKEY_LOCAL_MACHINE\SYSTEM\CurrentControlSet\Control\TimeZoneInformation`

Nhìn sang khung bên phải, chuột phải tạo register tên `RealTimeIsUniversal` với:

- Kiểu: `REG_DWORD (32-bit)`

- Nhấn đúp vào `RealTimeIsUniversal`, nhập giá trị: `1` (hệ hex hay dec đều là 1)

Thoát và restart máy.

## 2. Đặt đồng hồ phần cứng về đúng giờ UTC trong Ubuntu

Sau khi đã có registry, cần đảm bảo RTC đang chạy giờ UTC.

Khởi động vào Ubuntu, mở Terminal:

Kiểm tra trạng thái:

```bash
timedatectl status
```

Dòng `RTC in local TZ` phải là `no` (nếu là yes thì Ubuntu vẫn đang dùng giờ địa phương).

Đưa Ubuntu về dùng UTC và đồng bộ RTC theo giờ hệ thống:

```bash
sudo timedatectl set-local-rtc 0
```

Xác định vị trí thực của `hwclock`

```bash
which hwclock
```

hoặc tìm trực tiếp:

```bash
ls /sbin/hwclock
ls /usr/sbin/hwclock
```

Nếu tìm thấy (thường ở `/sbin/hwclock` hoặc `/usr/sbin/hwclock`), bạn chỉ cần dùng đường dẫn tuyệt đối với `sudo`.

Chạy lệnh với đường dẫn đầy đủ, giả sử `hwclock` nằm ở `/sbin/hwclock`:

```bash
sudo /sbin/hwclock --systohc
```

Nếu là `/usr/sbin/hwclock` thì:

```bash
sudo /usr/sbin/hwclock --systohc
```

Hệ thống sẽ không báo lỗi “command not found” nữa.

Nếu vẫn báo “not found” – kiểm tra gói `util-linux`. Rất hiếm, nhưng có thể gói bị lỗi. Kiểm tra bằng:

```bash
dpkg -L util-linux | grep hwclock
```

Nếu không thấy file nào, cài lại gói:

```bash
sudo apt update
sudo apt install --reinstall util-linux
```

Ghi giờ hệ thống (UTC) vào đồng hồ phần cứng.

```bash
sudo hwclock --systohc
```

Sau khi chạy xong, gõ:

```bash
date
```

Trong Ubuntu để xác nhận giờ hiển thị đúng thực tế (múi giờ của bạn). Rồi tắt Ubuntu hẳn (Shut Down, không Restart).

## 3. Tắt Fast Startup trong Windows

Fast Startup khiến Windows “ngủ đông nhân” khi tắt máy, dễ làm kẹt giờ cũ.

Vào `Control Panel` → `Power Options` → `Choose what the power buttons do`.

Bấm `Change settings that are currently unavailable`.

Bỏ dấu tích `Turn on fast startup` (recommended) → `Save changes`.

Shut down máy hoàn toàn (đừng Restart), rồi bật lại vào Windows.

## 4. Vào Windows, đồng bộ giờ thủ công

Sau khi boot vào Windows (với Fast Startup đã tắt), giờ vẫn có thể sai vài phút hoặc sai múi giờ, nhưng lúc này Windows đã hiểu RTC là UTC.

Kích chuột phải đồng hồ góc phải → `Adjust date/time`.

Bật `Set time automatically` và `Set time zone automatically` (hoặc chọn đúng múi giờ thủ công).

Nhấn nút `Sync now` để Windows lấy giờ chuẩn từ Internet.

Nếu không sync được, tạm tắt cả hai tự động, chỉnh giờ gần đúng, rồi bật lại.

Giờ trên Windows sẽ trở về đúng múi giờ địa phương của bạn.

## 5. Kiểm tra lần cuối

Sau khi Windows có giờ đúng, Restart qua Ubuntu kiểm tra giờ vẫn đúng, rồi restart lại qua Windows kiểm tra lần nữa.

Nếu Windows vẫn tự ý đổi giờ sai sau vài lần khởi động, mở `Services (services.msc)`, tìm `Windows Time`, chuột phải → `Properties` → `Startup type` chọn `Automatic (Delayed Start)` để nó không chạy quá sớm khi chưa có mạng.
