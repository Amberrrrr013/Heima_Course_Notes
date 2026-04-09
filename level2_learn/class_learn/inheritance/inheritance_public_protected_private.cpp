#include <iostream>
#include <string>
using namespace std;

/*
 * ==========================================
 * 主题：继承方式（public / protected / private）
 * ==========================================
 *
 * 三种继承方式影响基类成员在派生类中的访问权限
 *
 * | 继承方式      | 基类public | 基类protected | 基类private |
 * |---------------|------------|---------------|-------------|
 * | public继承    | → public  | → protected  | 不可见      |
 * | protected继承 | → protected| → protected  | 不可见      |
 * | private继承   | → private | → private    | 不可见      |
 */

class Base {
public:
    int publicVar = 1;
protected:
    int protectedVar = 2;
private:
    int privateVar = 3;

public:
    Base() {
        cout << "Base构造" << endl;
    }
};


// ==================== 1. public 继承 ====================
class PublicDerived : public Base {
public:
    PublicDerived() {
        cout << "PublicDerived构造" << endl;
        cout << "publicVar: " << publicVar << "  ✓ 可访问" << endl;
        cout << "protectedVar: " << protectedVar << "  ✓ 可访问（继承后变protected）" << endl;
        // cout << privateVar;  // ❌ 不可访问
    }
};


// ==================== 2. protected 继承 ====================
class ProtectedDerived : protected Base {
public:
    ProtectedDerived() {
        cout << "ProtectedDerived构造" << endl;
        cout << "publicVar: " << publicVar << "  ✓ 可访问（继承后变protected）" << endl;
        cout << "protectedVar: " << protectedVar << "  ✓ 可访问" << endl;
        // cout << privateVar;  // ❌ 不可访问
    }
};


// ==================== 3. private 继承 ====================
class PrivateDerived : private Base {
public:
    PrivateDerived() {
        cout << "PrivateDerived构造" << endl;
        cout << "publicVar: " << publicVar << "  ✓ 可访问（继承后变private）" << endl;
        cout << "protectedVar: " << protectedVar << "  ✓ 可访问（继承后变private）" << endl;
        // cout << privateVar;  // ❌ 不可访问
    }
};


int main() {
    cout << "========== 继承方式 ==========" << endl;

    // ==================== 1. public 继承 ====================
    cout << "\n----- 1. public 继承 -----" << endl;
    PublicDerived pub;
    cout << "pub.publicVar: " << pub.publicVar << endl;  // ✓ 外部可访问
    // pub.protectedVar;  // ❌ protected成员外部不可访问

    // ==================== 2. protected 继承 ====================
    cout << "\n----- 2. protected 继承 -----" << endl;
    ProtectedDerived prot;
    // pub.publicVar;  // ❌ 继承后变protected，外部不可访问

    // ==================== 3. private 继承 ====================
    cout << "\n----- 3. private 继承 -----" << endl;
    PrivateDerived priv;
    // priv.publicVar;  // ❌ 继承后变private，外部不可访问


    // ==================== 总结 ====================
    cout << "\n========== 总结 ==========" << endl;
    cout << "| 继承方式   | public成员 | protected成员 | private成员 |" << endl;
    cout << "|------------|------------|---------------|-------------|" << endl;
    cout << "| public     | public     | protected     | 不可见      |" << endl;
    cout << "| protected  | protected  | protected     | 不可见      |" << endl;
    cout << "| private    | private    | private       | 不可见      |" << endl;

    cout << "\n最常用: public继承（保持基类成员的访问级别）" << endl;

    return 0;
}
