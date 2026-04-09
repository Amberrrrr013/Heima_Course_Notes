#include <iostream>
using namespace std;

/*
 * ==========================================
 * 主题：递增运算符重载（前置++和后置++）
 * ==========================================
 *
 * 前置++: ++a  → 先自增，返回自增后的值
 * 后置++: a++  → 先返回原值，再自增
 *
 * 区别：
 * - 前置返回引用（因为是同一个对象）
 * - 后置返回值（因为要返回自增前的副本）
 * - 后置需要int参数占位，区分前置和后置
 */

class Integer {
private:
    int value;

public:
    Integer(int v = 0) : value(v) {}

    int getValue() const { return value; }

    // ==================== 1. 前置++运算符重载 ====================
    // 前置++: 先自增，返回引用（同一个对象）
    Integer& operator++() {
        this->value++;
        return *this;  // 返回当前对象的引用
    }

    // ==================== 2. 后置++运算符重载 ====================
    // 后置++: 先返回原值（副本），再自增
    // int是占位参数，用于区分前置和后置，值无意义
    Integer operator++(int) {
        Integer temp = *this;  // 保存当前值的副本
        this->value++;          // 真正自增
        return temp;           // 返回自增前的副本（不是引用）
    }

    // ==================== 3. 前置--运算符重载 ====================
    Integer& operator--() {
        this->value--;
        return *this;
    }

    // ==================== 4. 后置--运算符重载 ====================
    Integer operator--(int) {
        Integer temp = *this;
        this->value--;
        return temp;
    }

    // 显示
    void show() const {
        cout << "Integer(value=" << value << ")" << endl;
    }
};


class SmartInt {
private:
    int value;

public:
    SmartInt(int v = 0) : value(v) {}
    int getValue() const { return value; }

    // ==================== 5. 前置++的关键：返回引用 ====================
    SmartInt& operator++() {
        value++;
        cout << "前置++: value现在是 " << value << endl;
        return *this;
    }

    SmartInt operator++(int) {
        cout << "后置++开始: value现在是 " << value << endl;
        SmartInt temp = *this;
        value++;
        cout << "后置++结束: 返回旧值" << value-1 << "，value变为" << value << endl;
        return temp;
    }
};


int main() {
    cout << "========== 递增运算符重载 ==========" << endl;

    // ==================== 1. 前置++ vs 后置++ 的区别 ====================
    cout << "\n----- 1. 前置++ vs 后置++ -----" << endl;

    Integer a = 10;
    cout << "a = " << a.getValue() << endl;

    cout << "++a = " << (++a).getValue() << endl;  // 前置++
    cout << "a = " << a.getValue() << endl;

    Integer b = 10;
    cout << "b = " << b.getValue() << endl;
    cout << "b++ = " << (b++).getValue() << endl;  // 后置++
    cout << "b = " << b.getValue() << endl;

    // ==================== 2. 连续自增演示 ====================
    cout << "\n----- 2. 连续自增 -----" << endl;

    Integer c = 5;
    cout << "c = " << c.getValue() << endl;
    cout << "++++c = " << (++++c).getValue() << endl;  // 前置可以连续++
    cout << "c = " << c.getValue() << endl;

    // cout << "c++++ = " << (c++++).getValue() << endl;  // 错误！后置返回值，不能再++
    // 分析：c++ 返回临时对象（副本），再++ 会创建新的临时对象

    // ==================== 3. 链式调用 ====================
    cout << "\n----- 3. 链式调用 -----" << endl;

    Integer d = 1;
    d++++;  // d++ 返回副本，副本++，副本销毁，d本身没变++
    cout << "d++++后，d = " << d.getValue() << endl;  // 仍然是1

    Integer e = 1;
    ++++e;   // 正确：e++后返回e的引用，++再作用在同一个对象上
    cout << "++++e后，e = " << e.getValue() << endl;  // 变成3

    // ==================== 4. SmartInt演示 ====================
    cout << "\n----- 4. SmartInt执行流程 -----" << endl;

    SmartInt si(0);
    cout << "初始: si.getValue() = " << si.getValue() << endl;

    cout << "\n执行 ++si:" << endl;
    ++si;

    cout << "\n执行 si++:" << endl;
    SmartInt result = si++;

    // ==================== 总结 ====================
    cout << "\n----- 总结 -----" << endl;
    cout << "前置++: Integer& operator++() { value++; return *this; }" << endl;
    cout << "后置++: Integer operator++(int) { Integer temp=*this; value++; return temp; }" << endl;
    cout << "关键区别：" << endl;
    cout << "  - 前置返回引用（同一对象），可连续++" << endl;
    cout << "  - 后置返回值（副本），副本++无意义" << endl;
    cout << "  - 后置的int参数只是占位，用于区分" << endl;

    return 0;
}
