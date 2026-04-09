#include <iostream>
using namespace std;

/*
 * ==========================================
 * 主题：左移运算符重载
 * ==========================================
 *
 * 为什么用全局函数？
 * 因为如果用成员函数，调用方式是: obj << cout
 * 这不符合我们的习惯，我们想用: cout << obj
 *
 * 全局函数形式: operator<<(ostream& out, const Class& obj)
 * 返回ostream& 是为了支持链式调用: cout << obj1 << obj2 << obj3
 */

class Point {
private:
    int x;
    int y;

public:
    Point(int x = 0, int y = 0) : x(x), y(y) {}

    // ==================== 1. 普通成员函数：无法实现 cout << obj ====================
    // void print() { cout << "(" << x << ", " << y << ")" << endl; }

    // ==================== 2. 友元函数实现左移运算符 ====================
    friend ostream& operator<<(ostream& out, const Point& p);

    // 提供getter供后续使用
    int getX() const { return x; }
    int getY() const { return y; }
};

// 全局函数重载左移运算符
ostream& operator<<(ostream& out, const Point& p) {
    out << "(" << p.x << ", " << p.y << ")";
    return out;  // 返回ostream& 为了链式调用
}


class Student {
private:
    string name;
    int age;
    double score;

public:
    Student(string name = "", int age = 0, double score = 0)
        : name(name), age(age), score(score) {}

    // ==================== 3. 多个成员用同一个流输出 ====================
    friend ostream& operator<<(ostream& out, const Student& s);
};

ostream& operator<<(ostream& out, const Student& s) {
    out << "姓名: " << s.name << ", 年龄: " << s.age << ", 成绩: " << s.score;
    return out;
}


class Person {
private:
    string name;
    int age;

public:
    Person(string name = "", int age = 0) : name(name), age(age) {}

    // ==================== 4. 支持链式调用的原理 ====================
    friend ostream& operator<<(ostream& out, const Person& p) {
        out << "Person[name=" << p.name << ", age=" << p.age << "]";
        return out;  // 关键！返回out才能继续 <<
    }
};


int main() {
    cout << "========== 左移运算符重载 ==========" << endl;

    // ==================== 1. 基本使用 ====================
    cout << "\n----- 1. 基本使用 -----" << endl;
    Point p1(10, 20);
    cout << "p1 = " << p1 << endl;  // 等价于 operator<<(cout, p1)

    // ==================== 2. 链式调用 ====================
    cout << "\n----- 2. 链式调用 -----" << endl;
    Point p2(30, 40);
    cout << "p1 = " << p1 << ", p2 = " << p2 << endl;
    // 等价于: operator<<(operator<<(operator<<(cout, p1), ", p2 = "), p2)

    cout << "链式: " << p1 << " + " << p2 << " = " << Point(40, 60) << endl;

    // ==================== 3. Student示例 ====================
    cout << "\n----- 3. Student示例 -----" << endl;
    Student s1("张三", 20, 95.5);
    Student s2("李四", 21, 88.0);
    cout << s1 << endl;
    cout << s2 << endl;
    cout << "学生列表: " << s1 << ", " << s2 << endl;

    // ==================== 4. 链式调用原理图解 ====================
    cout << "\n----- 4. 链式调用原理 -----" << endl;
    Person p3("王五", 22);
    Person p4("赵六", 23);
    cout << p3 << endl << p4 << endl;
    cout << "多人: " << p3 << " 和 " << p4 << " 是朋友" << endl;

    // ==================== 总结 ====================
    cout << "\n----- 总结 -----" << endl;
    cout << "1. 左移运算符重载必须用全局函数（友元）" << endl;
    cout << "2. 原因: cout << obj 符合人类习惯，obj << cout 不符合" << endl;
    cout << "3. 返回 ostream& 是为了支持链式调用" << endl;
    cout << "4. 语法: friend ostream& operator<<(ostream&, const Class&);" << endl;

    return 0;
}
