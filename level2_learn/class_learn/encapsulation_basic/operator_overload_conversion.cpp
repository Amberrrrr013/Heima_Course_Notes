#include <iostream>
using namespace std;

/*
 * ==========================================
 * 主题：类型转换运算符重载
 * ==========================================
 *
 * 类型转换运算符允许类对象转换为其他类型
 *
 * 语法：operator TypeName() { return value; }
 *
 * 应用场景：
 * - 将类转换为基本类型（如double、int）
 * - 将类转换为string
 * - 将类转换为bool（用于条件判断）
 * - 实现自定义类型转换
 */

class Fraction {
private:
    int numerator;    // 分子
    int denominator;  // 分母

public:
    // ==================== 构造函数 ====================
    Fraction(int n = 0, int d = 1) : numerator(n), denominator(d) {
        if (d == 0) {
            throw invalid_argument("分母不能为0");
        }
    }

    // ==================== 1. 转换为double ====================
    // 允许 Fraction 自动转换为 double
    operator double() const {
        return static_cast<double>(numerator) / denominator;
    }

    // ==================== 2. 转换为int（截断小数部分）====================
    operator int() const {
        return numerator / denominator;  // 整数除法
    }

    // ==================== 3. 转换为bool（用于条件判断）====================
    operator bool() const {
        return numerator != 0;  // 分子不为0则为true
    }

    // 显示分数
    void show() const {
        cout << numerator << "/" << denominator;
    }
};


class SmartInt {
private:
    int value;

public:
    SmartInt(int v = 0) : value(v) {}

    // ==================== 4. 转换为任何类型 ====================
    operator int() const { return value; }
    operator double() const { return value * 1.0; }
    operator string() const { return to_string(value); }
    operator bool() const { return value != 0; }
};


class YesNo {
private:
    bool flag;

public:
    YesNo(bool b) : flag(b) {}

    // ==================== 5. 转换为bool的经典用法：条件判断 ====================
    operator bool() const {
        return flag;
    }

    // 翻转
    void toggle() { flag = !flag; }

    void show() const {
        cout << (flag ? "Yes" : "No") << endl;
    }
};


class File {
private:
    bool opened;
    string filename;

public:
    File(const string& name) : filename(name), opened(false) {}

    // ==================== 6. 模拟文件打开状态 ====================
    explicit operator bool() const {
        return opened;  // 检查文件是否打开
    }

    void open() {
        cout << "打开文件: " << filename << endl;
        opened = true;
    }

    void close() {
        cout << "关闭文件: " << filename << endl;
        opened = false;
    }
};


class Pointer {
private:
    int* ptr;

public:
    Pointer(int* p = nullptr) : ptr(p) {}

    // ==================== 7. 转换为指针类型 ====================
    // 允许 Pointer 对象在布尔上下文中使用
    operator int*() const {
        return ptr;
    }

    bool isNull() const { return ptr == nullptr; }
};


int main() {
    cout << "========== 类型转换运算符重载 ==========" << endl;

    // ==================== 1. 转换为double ====================
    cout << "\n----- 1. 转换为double -----" << endl;

    Fraction f1(3, 4);
    cout << "f1 = "; f1.show(); cout << endl;
    cout << "转换为double: " << static_cast<double>(f1) << endl;
    // 或直接: double d = f1; 编译器自动调用 operator double()

    double d = f1;  // 自动类型转换
    cout << "直接赋值给double: " << d << endl;

    // ==================== 2. 转换为int ====================
    cout << "\n----- 2. 转换为int -----" << endl;

    Fraction f2(7, 2);
    cout << "f2 = "; f2.show(); cout << endl;
    int i = f2;  // 自动转换为int（截断）
    cout << "转换为int: " << i << endl;

    // ==================== 3. 转换为bool ====================
    cout << "\n----- 3. 转换为bool -----" << endl;

    Fraction f3(5, 1);
    Fraction f4(0, 1);

    if (f3) {  // 自动转换为bool
        cout << "f3(5/1) 为真" << endl;
    } else {
        cout << "f3(5/1) 为假" << endl;
    }

    if (f4) {
        cout << "f4(0/1) 为真" << endl;
    } else {
        cout << "f4(0/1) 为假" << endl;
    }

    // ==================== 4. SmartInt多种转换 ====================
    cout << "\n----- 4. SmartInt多种转换 -----" << endl;

    SmartInt si(42);

    int i2 = si;          // 转为int
    double d2 = si;       // 转为double
    string s2 = si;        // 转为string
    bool b2 = si;         // 转为bool

    cout << "SmartInt(42):" << endl;
    cout << "  int: " << i2 << endl;
    cout << "  double: " << d2 << endl;
    cout << "  string: " << s2 << endl;
    cout << "  bool: " << (b2 ? "true" : "false") << endl;

    // ==================== 5. bool转换的经典用法 ====================
    cout << "\n----- 5. bool转换经典用法 -----" << endl;

    YesNo yn(true);
    yn.show();

    if (yn) {  // 自动转换为bool
        cout << "条件为真" << endl;
    }

    yn.toggle();
    yn.show();

    if (!yn) {
        cout << "条件为假" << endl;
    }

    // ==================== 6. File的bool转换 ====================
    cout << "\n----- 6. File的bool转换 -----" << endl;

    File file("test.txt");

    if (!file) {  // 自动转换为bool
        cout << "文件未打开" << endl;
    }

    file.open();

    if (file) {  // 转换为bool判断状态
        cout << "文件已打开" << endl;
    }

    file.close();

    // ==================== 7. explicit防止意外转换 ====================
    cout << "\n----- 7. explicit防止意外转换 -----" << endl;

    class A {
    public:
        int value;

        // 用explicit防止意外转换
        explicit operator int() const {
            return value;
        }
    };

    A a;
    a.value = 10;

    // int x = a;        // 错误！explicit禁止隐式转换
    int x = static_cast<int>(a);  // 必须显式转换
    cout << "a.value = " << x << endl;


    // ==================== 总结 ====================
    cout << "\n----- 总结 -----" << endl;
    cout << "1. 语法: operator TypeName() { return value; }" << endl;
    cout << "2. 允许类对象自动转换为指定类型" << endl;
    cout << "3. operator bool() 常用于条件判断" << endl;
    cout << "4. explicit 可以禁止隐式转换" << endl;
    cout << "5. 避免过度使用，可能导致意外行为" << endl;

    return 0;
}
