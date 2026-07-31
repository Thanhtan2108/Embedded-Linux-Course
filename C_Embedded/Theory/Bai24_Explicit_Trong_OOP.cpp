/*
File: Explicit_Trong_Cpp.cpp
Mục đích: Giải thích keyword `explicit` trong C++ bằng ví dụ có và không dùng explicit
*/

#include <iostream>
using namespace std;

// ================= KHÔNG DÙNG explicit =================
class Temperature_NoExplicit {
public:
    int value;

    Temperature_NoExplicit(int v) : value(v) {}
};

void printTemp_NoExplicit(Temperature_NoExplicit t) {
    cout << "Temperature_NoExplicit: " << t.value << endl;
}

// ================= CÓ DÙNG explicit =================
class Temperature_Explicit {
public:
    int value;

    explicit Temperature_Explicit(int v) : value(v) {}
};

void printTemp_Explicit(Temperature_Explicit t) {
    cout << "Temperature_Explicit: " << t.value << endl;
}

int main() {
    cout << "=== KHONG DUNG explicit ===" << endl;
    printTemp_NoExplicit(25); 
    // int 25 TỰ ĐỘNG chuyển thành Temperature_NoExplicit

    cout << "\n=== CO DUNG explicit ===" << endl;
    // printTemp_Explicit(30); // ❌ LỖI BIÊN DỊCH

    printTemp_Explicit(Temperature_Explicit(30)); // ✅ Phải chuyển đổi tường minh

    return 0;
}

/*
KẾT LUẬN:
- Không dùng explicit: cho phép implicit conversion (chuyển đổi ngầm)
- Dùng explicit: bắt buộc chuyển đổi tường minh → code an toàn, rõ ràng hơn
*/
