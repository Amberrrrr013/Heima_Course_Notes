#include <iostream>
using namespace std;

/*
 * ==========================================
 * 主题：菱形继承
 * ==========================================
 *
 * 菱形继承是一种特殊的多继承结构：
 *
 *       A（基类）
 *      / \
 *     B   C（中间类，继承A）
 *      \ /
 *       D（最终派生类，继承B和C）
 *
 * 问题：
 * 1. D对象有两份A的成员，数据冗余
 * 2. 通过B:: 和 C:: 访问A的成员，不一致
 *
 * 解决：虚继承
 */

class A {
public:
    int data = 100;

    void show() {
        cout << "[A] data=" << data << endl;
    }
};


// ==================== 1. 普通菱形继承（有问题）====================
class B : public A {};  // B继承A
class C : public A {};  // C继承A

class D : public B, public C {
    // D同时继承B和C
    // 问题：B和C各有一份A的成员
};


// ==================== 2. 虚继承（解决问题）====================
class AVirtual {
public:
    int data = 100;

    AVirtual() {
        cout << "[AVirtual构造]" << endl;
    }

    void show() {
        cout << "[AVirtual] show() data=" << data << endl;
    }
};

class BVirtual : virtual public AVirtual {};  // virtual虚继承
class CVirtual : virtual public AVirtual {};  // virtual虚继承

class DVirtual : public BVirtual, public CVirtual {
public:
    // 虚继承后，B和C共享一份AVirtual的成员
    // DVirtual从AVirtual继承show()
};


int main() {
    cout << "========== 菱形继承 ==========" << endl;

    // ==================== 1. 普通菱形继承的问题 ====================
    cout << "\n----- 1. 普通菱形继承（二义性）-----" << endl;
    D d;
    // d.data;        // 错误！二义性：不知道用B的还是C的
    d.B::data;       // 明确指定用B的data
    d.C::data;       // 明确指定用C的data
    d.B::show();     // 调用B继承的A的show
    d.C::show();     // 调用C继承的A的show
    // d.show();      // 错误！二义性

    cout << "B::data = " << d.B::data << endl;
    cout << "C::data = " << d.C::data << endl;
    cout << "注意：B和C各有一份data，数据冗余！" << endl;

    // ==================== 2. 虚继承解决问题 ====================
    cout << "\n----- 2. 虚继承（虚基类）-----" << endl;
    cout << "虚继承关键: virtual关键字" << endl;
    DVirtual dv;
    cout << "dv.data = " << dv.data << endl;  // 直接访问，无二义性！
    dv.show();      // 也没有二义性了！

    // ==================== 3. 内存布局（示意图）====================
    cout << "\n----- 3. 内存布局对比 -----" << endl;
    cout << "普通菱形继承(D):" << endl;
    cout << "  [B的A部分] [C的A部分] [D自身]" << endl;
    cout << "  data=100     data=100     (无data)" << endl;
    cout << "  → 两份A的成员，浪费内存" << endl;

    cout << "\n虚菱形继承(DVirtual):" << endl;
    cout << "  [共享的A部分] [B的B部分] [C的C部分] [D自身]" << endl;
    cout << "  data=100(共享)                          " << endl;
    cout << "  → 只有一份A的成员，节省内存" << endl;


    // ==================== 总结 ====================
    cout << "\n========== 总结 ==========" << endl;
    cout << "菱形继承结构:" << endl;
    cout << "      A" << endl;
    cout << "     / \\" << endl;
    cout << "    B   C" << endl;
    cout << "     \\ /" << endl;
    cout << "      D" << endl;
    cout << "\n问题: D有两份A的成员，数据冗余，访问有二义性" << endl;
    cout << "解决: virtual虚继承" << endl;
    cout << "  class B : virtual public A { };" << endl;
    cout << "  class C : virtual public A { };" << endl;
    cout << "  class D : public B, public C { };" << endl;
    cout << "\n虚继承后，B和C共享A的成员，只有一份副本" << endl;

    return 0;
}
