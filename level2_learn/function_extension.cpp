#include<iostream>
using namespace std;

/*
 * C++ 函数拓展知识点
 * ======================
 *
 * 本文件涵盖：
 * 1. 函数默认参数
 * 2. 默认参数的声明与实现规则
 * 3. 函数占位参数
 * 4. 函数占位参数的默认参数
 * 5. 函数重载规则
 * 6. 引用作为重载条件
 * 7. 函数重载与默认参数的二义性
 */

// ========== 1. 函数默认参数 ==========

/*
 * 默认参数：当调用函数时不指定实参，则使用默认参数值
 * 语法：返回值 函数名(参数 = 默认值)
 */
void default_param(int a, int b = 100, int c = 200) {
    cout << "default_param: a=" << a << ", b=" << b << ", c=" << c << endl;
}

void test_default_param() {
    cout << "========== 1. 函数默认参数 ==========" << endl;

    default_param(1, 2, 3);    // 全部指定：a=1, b=2, c=3
    default_param(1, 2);       // 指定a,b：a=1, b=2, c=200(默认)
    default_param(1);          // 只指定a：a=1, b=100(默认), c=200(默认)
}

// ========== 2. 默认参数的声明与实现规则 ==========

/*
 * 【重要规则】
 * 如果在声明处指定了默认参数，则实现处不能再指定默认参数
 * 反之亦然：如果在实现处指定了默认参数，则声明处不能再指定
 *
 * 原因：避免重复定义默认参数，编译器会报错
 */

// 声明处指定默认参数
void declared_default(int a, int b = 10);  // 声明时可以指定默认参数

// 实现处不能再指定默认参数（注释打开会报错）
void declared_default(int a, int b) {
    cout << "declared_default: a=" << a << ", b=" << b << endl;
}

// 只能在声明处或实现处二选一指定默认参数，不能都指定
// 错误示例（注释打开会报错）：
// void declared_default(int a, int b = 10) { ... }  // 重复定义！

void test_default_rule() {
    cout << "\n========== 2. 默认参数声明实现规则 ==========" << endl;

    declared_default(1);       // 使用声明处的默认参数 b=10
}

// ========== 3. 函数占位参数 ==========

/*
 * 占位参数：只写类型，不写参数名
 * 语法：返回值 函数名(参数类型)
 * 用途：占位，未来扩展函数接口时保持兼容性
 */
void placeholder(int a, int) {  // 第二个int是占位参数，没有参数名
    // 不能使用占位参数，因为没有名字
    // cout << b << endl;  // 错误！
    cout << "placeholder: a=" << a << endl;
}

void test_placeholder() {
    cout << "\n========== 3. 函数占位参数 ==========" << endl;

    placeholder(10, 20);  // 调用时仍需传入两个参数，但第二个参数被忽略
}

// ========== 4. 占位参数也可以有默认参数 ==========

/*
 * 占位参数 + 默认参数：更灵活的扩展方式
 * 调用时可以省略有默认参数的占位参数
 */
void placeholder_default(int a, int = 30) {  // 占位参数有默认值
    cout << "placeholder_default: a=" << a << endl;
}

void test_placeholder_default() {
    cout << "\n========== 4. 占位参数的默认参数 ==========" << endl;

    placeholder_default(10);    // 只传一个参数，第二个用默认值
    placeholder_default(10, 20); // 传两个参数，第二个覆盖默认值
}

// ========== 5. 函数重载规则 ==========

/*
 * 函数重载：同一作用域内，函数名相同但参数列表不同（参数个数、类型、顺序不同）
 * 编译器根据调用时的实参类型和个数选择调用哪个函数
 *
 * 【注意】返回类型不能作为重载条件！
 */

// 重载函数1
void overload_func(int a) {
    cout << "overload_func(int): a=" << a << endl;
}

// 重载函数2
void overload_func(double d) {
    cout << "overload_func(double): d=" << d << endl;
}

