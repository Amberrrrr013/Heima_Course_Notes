#include <iostream>
using namespace std;

/*
 * ==========================================
 * 主题：虚析构和纯虚析构
 * ==========================================
 *
 * 问题背景：
 * 通过基类指针删除派生类对象时，如果析构函数不是虚函数，
 * 只会调用基类的析构函数，导致派生类资源泄漏！
 *
 * 解决方案：将基类析构函数声明为虚函数（或纯虚析构）
 */

// ==================== 1. 内存泄漏问题演示 ====================
class Base1 {
public:
    Base1() {
        cout << "[Base1] 构造函数" << endl;
    }

    // 普通析构函数（非虚）
    ~Base1() {
        cout << "[Base1] 析构函数" << endl;
    }

    virtual void func() {
        cout << "[Base1] func()" << endl;
    }
};

class Derived1 : public Base1 {
public:
    Derived1() {
        cout << "[Derived1] 构造函数" << endl;
        data = new int[100];  // 分配内存
    }

    ~Derived1() {
        cout << "[Derived1] 析构函数" << endl;
        delete[] data;  // 释放内存
    }

private:
    int* data;
};


void testProblem() {
    cout << "\n----- 问题：普通析构导致内存泄漏 -----" << endl;
    Base1* p = new Derived1();
    p->func();
    delete p;  // 只调用 Base1 的析构，不调用 Derived1！
    // Derived1 的 data 内存泄漏！
}


// ==================== 2. 虚析构函数解决方案 ====================
class Base2 {
public:
    Base2() {
        cout << "[Base2] 构造函数" << endl;
    }

    // 虚析构函数
    virtual ~Base2() {
        cout << "[Base2] 虚析构函数" << endl;
    }

    virtual void func() {
        cout << "[Base2] func()" << endl;
    }
};

class Derived2 : public Base2 {
public:
    Derived2() {
        cout << "[Derived2] 构造函数" << endl;
        data = new int[100];
    }

    ~Derived2() {
        cout << "[Derived2] 析构函数" << endl;
        delete[] data;
    }

private:
    int* data;
};


void testSolution() {
    cout << "\n----- 解决：虚析构函数 -----" << endl;
    Base2* p = new Derived2();
    p->func();
    delete p;  // 先调用 Derived2 析构，再调用 Base2 析构
    // 内存正确释放！
}


// ==================== 3. 纯虚析构 ====================
class AbstractBase {
public:
    // 纯虚析构：必须要有实现！
    virtual ~AbstractBase() = 0;

    virtual void speak() = 0;
};

// 纯虚析构的外部实现（必须）
AbstractBase::~AbstractBase() {
    cout << "[AbstractBase] 纯虚析构实现" << endl;
}

class Dog : public AbstractBase {
public:
    void speak() override {
        cout << "[Dog] 汪汪汪！" << endl;
    }

    ~Dog() {
        cout << "[Dog] 析构函数" << endl;
    }
};


void testPureVirtualDestructor() {
    cout << "\n----- 纯虚析构 -----" << endl;
    AbstractBase* p = new Dog();
    p->speak();
    delete p;
}


/*
 * ==========================================
 * 虚析构函数注意事项：
 *
 * 1. 如果类有虚函数，就应该把析构函数也声明为虚函数
 *    （除非你确定该类不会被继承）
 *
 * 2. 纯虚析构必须提供外部实现
 *    因为派生类析构时会调用基类析构
 *
 * 3. 构造函数不能是虚函数
 *    因为构造时对象还未完全创建
 *
 * 4. 虚析构的代价：
 *    - 类增加 vptr
 *    - 析构调用有间接寻址开销
 */


// ==================== 4. 何时使用虚析构 ====================
/*
 * 何时需要虚析构函数：
 * 1. 类包含虚函数，且可能被继承
 * 2. 需要通过基类指针删除派生类对象
 * 3. 派生类有需要释放的资源（内存、文件句柄等）
 *
 * 何时不需要虚析构：
 * 1. 类不包含虚函数
 * 2. 类不会被继承
 * 3. 不需要通过基类指针删除对象
 */


// ==================== 5. 虚函数表在析构中的行为 ====================
class A {
public:
    A() { cout << "[A] 构造" << endl; }
    virtual ~A() { cout << "[A] 虚析构" << endl; }
    virtual void test() { cout << "[A] test" << endl; }
};

class B : public A {
public:
    B() { cout << "[B] 构造" << endl; }
    ~B() { cout << "[B] 析构" << endl; }
    void test() override { cout << "[B] test" << endl; }
};

void testDestructionOrder() {
    cout << "\n----- 析构顺序 -----" << endl;
    A* p = new B();
    p->test();
    delete p;
    /*
     * 析构顺序：
     * 1. B 析构函数
     * 2. A 虚析构函数
     */
}


int main() {
    cout << "========== 虚析构和纯虚析构 ==========" << endl;

    testProblem();
    testSolution();
    testPureVirtualDestructor();
    testDestructionOrder();

    cout << "\n========== 总结 ==========" << endl;
    cout << "虚析构：virtual ~类名() {} " << endl;
    cout << "作用：通过基类指针删除派生类时，正确调用派生类析构" << endl;
    cout << "纯虚析构：virtual ~类名() = 0; （需外部实现）" << endl;
    cout << "规则：有虚函数的基类，析构函数应设为虚函数" << endl;
    cout << "原因：避免内存泄漏，确保资源正确释放" << endl;
}
