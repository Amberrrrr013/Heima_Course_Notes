#include <iostream>
#include <string>
using namespace std;

/*
 * ==========================================
 * 主题：继承中的构造函数和析构函数
 * ==========================================
 *
 * 构造顺序：基类先构造，派生类后构造
 * 析构顺序：派生类先析构，基类后析构（与构造顺序相反）
 *
 * 派生类构造函数必须调用基类构造函数来初始化基类成员
 */

class Base {
public:
    string name;

    // ==================== 1. 基类构造函数 ====================
    Base() : name("Base") {
        cout << "[Base构造] " << name << endl;
    }

    // 带参构造
    Base(string n) : name(n) {
        cout << "[Base带参构造] " << name << endl;
    }

    // ==================== 析构函数 ====================
    ~Base() {
        cout << "[Base析构] " << name << endl;
    }
};


class Derived : public Base {
public:
    int value;

    // ==================== 2. 派生类构造函数：必须调用基类构造 ====================
    // 方式一：默认调用基类无参构造
    Derived() : Base(), value(0) {
        cout << "[Derived构造] value=" << value << endl;
    }

    // 方式二：显式调用基类带参构造
    Derived(string n, int v) : Base(n), value(v) {
        cout << "[Derived带参构造] value=" << value << endl;
    }

    ~Derived() {
        cout << "[Derived析构] value=" << value << endl;
    }

    void show() {
        cout << "name=" << name << ", value=" << value << endl;
    }
};


class Level3 : public Derived {
public:
    int level;

    // ==================== 3. 多层继承的构造顺序 ====================
    Level3(string n, int v, int l) : Derived(n, v), level(l) {
        cout << "[Level3构造] level=" << level << endl;
    }

    ~Level3() {
        cout << "[Level3析构] level=" << level << endl;
    }
};


int main() {
    cout << "========== 继承中的构造函数 ==========" << endl;

    // ==================== 1. 默认基类构造 ====================
    cout << "\n----- 1. 默认调用基类无参构造 -----" << endl;
    Derived d1;
    d1.show();

    // ==================== 2. 显式调用基类带参构造 ====================
    cout << "\n----- 2. 显式调用基类带参构造 -----" << endl;
    Derived d2("派生类", 100);
    d2.show();

    // ==================== 3. 多层继承的构造顺序 ====================
    cout << "\n----- 3. 多层继承构造顺序 -----" << endl;
    cout << "构造顺序: Base → Derived → Level3" << endl;
    Level3 l3("第三层", 50, 3);

    cout << "\n----- 4. 析构顺序 -----" << endl;
    cout << "析构顺序: Level3 → Derived → Base (与构造相反)" << endl;

    cout << "\n--- main结束 ---" << endl;


    // ==================== 总结 ====================
    cout << "\n========== 总结 ==========" << endl;
    cout << "1. 构造顺序: 基类先构造，派生类后构造" << endl;
    cout << "2. 析构顺序: 派生类先析构，基类后析构" << endl;
    cout << "3. 派生类构造函数: 派生类() : 基类(参数), 成员初始化列表" << endl;
    cout << "4. 如果基类没有无参构造，派生类必须显式调用基类构造" << endl;

    return 0;
}
