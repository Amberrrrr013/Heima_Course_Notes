#include <iostream>
using namespace std;

/*
 * ==========================================
 * 主题：多态的原理剖析
 * ==========================================
 *
 * 核心概念：
 * 1. 虚函数表（vtable）：存储虚函数地址的表
 * 2. 虚函数指针（vptr）：每个对象包含的指向虚函数表的指针
 * 3. 动态绑定：通过 vptr 找到 vtable，再找到实际函数地址
 */

class Animal {
public:
    Animal() {
        cout << "[Animal] 构造函数" << endl;
    }

    virtual void speak() {
        cout << "[Animal] 动物发出声音" << endl;
    }

    virtual void eat() {
        cout << "[Animal] 动物吃东西" << endl;
    }

    virtual ~Animal() {
        cout << "[Animal] 虚析构函数" << endl;
    }
};


class Dog : public Animal {
public:
    Dog() {
        cout << "[Dog] 构造函数" << endl;
    }

    void speak() override {
        cout << "[Dog] 汪汪汪！" << endl;
    }

    void eat() override {
        cout << "[Dog] 狗吃狗粮" << endl;
    }

    ~Dog() {
        cout << "[Dog] 析构函数" << endl;
    }
};


/*
 * ==========================================
 * 原理图示：
 *
 * 对象内存布局：
 * ┌─────────────────┐
 * │   vptr (指针)    │ ──→ 指向 vtable
 * ├─────────────────┤
 * │   其他成员变量   │
 * └─────────────────┘
 *
 * 虚函数表 (vtable)：
 * ┌─────────────────┬─────────────────┐
 * │  speak() 地址   │  eat() 地址     │
 * └─────────────────┴─────────────────┘
 *
 * 多态调用过程：
 * 1. 通过对象找到 vptr
 * 2. 通过 vptr 找到 vtable
 * 3. 在 vtable 中找到函数地址
 * 4. 调用实际函数
 */

// 演示函数
void testPrinciple() {
    cout << "\n----- 原理演示 -----" << endl;

    // 基类指针指向派生类对象
    Animal* p = new Dog();

    // 多态调用：运行时通过 vptr 确定实际调用
    p->speak();  // 输出: [Dog] 汪汪汪！
    p->eat();    // 输出: [Dog] 狗吃狗粮

    // 非虚函数：不走 vtable，直接调用
    // p->show();  // 如果 show() 不是虚函数，调用 Animal 版本

    delete p;
}


// ==================== sizeof 演示 ====================
class WithoutVirtual {
    int a;
    double b;
};

class WithVirtual {
    int a;
    double b;
    virtual void func() {}
};

void testSizeof() {
    cout << "\n----- sizeof 演示 -----" << endl;
    cout << "无虚函数类大小: " << sizeof(WithoutVirtual) << " 字节" << endl;
    cout << "  (只包含成员变量)" << endl;
    cout << "有虚函数类大小: " << sizeof(WithVirtual) << " 字节" << endl;
    cout << "  (包含成员变量 + vptr)" << endl;
    cout << "vptr 指针大小: " << sizeof(void*) << " 字节 (64位系统)" << endl;
}


/*
 * ==========================================
 * 多态的代价：
 * 1. 每个包含虚函数的类都有一个 vtable
 * 2. 每个对象增加一个 vptr 指针（4/8字节）
 * 3. 每次虚函数调用都有间接寻址开销
 * 4. vtable 可能影响指令缓存
 *
 * 多态的优势：
 * 1. 可扩展性：新增派生类无需修改基类代码
 * 2. 接口统一：可以用基类指针操作多种派生类对象
 * 3. 模块化：不同模块可以独立开发和测试
 */


// ==================== 重写细节 ====================
class Base {
public:
    virtual void method1() { cout << "[Base] method1" << endl; }
    virtual void method2() { cout << "[Base] method2" << endl; }
    virtual void method3() { cout << "[Base] method3" << endl; }
};

class Derived : public Base {
public:
    // 重写 method1 和 method2
    void method1() override { cout << "[Derived] method1" << endl; }
    void method2() override { cout << "[Derived] method2" << endl; }

    // method3 未重写，继承自 Base
};

void testOverride() {
    cout << "\n----- 重写细节 -----" << endl;
    Derived d;
    Base* p = &d;

    p->method1();  // Derived 版本（被重写）
    p->method2();  // Derived 版本（被重写）
    p->method3();  // Base 版本（未重写，继承）
}


int main() {
    cout << "========== 多态的原理剖析 ==========" << endl;

    testPrinciple();
    testSizeof();
    testOverride();

    cout << "\n========== 总结 ==========" << endl;
    cout << "vtable: 虚函数表，存储虚函数地址" << endl;
    cout << "vptr: 虚函数指针，每个对象独有，指向 vtable" << endl;
    cout << "动态绑定: 运行时通过 vptr 找到实际函数地址" << endl;
    cout << "代价: 额外内存（vptr）+ 间接调用开销" << endl;
    cout << "override: 显式重写，虚函数表会被更新" << endl;
}
