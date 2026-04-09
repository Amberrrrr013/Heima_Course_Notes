#include <iostream>
using namespace std;

/*
 * ==========================================
 * 主题：虚析构函数 - 解决内存泄漏
 * ==========================================
 *
 * 问题：
 * 如果基类指针指向派生类对象，delete时只会调用基类析构函数
 * 派生类的析构函数不会被调用，导致内存泄漏！
 *
 * 解决：
 * 将基类析构函数声明为virtual
 *
 * ==========================================
 * 虚析构函数原理详解
 * ==========================================
 *
 * 1. 为什么普通析构函数有问题？
 *    Base* b = new Derived();
 *    delete b;  // 编译器只看指针类型Base*，不看去向的实际对象
 *    // 所以只调用Base::~Base()，Derived::~Derived()被忽略
 *
 * 2. virtual做了什么？
 *    当析构函数声明为virtual后，对象内部会多一个"虚表指针(vptr)"
 *    虚表指针指向"虚函数表(vtable)"
 *
 * 3. 虚函数表内容：
 *    Derived对象的虚表：
 *      槽位0: &Derived::~Derived  (派生类析构函数地址)
 *      槽位1: &Derived::show      (派生类show地址)
 *
 *    Base对象的虚表：
 *      槽位0: &Base::~Base        (基类析构函数地址)
 *      槽位1: &Base::show        (基类show地址)
 *
 * 4. delete基类指针时发生了什么？
 *    delete b;
 *    → 发现b是指向Base类型的指针
 *    → 通过vptr找到对象的实际类型（Derived）
 *    → 查表调用 Derived::~Derived()
 *    → 再调用 Base::~Base()
 *    → 完整销毁，无内存泄漏！
 *
 * ==========================================
 * 内存布局示意图
 * ==========================================
 *
 * Derived对象（当Base有virtual函数时）:
 * ┌─────────────────────────────────┐
 * │ vptr ──→ [虚函数表vtable]        │
 * ├─────────────────────────────────┤
 * │ Base部分: baseVar               │
 * │ Derived部分: derivedVar         │
 * └─────────────────────────────────┘
 *
 * 虚函数表:
 * ┌─────────────────────────────────┐
 * │ 槽位0: &Derived::~Derived 覆盖   │
 * │ 槽位1: &Derived::show     覆盖   │
 * └─────────────────────────────────┘
 */

// =========================================
// 1. 普通析构函数的类（有问题）
// =========================================
// 这个类有问题：虽然有virtual函数show，但析构函数不是virtual
// 关键点：只要类有virtual函数，就应该把析构函数也声明为virtual！
class Base {
public:
    Base() {
        cout << "[Base构造]" << endl;
    }

    // 普通析构函数 = 非虚析构函数
    // 问题：当Base*指向Derived对象时，delete只调用~Base()
    ~Base() {
        cout << "[Base析构]" << endl;
    }

    virtual void show() {
        cout << "[Base] show" << endl;
    }
};


// =========================================
// 1. 派生类：模拟分配资源的场景
// =========================================
// 这个类分配了内存，如果析构函数没被调用，会内存泄漏！
class Derived : public Base {
private:
    int* data;  // 模拟堆内存分配

public:
    Derived() {
        data = new int[100];  // 分配内存
        cout << "[Derived构造] 分配内存" << endl;
    }

    ~Derived() {
        // ★★★ 这个析构函数不会被调用！★★★
        // 因为delete base指针时，编译器只认~Base()
        delete[] data;
        cout << "[Derived析构] 释放内存" << endl;
    }

    void show() override {
        cout << "[Derived] show" << endl;
    }
};


// =========================================
// 2. 虚析构函数的基类（正确做法）
// =========================================
// 关键：virtual destructor保证了多态析构时调用正确顺序
class BaseVirtual {
public:
    BaseVirtual() {
        cout << "[BaseVirtual构造]" << endl;
    }

    // virtual析构函数 = 虚析构函数
    // 有了virtual关键字，delete时：
    //   1. 通过vptr找到实际类型（DerivedVirtual）
    //   2. 调用~DerivedVirtual()  ← 关键！
    //   3. 调用~BaseVirtual()
    virtual ~BaseVirtual() {
        cout << "[BaseVirtual析构]" << endl;
    }
};


// =========================================
// 2. 虚析构函数的派生类
// =========================================
// 因为基类析构是virtual，这个类的析构函数一定会被调用
class DerivedVirtual : public BaseVirtual {
private:
    int* data;  // 模拟堆内存分配

public:
    DerivedVirtual() {
        data = new int[100];
        cout << "[DerivedVirtual构造] 分配内存" << endl;
    }

    ~DerivedVirtual() {
        // ✓ 虚析构函数确保这个析构函数会被调用！
        delete[] data;
        cout << "[DerivedVirtual析构] 释放内存" << endl;
    }
};


int main() {
    cout << "========== 虚析构函数 ==========" << endl;

    // =========================================
    // 1. 普通析构函数的问题
    // =========================================
    cout << "\n----- 1. 普通析构函数问题 -----" << endl;
    {
        Derived* d = new Derived();
        Base* b = d;  // 基类指针指向派生类对象（多态的常见用法）

        cout << "delete基类指针:" << endl;
        // 问题根源：
        //   - 编译器只看指针类型：Base*
        //   - 不关心它实际指向什么类型
        //   - 所以只调用~Base()，忽略~Derived()
        delete b;
        cout << "   → 内存泄漏！Derived的data未被释放！" << endl;
    }

    cout << endl;

    // =========================================
    // 2. 虚析构函数的正确行为
    // =========================================
    cout << "----- 2. 虚析构函数正确行为 -----" << endl;
    {
        DerivedVirtual* d = new DerivedVirtual();
        BaseVirtual* b = d;

        cout << "delete基类指针:" << endl;
        // 正确做法：
        //   - 因为~BaseVirtual()是virtual
        //   - delete时通过vptr找到实际类型DerivedVirtual
        //   - 先调用~DerivedVirtual()释放data
        //   - 再调用~BaseVirtual()释放Base部分
        delete b;
        cout << "   → 正确！先调用DerivedVirtual析构，再调用BaseVirtual析构" << endl;
    }


    // ==================== 总结 ====================
    cout << "\n========== 总结 ==========" << endl;
    cout << "只要类有virtual函数，就要把析构函数也声明为virtual" << endl;
    cout << "语法: virtual ~类名() { }" << endl;
    cout << "作用：确保delete基类指针时，先调用派生类析构，再调用基类析构" << endl;

    return 0;
}
