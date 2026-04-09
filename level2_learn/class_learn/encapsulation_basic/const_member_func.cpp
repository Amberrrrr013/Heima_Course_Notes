#include <iostream>
#include <string>
using namespace std;

/*
 * ==========================================
 * 主题：const修饰成员函数
 * ==========================================
 *
 * 用const修饰成员函数的语法：
 *   返回类型 函数名() const { ... }
 *
 * 作用：
 * - const修饰的是this指针
 * - 让this指针变成 const ClassName*
 * - 在const成员函数中，不能修改成员变量
 *
 * 使用场景：
 * - 只读取数据不修改数据的函数应该加const
 * - 保护数据不被意外修改
 */

class Person {
private:
    string name;
    int age;
    mutable int visitCount;  // mutable: 可以在const函数中修改

public:
    Person(string n, int a) : name(n), age(a), visitCount(0) {}

    // ==================== 1. 普通成员函数（可读可写）====================
    void showInfo() {
        age = 30;  // 可以修改
        cout << "普通函数: " << name << ", " << age << endl;
    }

    // ==================== 2. const成员函数（只读）====================
    void showInfo() const {
        // age = 30;  // 错误！不能修改成员变量
        // name = "test";  // 错误！

        visitCount++;  // 正确！mutable变量可以在const函数中修改

        cout << "const函数: " << name << ", " << age << endl;
        cout << "访问次数: " << visitCount << endl;
    }

    // ==================== 3. const对象只能调用const函数 ====================
    void setAge(int a) {
        age = a;
    }

    void showAge() const {
        cout << "age = " << age << endl;
    }

    // ==================== 4. 重载：const和非const可以同时存在 ====================
    string getName() {
        return name + " (非const)";
    }

    string getName() const {
        return name + " (const)";
    }
};


// ==================== 5. 全局函数（对比）====================
void showPersonInfo(Person p) {
    p.showInfo();  // 调用const版本
}


// 常量引用参数（模拟const对象）
void showPersonInfoConst(const Person& p) {
    p.showInfo();  // 只能调用const成员函数
}


int main() {
    cout << "========== const修饰成员函数 ==========" << endl;

    // ==================== 1. 普通对象 ====================
    cout << "\n----- 1. 普通对象 -----" << endl;
    Person p1("张三", 20);
    p1.showInfo();        // 调用普通版本
    p1.showInfo();        // 调用const版本
    cout << "getName: " << p1.getName() << endl;

    // ==================== 2. const对象 ====================
    cout << "\n----- 2. const对象 -----" << endl;
    const Person p2("李四", 25);
    // p2.setAge(30);  // 错误！const对象不能调用非const函数
    p2.showInfo();        // 只能调用const版本
    cout << "getName: " << p2.getName() << endl;

    // ==================== 3. const引用参数 ====================
    cout << "\n----- 3. const引用参数 -----" << endl;
    showPersonInfoConst(p1);  // p1被当作const
    showPersonInfo(p1);       // p1被拷贝一份，传值

    // ==================== 4. 总结 ====================
    cout << "\n----- 总结 -----" << endl;
    cout << "1. const成员函数不能修改成员变量（mutable除外）" << endl;
    cout << "2. const对象只能调用const成员函数" << endl;
    cout << "3. 非const对象可以调用普通函数或const函数" << endl;
    cout << "4. 建议：只读函数都加const，提高代码安全性" << endl;

    return 0;
}
