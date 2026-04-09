#include <iostream>
using namespace std;

/*
 * ==========================================
 * 主题：继承中的对象模型
 * ==========================================
 *
 * 问题：派生类对象在内存中是如何存储的？
 *
 * 答案：基类成员在派生类对象的"前面"，按继承顺序排列
 */

class Base {
public:
    int baseVar = 100;
    void showBase() {
        cout << "Base::showBase() baseVar=" << baseVar << endl;
    }
};

class Derived : public Base {
public:
    int derivedVar = 200;
    void showDerived() {
        cout << "Derived::showDerived() derivedVar=" << derivedVar << endl;
    }
};

class Derived2 : public Derived {
public:
    int derived2Var = 300;
    void showDerived2() {
        cout << "Derived2::showDerived2() derived2Var=" << derived2Var << endl;
    }
};


int main() {
    cout << "========== 继承中的对象模型 ==========" << endl;

    // ==================== 1. 查看对象大小 ====================
    cout << "\n----- 1. 对象大小 -----" << endl;
    cout << "sizeof(Base) = " << sizeof(Base) << " 字节" << endl;
    cout << "sizeof(Derived) = " << sizeof(Derived) << " 字节" << endl;
    cout << "sizeof(Derived2) = " << sizeof(Derived2) << " 字节" << endl;

    // ==================== 2. 内存布局图 ====================
    cout << "\n----- 2. 内存布局 -----" << endl;
    cout << "Base对象:" << endl;
    cout << "  [Base成员]" << endl;
    cout << "  [baseVar: 100]" << endl;
    cout << "  地址: " << (void*)static_cast<Base*>(new Derived()) << endl;

    cout << "\nDerived对象:" << endl;
    cout << "  [Base部分]  [Derived部分]" << endl;
    cout << "  [baseVar]   [derivedVar]" << endl;
    cout << "  100          200" << endl;

    cout << "\nDerived2对象:" << endl;
    cout << "  [Base部分] [Derived部分] [Derived2部分]" << endl;
    cout << "  [baseVar]  [derivedVar]  [derived2Var]" << endl;
    cout << "  100         200           300" << endl;

    // ==================== 3. 验证基类成员在前面 ====================
    cout << "\n----- 3. 地址验证 -----" << endl;
    Derived d;
    Base* ptr = &d;  // 基类指针指向派生类对象

    cout << "Derived对象地址: " << (void*)&d << endl;
    cout << "Base部分地址(ptr): " << (void*)ptr << endl;
    cout << "相同！说明Base部分的成员在Derived对象的前面" << endl;

    // ==================== 4. 通过指针访问不同部分 ====================
    cout << "\n----- 4. 指针访问 -----" << endl;
    Derived* dPtr = &d;
    Base* bPtr = &d;

    cout << "通过Derived*访问derivedVar: " << dPtr->derivedVar << endl;
    // cout << "通过Base*访问derivedVar: " << bPtr->derivedVar << endl; // 错误！
    // 基类指针指向派生类对象时，指针只看得见基类部分

    cout << "通过Base*访问baseVar: " << bPtr->baseVar << endl;
    cout << "通过Derived*访问baseVar: " << dPtr->baseVar << endl;


    // ==================== 总结 ====================
    cout << "\n========== 总结 ==========" << endl;
    cout << "1. 派生类对象包含基类成员（在前面）" << endl;
    cout << "2. 多层继承时，祖先类成员在对象的最前面" << endl;
    cout << "3. 基类指针指向派生类对象时，指向的是基类成员部分" << endl;
    cout << "4. 内存布局按声明顺序：祖先 → 父类 → 自身" << endl;

    return 0;
}
