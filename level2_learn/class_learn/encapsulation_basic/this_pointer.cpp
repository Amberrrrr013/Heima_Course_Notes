#include <iostream>
#include <string>
using namespace std;

/*
 * ==========================================
 * 主题：this指针的用处
 * ==========================================
 *
 * this指针是C++自动为每个成员函数添加的一个隐式指针，
 * 指向调用该函数的对象。
 *
 * this的主要用途：
 * 1. 区分成员变量和局部变量（参数同名时）
 * 2. 返回对象本身（链式调用）
 * 3. 作为函数参数
 */

class Person {
private:
    string name;
    int age;

public:
    // ==================== 1. 区分同名成员变量和参数 ====================
    // 如果参数名和成员变量名相同，必须用this区分
    void setInfo(string name, int age) {
        this->name = name;    // this->name 表示成员变量
        this->age = age;     // name 表示参数
    }

    // ==================== 2. 返回对象本身（链式调用）====================
    Person& setName(string name) {
        this->name = name;
        return *this;  // 返回对象本身
    }

    Person& setAge(int age) {
        this->age = age;
        return *this;
    }

    // ==================== 3. 访问自身的地址 ====================
    void showAddress() {
        cout << "对象地址: " << this << endl;
        cout << "this指针: " << this << endl;
    }

    // ==================== 4. 在const成员函数中的作用 ====================
    // 为什么const写在后面？
    // 因为const修饰的是隐式的this指针，而this指针不是普通参数无法写在前面
    // 语法规定：void 函数名() const 等同于 void 函数名(const ClassName* this)
    void showInfo() const {
        // const成员函数中，this是 const Person* 类型，不能修改成员变量
        // this->age = 20;  // 错误！不能修改
        cout << "const this演示: " << endl;
    }

    // 普通成员函数中，this是 Person* 类型
    void showInfoNormal() {
        this->age = 20;  // 正确
    }

    // 显示信息
    void show() {
        cout << name << ", " << age << "岁" << endl;
    }
};


class Apple {
private:
    int weight;
    string color;

public:
    // ==================== 5. this作为函数参数 ====================
    bool isSame(Apple* other) {
        // 判断当前苹果是否和另一个苹果相同
        return this->weight == other->weight &&
               this->color == other->color;
    }

    // 演示this指向不同对象
    void compareWith(Apple& other) {
        cout << "this地址: " << this << endl;
        cout << "other地址: " << &other << endl;
    }

    Apple(int w, string c) : weight(w), color(c) {}
};


int main() {
    cout << "========== this指针的用处 ==========" << endl;

    // ==================== 1. 区分同名变量 ====================
    cout << "\n----- 1. 区分同名变量 -----" << endl;
    Person p1;
    p1.setInfo("张三", 20);
    p1.show();

    // ==================== 2. 链式调用 ====================
    cout << "\n----- 2. 链式调用 -----" << endl;
    Person p2;
    p2.setName("李四").setAge(25);  // 链式调用
    p2.show();

    // ==================== 3. 访问对象地址 ====================
    cout << "\n----- 3. 访问对象地址 -----" << endl;
    Person p3;
    p3.showAddress();

    // ==================== 4. 不同对象的this不同 ====================
    cout << "\n----- 4. 不同对象的this不同 -----" << endl;
    Apple a1(100, "红色");
    Apple a2(100, "红色");
    a1.compareWith(a2);

    // ==================== 5. 总结 ====================
    cout << "\n----- this指针总结 -----" << endl;
    cout << "1. this指向调用它的对象" << endl;
    cout << "2. 用于区分同名的成员变量和参数" << endl;
    cout << "3. 用于链式调用（返回*this）" << endl;
    cout << "4. 每个对象都有自己的this指针" << endl;

    return 0;
}