// 重载函数3
void overload_func(int a, int b) {
    cout << "overload_func(int, int): a=" << a << ", b=" << b << endl;
}

// 错误示例：返回类型不能作为重载条件（注释打开会报错）
// int overload_func(int a) { ... }  // 错误！只有返回类型不同，不算重载
// void overload_func(int a) { ... }  // 错误！与第一个完全相同

void test_overload() {
    cout << "\n========== 5. 函数重载 ==========" << endl;

    overload_func(10);       // 调用 overload_func(int)
    overload_func(3.14);     // 调用 overload_func(double)
    overload_func(1, 2);     // 调用 overload_func(int, int)
}

// ========== 6. 引用作为重载条件 ==========

/*
 * 【重要】const修饰的引用可以作为重载条件
 * int& a 和 const int& a 是两个不同的参数列表，可以构成重载
 *
 * 匹配规则：
 * - 普通对象优先匹配普通引用版本
 * - 常量对象只能匹配常量引用版本（因为const版本更安全）
 */

// 重载版本1：普通引用
void ref_overload(int& a) {
    cout << "ref_overload(int&): a=" << a << endl;
}

// 重载版本2：常量引用
void ref_overload(const int& a) {
    cout << "ref_overload(const int&): a=" << a << endl;
}

void test_ref_overload() {
    cout << "\n========== 6. 引用作为重载条件 ==========" << endl;

    int a = 10;
    const int b = 20;

    ref_overload(a);  // 调用 int& 版本（普通变量匹配普通引用）
    ref_overload(b);  // 调用 const int& 版本（常量只能匹配常量引用）

    // 注意：如果只有 const int& 版本，普通变量也可以调用它（接受临时对象）
    // 但如果同时有 int& 版本，编译器会优先选择更精确的匹配
}

// ========== 7. 函数重载与默认参数的二义性 ==========

/*
 * 【重要】函数重载遇到默认参数，可能产生二义性
 * 编译器无法确定调用哪个版本，导致编译错误
 */

// 示例1：参数个数相同 + 默认参数 → 二义性
void ambiguous(int a, int b = 10) {
    cout << "ambiguous(int, int): a=" << a << ", b=" << b << endl;
}

void ambiguous(int a) {
    cout << "ambiguous(int): a=" << a << endl;
}

// 示例2：普通引用 vs 常量引用 → 二义性
void ambiguous_ref(int& a) {
    cout << "ambiguous_ref(int&): a=" << a << endl;
}

void ambiguous_ref(const int& a) {
    cout << "ambiguous_ref(const int&): a=" << a << endl;
}

void test_ambiguous() {
    cout << "\n========== 7. 函数重载与默认参数二义性 ==========" << endl;

    int x = 10;

    // 【二义性1】ambiguous(10) 有两个可能：
    //   - ambiguous(int a, int b=10) → b使用默认值，匹配
    //   - ambiguous(int a) → 直接匹配
    // 编译器无法选择，报错！
    ambiguous(10, 20);  // 明确传两个参数，调用 ambiguous(int, int)

    // ambiguous(10);  // 错误！二义性！两个函数都可以匹配

    // 【二义性2】普通引用 vs 常量引用
    // ambiguous_ref(x) 两个版本都可以匹配：
    //   - ambiguous_ref(int& a)  // x是int，匹配
    //   - ambiguous_ref(const int& a)  // int可以转换为const int&
    // ambiguous_ref(x);  // 错误！二义性！

    // 但对于常量或右值，只有const版本可以匹配
    const int y = 10;
    ambiguous_ref(y);   // OK！只有const版本可以接受常量

    // ambiguous_ref(10);  // 错误！对于非const变量x，两个版本都可以匹配
}

int main() {
    test_default_param();       // 默认参数
    test_default_rule();        // 默认参数规则
    test_placeholder();         // 占位参数
    test_placeholder_default(); // 占位参数默认参数
    test_overload();            // 函数重载
    test_ref_overload();        // 引用重载
    test_ambiguous();           // 二义性

    return 0;
}
