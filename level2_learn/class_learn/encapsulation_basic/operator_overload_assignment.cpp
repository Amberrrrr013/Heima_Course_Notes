#include <iostream>
#include <cstring>
using namespace std;

/*
 * ==========================================
 * 主题：赋值运算符重载
 * ==========================================
 *
 * 问题背景：
 * 如果类中有指针成员并动态分配内存，浅拷贝会导致：
 *   - 两个对象指向同一块内存
 *   - 析构时重复delete，程序崩溃
 *
 * 赋值运算符重载可以解决这个深拷贝问题
 *
 * 关键点：
 * 1. 返回引用（支持链式赋值：a = b = c）
 * 2. 释放原有内存（防止内存泄漏）
 * 3. 检查自我赋值
 */

class String {
private:
    char* str;    // 指针成员
    int length;   // 字符串长度

public:
    // ==================== 构造函数 ====================
    String(const char* s = "") {
        length = strlen(s);
        str = new char[length + 1];
        strcpy(str, s);
        cout << "[构造] 创建 String: " << str << endl;
    }

    // ==================== 拷贝构造函数（深拷贝）====================
    String(const String& s) {
        length = s.length;
        str = new char[length + 1];
        strcpy(str, s.str);
        cout << "[拷贝构造] 深拷贝: " << str << endl;
    }

    // ==================== 赋值运算符重载（关键！）====================
    String& operator=(const String& s) {
        cout << "[赋值运算符] 开始赋值 " << endl;

        // 1. 防止自我赋值
        if (this == &s) {
            cout << "  自我赋值，跳过" << endl;
            return *this;
        }

        // 2. 释放原有内存（防止内存泄漏）
        cout << "  释放原有内存" << endl;
        delete[] str;

        // 3. 分配新内存并复制
        length = s.length;
        str = new char[length + 1];
        strcpy(str, s.str);

        cout << "  赋值完成: " << str << endl;
        return *this;  // 4. 返回引用，支持链式赋值
    }

    // ==================== 析构函数 ====================
    ~String() {
        cout << "[析构] 释放 String: " << (str ? str : "null") << endl;
        if (str) {
            delete[] str;
            str = nullptr;
        }
    }

    // 显示字符串
    void show() const {
        cout << "String: " << (str ? str : "null") << endl;
    }
};


class BadString {
private:
    char* str;

public:
    BadString(const char* s = "") {
        int len = strlen(s);
        str = new char[len + 1];
        strcpy(str, s);
    }

    // ==================== 默认赋值运算符（浅拷贝）的问题 ====================
    // 如果不重载，编译器会生成默认的赋值运算符
    // 默认行为：只复制指针地址，不分配新内存
    // BadString& operator=(const BadString& s) {
    //     str = s.str;  // 浅拷贝！问题根源！
    //     return *this;
    // }

    ~BadString() {
        delete[] str;
    }

    void show() const {
        cout << str << endl;
    }
};


int main() {
    cout << "========== 赋值运算符重载 ==========" << endl;

    // ==================== 1. 正确实现：深拷贝赋值 ====================
    cout << "\n----- 1. 深拷贝赋值运算符 -----" << endl;

    String s1("Hello");
    String s2("World");

    cout << "\n执行 s2 = s1:" << endl;
    s2 = s1;  // 调用赋值运算符
    s1.show();
    s2.show();

    cout << "\n执行 s1 = s1 (自我赋值):" << endl;
    s1 = s1;  // 自我赋值，应该跳过

    // ==================== 2. 链式赋值 ====================
    cout << "\n----- 2. 链式赋值 -----" << endl;

    String s3("One");
    String s4("Two");
    String s5("Three");

    cout << "\n执行 s3 = s4 = s5:" << endl;
    s3 = s4 = s5;  // 链式赋值
    s3.show();
    s4.show();
    s5.show();

    // ==================== 3. 三连等 ====================
    cout << "\n----- 3. 三连等 -----" << endl;
    s3 = s4 = s5 = String("Final");  // 匿名对象赋值后销毁

    // ==================== 4. 默认赋值运算符的问题（如果有指针成员）====================
    cout << "\n----- 4. 潜在问题 -----" << endl;
    cout << "如果使用默认的浅拷贝赋值运算符，两个对象指向同一块内存" << endl;
    cout << "析构时会两次delete同一块内存，程序崩溃！" << endl;
    cout << "这就是为什么需要重载赋值运算符实现深拷贝" << endl;


    cout << "\n--- main结束 ---" << endl;
    return 0;
}
