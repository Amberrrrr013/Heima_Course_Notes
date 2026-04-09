#include <iostream>
#include <string>
using namespace std;

// ==================== 1. 初始化列表 vs 传统赋值 ====================
class Student {
private:
    string name;
    int age;
    int score;

public:
    // 传统赋值方式（在函数体中赋值）
    Student(string n, int a, int s) {
        name = n;
        age = a;
        score = s;
        cout << "[传统赋值] " << name << endl;
    }

    // 初始化列表方式（真正的初始化）
    Student(string n, int a, int s, bool) : name(n), age(a), score(s) {
        cout << "[初始化列表] " << name << endl;
    }
};


// ==================== 2. 必须使用初始化列表的情况 ====================

// 情况一：const 成员变量
class ConstMember {
private:
    const int ID;  // const成员
    int value;
public:
    ConstMember(int id, int v) : ID(id), value(v) {
        cout << "[const成员] ID=" << ID << endl;
    }
};

// 情况二：引用成员变量
class RefMember {
private:
    int x;
    int& ref;  // 引用成员
public:
    RefMember(int val) : x(val), ref(x) {
        cout << "[引用成员] ref=" << ref << endl;
    }
};

// 情况三：没有默认构造的类成员
class InnerClass {
public:
    InnerClass(int v) { cout << "[Inner构造] v=" << v << endl; }
};

class Container {
private:
    InnerClass inner;  // 没有默认构造的类成员
    int data;
public:
    Container(int v, int d) : inner(v), data(d) {
        cout << "[Container构造] data=" << data << endl;
    }
};


// ==================== 3. 基类构造必须用初始化列表 ====================
class Base {
private:
    int value;
public:
    Base(int v) : value(v) {
        cout << "[Base构造] value=" << value << endl;
    }
};

class Derived : public Base {
private:
    int data;
public:
    Derived(int v, int d) : Base(v), data(d) {
        cout << "[Derived构造] data=" << data << endl;
    }
};


// ==================== 4. 初始化顺序（按声明顺序，与列表顺序无关）====================
class OrderDemo {
private:
    int a;  // 声明顺序：a 先于 b
    int b;
public:
    OrderDemo(int x, int y) : b(y), a(x) {
        // 列表写的是 b(y), a(x)，但按声明顺序 a 先初始化
        cout << "a=" << a << ", b=" << b << endl;
    }
};


// ==================== 5. 另一个初始化顺序示例 ====================
class Rectangle {
private:
    int width;
    int height;
public:
    Rectangle(int w, int h) : width(w), height(width * 2) {
        cout << "[Rectangle] width=" << width << ", height=" << height << endl;
        // width 先初始化，所以 height 能用到 width 的值
    }
};


int main() {
    cout << "========== 初始化列表详解 ==========" << endl;

    // ==================== 1. 基本语法 ====================
    cout << "\n----- 1. 基本语法 -----" << endl;
    cout << "--- 传统赋值 ---" << endl;
    Student s1("张三", 20, 95);

    cout << "--- 初始化列表 ---" << endl;
    Student s2("李四", 21, 96, true);

    // ==================== 2. 必须使用的情况 ====================
    cout << "\n----- 2. 必须使用初始化列表的情况 -----" << endl;

    cout << "--- const成员 ---" << endl;
    ConstMember c1(1001, 10);

    cout << "--- 引用成员 ---" << endl;
    RefMember r1(666);

    cout << "--- 无默认构造的类成员 ---" << endl;
    Container c2(999, 100);

    // ==================== 3. 基类构造 ====================
    cout << "\n----- 3. 基类构造必须用初始化列表 -----" << endl;
    Derived d1(10, 20);

    // ==================== 4. 初始化顺序 ====================
    cout << "\n----- 4. 初始化顺序 -----" << endl;
    cout << "列表顺序: b(y), a(x)  |  声明顺序: a先于b" << endl;
    OrderDemo o(5, 10);

    cout << "\n----- 5. Rectangle示例 -----" << endl;
    Rectangle rect(10, 20);  // width=10, height=20


    // ==================== 总结 ====================
    cout << "\n========== 总结 ==========" << endl;
    cout << "1. 语法: 构造函数() : 成员1(值1), 成员2(值2) { }" << endl;
    cout << "2. 必须用初始化列表:" << endl;
    cout << "   - const 成员变量" << endl;
    cout << "   - 引用成员变量" << endl;
    cout << "   - 没有默认构造的类成员" << endl;
    cout << "   - 基类构造（派生类）" << endl;
    cout << "3. 初始化顺序: 按类中声明顺序，与列表顺序无关！" << endl;

    return 0;
}
