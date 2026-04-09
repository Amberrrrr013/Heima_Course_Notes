#include<iostream>
using namespace std;

/*
 * 常量引用（const reference）详解
 * ======================
 *
 * 【核心结论】
 * 常量引用 = const + 引用，即 const int& ref
 * 它是在引用基础上加了一层保护：不能通过引用修改原变量
 *
 * 【为什么需要常量引用？】
 * 1. 效率：避免拷贝大型结构体/类对象
 * 2. 安全：保证不会意外修改原变量
 * 3. 灵活：可以接受临时对象（右值）
 *
 * 【常量引用 vs 普通引用】
 * - 普通引用(int&)：可读可写，不能重新绑定
 * - 常量引用(const int&)：只读，不能重新绑定
 */

// ========== 基本语法 ==========

void test_basic() {
    cout << "========== 基本语法 ==========" << endl;

    int a = 10;
    const int& ref = a;  // 常量引用：绑定到a，但不能通过ref修改a

    // ref = 20;  // 错误！不能通过常量引用修改原变量

    a = 20;  // 直接修改a是可以的
    cout << "a = " << a << endl;       // 输出: 20
    cout << "ref = " << ref << endl;   // 输出: 20（ref反映a的变化）

    // 常量引用的"只读"是指不能通过ref修改a，不是说a不可变
    // a本身还是可变的，只是不能通过ref这个"渠道"修改
}

// ========== 常量引用作为函数参数 ==========

// 普通引用参数：可能修改外部变量（不推荐用于只读场景）
void func_old(int& ref) {
    ref = 100;  // 可能意外修改外部变量！
}

// 常量引用参数：保证不会修改外部变量（推荐用于只读场景）
void func_new(const int& ref) {
    // ref = 100;  // 错误！不能修改
    cout << "ref = " << ref << endl;  // 只读使用
}

// 对比：使用普通引用vs常量引用作为参数
void test_param() {
    cout << "\n========== 函数参数对比 ==========" << endl;

    int a = 10;
    cout << "调用前: a = " << a << endl;

    func_old(a);      // 普通引用：可能修改a
    cout << "func_old调用后: a = " << a << endl;  // a被改为100

    a = 10;  // 恢复
    func_new(a);      // 常量引用：不会修改a
    cout << "func_new调用后: a = " << a << endl;  // a仍是10
}

// ========== 常量引用的核心优势：接受临时对象 ==========

void test_temp() {
    cout << "\n========== 常量引用接受临时对象 ==========" << endl;

    int x = 10;  // 本地变量用于表达式测试

    // 普通引用不能绑定到临时对象（右值）
    // int& ref = 10;  // 错误！普通引用不能绑定到临时对象
    //                // 临时对象生命周期很短，普通引用很危险

    // 常量引用可以绑定到临时对象
    // 原因：编译器确保临时对象的生命周期延伸至引用作用域结束
    const int& ref = 10;  // 正确！常量引用可以绑定到临时对象
    cout << "const int& ref = 10; ref = " << ref << endl;  // 输出: 10

    // 实际应用：常量引用作为函数参数，可以接受各种形式的实参
    func_new(100);         // 直接传常量
    func_new(x + 20);      // 传表达式结果（临时对象）

    double b = 3.14;
    func_new((int)b);      // 传类型转换结果（临时对象）
}

// ========== 复杂类型使用常量引用 ==========

struct BigData {
    int arr[1000];
};

void print_big(const BigData& data) {
    // 只读访问，不拷贝整个结构体，效率极高
    cout << "data.arr[0] = " << data.arr[0] << endl;
}

void test_complex() {
    cout << "\n========== 复杂类型使用常量引用 ==========" << endl;

    BigData data;
    data.arr[0] = 999;

    // 如果用值传递：BigData data，会拷贝整个1000个int，效率低下
    // 用常量引用：只传递地址，不拷贝，效率高
    print_big(data);

    // 同时保证了不会意外修改data
    // data.arr[0] = 1000;  // 这行放在print_big外面是允许的
    // 但如果在print_big内部试图修改，编译器会报错
}

// ========== 常量引用底层原理 ==========

void test底层() {
    cout << "\n========== 常量引用底层原理 ==========" << endl;

    /*
     * 【底层实现】
     * const int& ref = a;
     * 编译器转换为：const int* const ref = &a;
     *
     * 普通引用：  int* const ref = &a;  // 指针常量，指向不能变
     * 常量引用： const int* const ref = &a;  // 常量指针常量，指向不能变且指向内容不能变
     *
     * 注意：常量引用的"常量"是修饰指向内容，即 *ref 是 const
     * 所以不能通过 ref 修改 *a
     */

    int a = 10;
    const int& ref = a;

    cout << "a = " << a << endl;
    cout << "ref = " << ref << endl;
    cout << "&a = " << &a << endl;
    cout << "&ref = " << &ref << endl;  // 地址相同，说明ref就是a的别名

    // ref = 20;  // 错误！编译器阻止
}

// ========== 常量引用实现只读接口 ==========

class Widget {
    int value;
public:
    Widget(int v) : value(v) {}

    // 普通引用：可读可写
    int& get_value() { return value; }

    // 常量引用：只读
    const int& get_value() const { return value; }
};

void test_interface() {
    cout << "\n========== 常量引用实现只读接口 ==========" << endl;

    Widget w(100);

    // 普通接口：可以修改
    w.get_value() = 200;  // 允许
    cout << "w.get_value() = " << w.get_value() << endl;  // 输出: 200

    const Widget cw(100);

    // 常量对象只能调用const成员函数
    // cw.get_value() = 200;  // 错误！常量对象不能调用非const函数
    cout << "cw.get_value() = " << cw.get_value() << endl;  // 输出: 100
}

int main() {
    test_basic();        // 基本语法
    test_param();        // 函数参数对比
    test_temp();         // 接受临时对象
    test_complex();      // 复杂类型应用
    test底层();          // 底层原理
    test_interface();    // 只读接口设计

    return 0;
}
