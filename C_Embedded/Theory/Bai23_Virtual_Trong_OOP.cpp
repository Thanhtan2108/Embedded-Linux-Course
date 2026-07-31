/*
File: Virtual_Trong_Cpp.cpp
Mục đích: Giải thích keyword `virtual` trong C++ bằng ví dụ có và không dùng virtual
*/

#include <iostream>
using namespace std;

// ================= KHÔNG DÙNG VIRTUAL =================
class Animal_NoVirtual {
public:
    void speak() {
        cout << "Animal_NoVirtual: some sound" << endl;
    }
};

class Dog_NoVirtual : public Animal_NoVirtual {
public:
    void speak() {
        cout << "Dog_NoVirtual: bark!" << endl;
    }
};

// ================= CÓ DÙNG VIRTUAL =================
class Animal_Virtual {
public:
    virtual void speak() {
        cout << "Animal_Virtual: some sound" << endl;
    }

    // Destructor nên là virtual khi dùng đa hình
    virtual ~Animal_Virtual() {}
};

class Dog_Virtual : public Animal_Virtual {
public:
    void speak() override {
        cout << "Dog_Virtual: bark!" << endl;
    }
};

int main() {
    cout << "=== KHONG DUNG virtual ===" << endl;
    Animal_NoVirtual* a1 = new Dog_NoVirtual();
    a1->speak(); // Gọi theo kiểu con trỏ -> Animal_NoVirtual

    cout << "\n=== CO DUNG virtual ===" << endl;
    Animal_Virtual* a2 = new Dog_Virtual();
    a2->speak(); // Gọi đúng hàm của Dog_Virtual

    delete a1;
    delete a2;

    return 0;
}

/*
KẾT LUẬN:
- Không dùng virtual: hàm được gọi dựa trên KIỂU CON TRỎ (compile-time binding)
- Có dùng virtual: hàm được gọi dựa trên KIỂU ĐỐI TƯỢNG THỰC (runtime polymorphism)
*/
