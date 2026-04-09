#include <iostream>
#include <string>
using namespace std;

/*
 * ==========================================
 * 主题：多态的其他重要知识点
 * ==========================================
 */

// ==================== 1. 协变返回类型 ====================
/*
 * 协变返回类型：
 * 派生类重写虚函数时，返回类型可以是基类返回类型的派生类
 * （仅适用于返回指针或引用的情况）
 */

class Base {
public:
    virtual Base* clone() {
        cout << "[Base] clone()" << endl;
        return new Base(*this);
    }
    virtual ~Base() {}
};

class Derived : public Base {
public:
    // 协变返回类型：返回 Derived* 而不是 Base*
    Derived* clone() override {
        cout << "[Derived] clone()" << endl;
        return new Derived(*this);
    }
};

void testCovariant() {
    cout << "\n----- 1. 协变返回类型 -----" << endl;
    Base* b = new Derived();
    Base* copy = b->clone();  // 返回 Derived*，但类型是 Base*
    delete b;
    delete copy;
}


// ==================== 2. 虚函数与默认参数 ====================
/*
 * 重要规则：虚函数默认参数按静态类型（编译时类型）确定
 * 而不是按动态类型（运行时类型）确定
 */

class BaseArgs {
public:
    virtual void test(int x = 100) {
        cout << "[BaseArgs] x = " << x << endl;
    }
    virtual ~BaseArgs() {}
};

class DerivedArgs : public BaseArgs {
public:
    void test(int x = 200) override {
        cout << "[DerivedArgs] x = " << x << endl;
    }
};

void testVirtualDefaultArgs() {
    cout << "\n----- 2. 虚函数与默认参数 -----" << endl;
    BaseArgs* b = new DerivedArgs();
    b->test();  // 输出 [DerivedArgs] x = 100，不是 200！
    // 默认参数按基类定义，函数体按派生类
    delete b;
}


// ==================== 3. 隐藏（Hide）与重写（Override） ====================
class BaseHide {
public:
    virtual void func(int x) {
        cout << "[BaseHide] func(int): " << x << endl;
    }
    virtual void func(int x, int y) {
        cout << "[BaseHide] func(int, int): " << x << ", " << y << endl;
    }
};

class DerivedHide : public BaseHide {
public:
    // 重写：参数完全相同
    void func(int x) override {
        cout << "[DerivedHide] func(int): " << x << endl;
    }

    // 隐藏：参数不同（不是重写）
    void func(double x) {
        cout << "[DerivedHide] func(double): " << x << endl;
    }
};

void testHideVsOverride() {
    cout << "\n----- 3. 隐藏 vs 重写 -----" << endl;
    DerivedHide d;
    BaseHide* p = &d;

    d.func(1);       // DerivedHide 版本（重写）
    d.func(1.5);     // DerivedHide 版本（隐藏）

    p->func(1);      // DerivedHide 版本（通过vtable调用）
    p->func(1.5);    // BaseHide 版本（double版本被隐藏）
}


// ==================== 4. 多态与inline ====================
/*
 * 虚函数可以是 inline，但：
 * - inline 是编译时建议，编译器可能忽略
 * - 虚函数调用需要运行时绑定，可能导致 inline 失效
 */

class InlineTest {
public:
    // 虚函数 + inline
    virtual inline void test() {
        cout << "[InlineTest] inline virtual" << endl;
    }
    virtual ~InlineTest() {}
};


// ==================== 5. 虚函数与构造/析构函数 ====================
/*
 * 构造函数不能是虚函数
 * 析构函数可以是虚函数（通常应该设为虚函数）
 *
 * 在构造和析构期间，虚函数调用按当前构造/析构的类层次确定
 * 而不是按最终创建的对象类型确定
 */

class BaseConstruct {
public:
    BaseConstruct() {
        cout << "[BaseConstruct] 构造" << endl;
        // 在基类构造期间调用虚函数
        init();  // 调用本类的 init()
    }

    virtual void init() {
        cout << "[BaseConstruct] init()" << endl;
    }

    virtual ~BaseConstruct() {
        cout << "[BaseConstruct] 析构" << endl;
        cleanup();  // 调用本类的 cleanup()
    }

    virtual void cleanup() {
        cout << "[BaseConstruct] cleanup()" << endl;
    }
};

class DerivedConstruct : public BaseConstruct {
public:
    DerivedConstruct() {
        cout << "[DerivedConstruct] 构造" << endl;
    }

    void init() override {
        cout << "[DerivedConstruct] init()" << endl;
    }

    ~DerivedConstruct() {
        cout << "[DerivedConstruct] 析构" << endl;
    }

