# HỌC YOCTO PROJECT PART 1

## 1. Yocto là gì?

- Dự án Yocto là 1 dự án mã nguồn mở có mục đích là cung cấp các công cụ giúp xây dựng các hệ thống nhúng hoạt động trên hệ điều hành Linux với bất kỳ phần cứng nào

- Giúp giảm thiểu sự trùng lặp trong công việc, cung cấp tài nguyên và thông tin phục vụ cho cả người dùng mới và người dùng có kinh nghiệm

- Yocto Project là được hợp thành từ nhiều dự án mã nguồn mở nhỏ hơn như `Poky`, `BitBake` và `OpenEmbedded-Core`

## 2. Input - Output

### Input

- kernel configuration, Hardware, Packages đã được install

### Output

- Linux Kernel, Rootfs, Bootloader, Device Tree

## Install

[Xem document của hãng tại đây](https://docs.yoctoproject.org/)

Cài các gói:

```bash
sudo apt-get install gawk wget git diffstat unzip texinfo gcc bulid-essential chrpath socat cpio python3 python3-pip python3-pexpect xz-utils debianutils iputils-ping python3-git python3-jinja2 libegl1-mesa libsdl1.2-dev pylint3 python3-subunit mesa-common-dev zstd liblz4-tool
```
