#include <iostream>
using namespace std;

// struct 默认 public
struct StructDemo {
    // 默认 public（未声明访问权限）
    int a;
    string name;

    // 构造函数
    StructDemo(int _a, string _name) : a(_a), name(_name) {}

    // 成员函数
    void show() {
        cout << "a=" << a << ", name=" << name << endl;
    }
};

// class 默认 private
class ClassDemo {
    // 默认 private（未声明访问权限）
    int a;
    string name;

public:
    // 构造函数
    ClassDemo(int _a, string _name) : a(_a), name(_name) {}

    // 成员函数
    void show() {
        cout << "a=" << a << ", name=" << name << endl;
    }
};


int main() {
    cout << "========== struct vs class 默认访问权限 ==========" << endl;

    // struct: 默认public，外部可直接访问成员
    StructDemo s(10, "struct");
    s.a = 99;              // ✅ OK，struct默认public
    s.show();

    // class: 默认private，外部不可直接访问成员
    ClassDemo c(10, "class");
    // c.a = 99;           // ❌ 编译错误，class默认private
    c.show();             // ✅ OK，通过公有函数访问

    cout << "\n========== 核心区别 ==========" << endl;
    cout << "struct 默认访问权限: public" << endl;
    cout << "class  默认访问权限: private" << endl;

    return 0;
}