    void cleanup() override {
        cout << "[DerivedConstruct] cleanup()" << endl;
    }
};

void testConstructorDestructorVirtual() {
    cout << "\n----- 5. 构造/析构中的虚函数 -----" << endl;
    cout << "构造顺序：基类构造 -> 调用 init()（基类版本）-> 派生类构造" << endl;
    cout << "析构顺序：派生类析构 -> 调用 cleanup()（基类版本）-> 基类析构" << endl;

    DerivedConstruct d;
    /*
     * 输出：
     * [BaseConstruct] 构造
     * [BaseConstruct] init()    ← 不是 DerivedConstruct 版本！
     * [DerivedConstruct] 构造
     * [DerivedConstruct] 析构
     * [BaseConstruct] cleanup()  ← 不是 DerivedConstruct 版本！
     * [BaseConstruct] 析构
     */
}


// ==================== 6. 多重继承与虚函数 ====================
class A1 {
public:
    virtual void test() { cout << "[A1] test()" << endl; }
    virtual ~A1() {}
};

class A2 {
public:
    virtual void test() { cout << "[A2] test()" << endl; }
    virtual ~A2() {}
};

class Multi : public A1, public A2 {
public:
    // 同时重写两个基类的虚函数
    void test() override {
        cout << "[Multi] test()" << endl;
    }
};

void testMultipleInheritance() {
    cout << "\n----- 6. 多重继承与虚函数 -----" << endl;
    Multi m;

    A1* p1 = &m;
    A2* p2 = &m;

    p1->test();  // [Multi] test()
    p2->test();  // [Multi] test()

    // 两个指针指向同一个对象，调用同一个函数
}


// ==================== 7. 虚函数与访问权限 ====================
class BaseAccess {
public:
    virtual void publicVirtual() {
        cout << "[BaseAccess] public virtual" << endl;
    }

protected:
    virtual void protectedVirtual() {
        cout << "[BaseAccess] protected virtual" << endl;
    }

private:
    virtual void privateVirtual() {
        cout << "[BaseAccess] private virtual" << endl;
    }
};

class DerivedAccess : public BaseAccess {
public:
    // 重写可以改变访问权限（更宽松）
    void publicVirtual() override {
        cout << "[DerivedAccess] public override" << endl;
    }

    void protectedVirtual() override {
        cout << "[DerivedAccess] protected override" << endl;
    }

    // 私有虚函数不能被重写（隐藏）
    // void privateVirtual() override {} // 错误！
};

void testAccessRights() {
    cout << "\n----- 7. 虚函数访问权限 -----" << endl;
    DerivedAccess d;
    BaseAccess* p = &d;

    p->publicVirtual();    // 正常工作
    // p->protectedVirtual() // 不可访问（protected）

    d.protectedVirtual();  // 正常工作（派生类内部可访问）
}


// ==================== 8. 虚函数与static成员 ====================
class BaseStatic {
public:
    static int staticVar;
    virtual void test() {
        cout << "[BaseStatic] test()" << endl;
    }
};

int BaseStatic::staticVar = 100;

class DerivedStatic : public BaseStatic {
public:
    void test() override {
        cout << "[DerivedStatic] test()" << endl;
    }
};

/*
 * 重要特性：
 * - static 成员函数不能是虚函数
 * - 虚函数按动态类型调用，static 按静态类型调用
 * - static 成员不属于对象，没有 vptr
 */

void testStaticWithVirtual() {
    cout << "\n----- 8. 虚函数与static -----" << endl;
    DerivedStatic d;
    BaseStatic* p = &d;

    p->test();       // 虚函数，按动态类型调用 DerivedStatic::test()
    p->staticVar;    // static 成员，按静态类型访问 BaseStatic::staticVar
}


int main() {
    cout << "========== 多态的其他重要知识点 ==========" << endl;

    testCovariant();
    testVirtualDefaultArgs();
    testHideVsOverride();
    testConstructorDestructorVirtual();
    testMultipleInheritance();
    testAccessRights();
    testStaticWithVirtual();

    cout << "\n========== 总结 ==========" << endl;
    cout << "协变返回类型：派生类可返回基类返回类型的派生类指针/引用" << endl;
    cout << "默认参数：虚函数默认参数按静态类型确定（可能不是你期望的）" << endl;
    cout << "隐藏：参数不同的函数会隐藏基类同名函数" << endl;
    cout << "构造/析构期间：虚函数调用按当前类确定，不是最终派生类" << endl;
    cout << "访问权限：重写可以改变访问权限（只能变得更宽松）" << endl;
    cout << "static：static函数不能是虚函数，按静态类型访问" << endl;
}
