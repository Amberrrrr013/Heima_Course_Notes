#include <iostream>
#include <string>
#include <set>
#include <algorithm>
using namespace std;

/*
 * ==========================================
 * 主题：关系运算符重载
 * ==========================================
 *
 * 关系运算符包括：==, !=, <, >, <=, >=
 * 常用于排序、查找、比较等场景
 *
 * 示例：比较两个复数、两个学生等
 */

class Complex {
private:
    double real;
    double imag;

public:
    Complex(double r = 0, double i = 0) : real(r), imag(i) {}

    // ==================== 1. 相等运算符 == ====================
    bool operator==(const Complex& c) const {
        return real == c.real && imag == c.imag;
    }

    // ==================== 2. 不相等运算符 != ====================
    bool operator!=(const Complex& c) const {
        return !(*this == c);  // 调用上面的==
    }


    // Getters
    double getReal() const { return real; }
    double getImag() const { return imag; }
};


// ==================== 3. 学生类：重载多个关系运算符（使用全局函数）====================
class Student {
private:
    string name;
    int age;
    double score;

public:
    Student(string name = "", int age = 0, double score = 0)
        : name(name), age(age), score(score) {}

    // Getters
    string getName() const { return name; }
    int getAge() const { return age; }
    double getScore() const { return score; }

    // 显示
    void show() const {
        cout << "Student[name=" << name << ", age=" << age << ", score=" << score << "]" << endl;
    }

    // 友元声明（用于全局函数重载）
    friend bool operator<(const Student& a, const Student& b);
    friend bool operator==(const Student& a, const Student& b);
};

// ==================== 4. 全局函数重载 < （用于排序）====================
bool operator<(const Student& a, const Student& b) {
    // 按分数降序排列（分数高的排前面）
    return a.score > b.score;
}

// 全局函数重载 >
bool operator>(const Student& a, const Student& b) {
    return b < a;  // a > b 等价于 b < a
}

// 全局函数重载 <=
bool operator<=(const Student& a, const Student& b) {
    return !(a > b);  // a <= b 等价于 !(a > b)
}

// 全局函数重载 >=
bool operator>=(const Student& a, const Student& b) {
    return !(a < b);  // a >= b 等价于 !(a < b)
}

// ==================== 5. 全局函数重载 == ====================
bool operator==(const Student& a, const Student& b) {
    return a.name == b.name && a.age == b.age;
}

// 全局函数重载 !=
bool operator!=(const Student& a, const Student& b) {
    return !(a == b);
}


int main() {
    cout << "========== 关系运算符重载 ==========" << endl;

    // ==================== 1. Complex相等比较 ====================
    cout << "\n----- 1. Complex相等比较 -----" << endl;

    Complex c1(3, 4);
    Complex c2(3, 4);
    Complex c3(5, 6);

    cout << "c1 == c2 ? " << (c1 == c2 ? "是" : "否") << endl;
    cout << "c1 != c2 ? " << (c1 != c2 ? "是" : "否") << endl;
    cout << "c1 == c3 ? " << (c1 == c3 ? "是" : "否") << endl;

    // ==================== 2. Student排序 ====================
    cout << "\n----- 2. Student排序 -----" << endl;

    Student students[] = {
        Student("张三", 20, 85),
        Student("李四", 21, 92),
        Student("王五", 19, 78),
        Student("赵六", 22, 95)
    };

    int n = sizeof(students) / sizeof(students[0]);

    cout << "排序前:" << endl;
    for (int i = 0; i < n; i++) {
        students[i].show();
    }

    // 使用重载的 < 运算符排序
    // 原理：sort 内部用 a < b 来判断大小，默认升序
    // 我们重载了 operator<，让它比较 a.score > b.score
    // sort 以为"分数大的更小"，就把大分数排前面了 → 降序排列
    sort(students, students + n);

    cout << "\n排序后（按分数降序）:" << endl;
    for (int i = 0; i < n; i++) {
        students[i].show();
    }

    // ==================== 3. Student比较 ====================
    cout << "\n----- 3. Student比较 -----" << endl;

    Student s1("张三", 20, 90);
    Student s2("李四", 20, 90);
    Student s3("张三", 20, 90);

    cout << "s1 == s2 ? " << (s1 == s2 ? "是" : "否") << endl;
    cout << "s1 == s3 ? " << (s1 == s3 ? "是" : "否") << endl;
    cout << "s1 > s2 ? " << (s1 > s2 ? "是" : "否") << endl;
    cout << "s1 < s2 ? " << (s1 < s2 ? "是" : "否") << endl;

    // ==================== 总结 ====================
    cout << "\n----- 总结 -----" << endl;
    cout << "1. 关系运算符重载用于比较自定义类型对象" << endl;
    cout << "2. == 和 != 通常成对重载" << endl;
    cout << "3. < 和 > 通常用于排序" << endl;
    cout << "4. 可以用 ! 和 已重载的运算符实现其他运算符" << endl;
    cout << "5. 关系运算符通常声明为const成员函数或全局函数" << endl;

    return 0;
}
