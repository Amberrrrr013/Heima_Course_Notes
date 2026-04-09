#include <iostream>
#include <string>
using namespace std;

// 前向声明
class FriendClass;

// 基类 Base，展示三种访问权限
class Base {
public:                 // ===== public: 公开访问 =====
    string public_var = "public_var";

protected:              // ===== protected: 保护访问 =====
    string protected_var = "protected_var";

private:                // ===== private: 私有访问 =====
    string private_var = "private_var";

public:
    // 通过公有成员函数访问私有成员（封装）
    void showPrivate() {
        cout << "通过公有函数访问private: " << private_var << endl;
    }

    // 演示类内部可以访问所有成员
    void showAll() {
        cout << "=== 类内部访问 ===" << endl;
        cout << "  public_var:    " << public_var << endl;
        cout << "  protected_var: " << protected_var << endl;
        cout << "  private_var:   " << private_var << endl;
    }

    // 声明友元类
    friend class FriendClass;
};


// 派生类（公有继承）
class DerivedPublic : public Base {
public:
    void showInheritance() {
        cout << "\n=== 派生类(public继承)内部访问 ===" << endl;
        cout << "  public_var:    " << public_var << " ✅ 可访问" << endl;
        cout << "  protected_var: " << protected_var << " ✅ 可访问(继承后变protected)" << endl;
        // cout << "  private_var: " << private_var; // ❌ 编译错误，private不可访问
    }
};


// 派生类（保护继承）
class DerivedProtected : protected Base {
public:
    void showInheritance() {
        cout << "\n=== 派生类(protected继承)内部访问 ===" << endl;
        cout << "  public_var:    " << public_var << " ✅ 可访问" << endl;
        cout << "  protected_var: " << protected_var << " ✅ 可访问" << endl;
        // cout << "  private_var: " << private_var; // ❌ 编译错误
    }
};


// 派生类（私有继承）
class DerivedPrivate : private Base {
public:
    void showInheritance() {
        cout << "\n=== 派生类(private继承)内部访问 ===" << endl;
        cout << "  public_var:    " << public_var << " ✅ 可访问" << endl;
        cout << "  protected_var: " << protected_var << " ✅ 可访问" << endl;
        // cout << "  private_var: " << private_var; // ❌ 编译错误
    }
};


// 友元类
class FriendClass {
public:
    void accessBase(Base& b) {
        cout << "\n=== 友元类访问 ===" << endl;
        cout << "  public_var:    " << b.public_var << " ✅ 可访问" << endl;
        cout << "  protected_var: " << b.protected_var << " ✅ 可访问" << endl;
        cout << "  private_var:   " << b.private_var << " ✅ 可访问(友元特权)" << endl;
    }
};


int main() {
    Base base;
    DerivedPublic dpub;
    FriendClass friend_obj;

    // ==================== 1. 类外部(通过对象)访问 ====================
    cout << "========== 1. 类外部(通过对象)访问 ==========" << endl;
    cout << "base.public_var: " << base.public_var << " ✅ 可访问" << endl;
    // base.protected_var;  // ❌ 编译错误
    // base.private_var;    // ❌ 编译错误
    base.showPrivate();    // ✅ 通过公有函数间接访问

    // ==================== 2. 派生类(public继承)访问 ====================
    cout << "\n========== 2. 派生类(public继承)通过对象访问 ==========" << endl;
    cout << "dpub.public_var: " << dpub.public_var << " ✅ 公开给外部" << endl;
    // dpub.protected_var;  // ❌ 编译错误，protected成员对象不可直接访问
    // dpub.private_var;     // ❌ 编译错误

    // 在派生类内部可以访问protected
    dpub.showInheritance();

    // ==================== 3. 派生类(protected/private继承) ====================
    DerivedProtected dprot;
    DerivedPrivate dpriv;

    // protected继承后，公有成员变protected，外部不可访问
    // dprot.public_var;  // ❌ 编译错误

    dprot.showInheritance();
    dpriv.showInheritance();

    // ==================== 4. 友元访问 ====================
    friend_obj.accessBase(base);

    // ==================== 总结表格 ====================
    cout << "\n========== 访问权限总结表 ==========" << endl;
    cout << "| 访问位置          | public | protected | private |" << endl;
    cout << "|-------------------|--------|-----------|---------|" << endl;
    cout << "| 类内部            |   ✅   |     ✅    |    ✅   |" << endl;
    cout << "| 友元函数          |   ✅   |     ✅    |    ✅   |" << endl;
    cout << "| 派生类(public继承)|   ✅   |     ✅    |    ❌   |" << endl;
    cout << "| 派生类(protected) |   ✅   |     ✅    |    ❌   |" << endl;
    cout << "| 派生类(private)   |   ✅   |     ✅    |    ❌   |" << endl;
    cout << "| 类外部(通过对象)  |   ✅   |     ❌    |    ❌   |" << endl;

    return 0;
}
