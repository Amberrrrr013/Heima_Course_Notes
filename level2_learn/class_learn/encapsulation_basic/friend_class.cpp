#include <iostream>
#include <string>
using namespace std;

/*
 * ==========================================
 * 主题：友元类
 * ==========================================
 *
 * 友元类的语法：
 *   friend class 类名;
 *
 * 特点：
 * - 友元类的所有成员函数都可以访问原类的所有成员
 * - 友元关系是单向的（A是B的友元 ≠ B是A的友元）
 * - 友元关系不能传递（A是B的友元，B是C的友元 ≠ A是C的友元）
 */

class Girl {
    // ==================== 1. 声明友元类 ====================
    friend class FriendClass;  // FriendClass是Girl的友元类

private:
    string name = "小红";
    int age = 22;
    string phone = "138****8888";  // 隐私信息

public:
    string hobby = "唱歌";

    Girl(string n, int a) : name(n), age(a) {}
};


class FriendClass {
private:
    string friendName;

public:
    FriendClass(string name) : friendName(name) {}

    // ==================== 2. 友元类的成员函数可以访问Girl的所有成员 ====================
    void visitGirl(Girl& girl) {
        cout << "【FriendClass】访问Girl" << endl;
        cout << "  名字: " << girl.name << endl;      // 访问private
        cout << "  年龄: " << girl.age << endl;        // 访问private
        cout << "  电话: " << girl.phone << endl;      // 访问private
        cout << "  爱好: " << girl.hobby << endl;      // 访问public
    }

    // 友元类的成员函数可以修改Girl的成员
    void modifyGirl(Girl& girl) {
        girl.age = 23;  // 修改private成员
        girl.hobby = "跳舞";  // 修改public成员
        cout << "【FriendClass】修改了Girl的信息" << endl;
    }
};


// ==================== 3. 友元关系是单向的 ====================
class A {
    friend class B;

private:
    int secretA = 100;
};

class B {
public:
    void accessA(A& a) {
        cout << "B访问A的secret: " << a.secretA << endl;  // 可以访问
    }
};

// class A {
//     friend class C;  // 如果A没有声明C是友元，C就不能访问A
// };

class C {
public:
    void accessA(A& a) {
        // cout << "C访问A的secret: " << a.secretA << endl;  // 错误！A不是C的友元
    }
};


// ==================== 4. 友元不能传递 ====================
class Test1 {
    friend class Test2;

private:
    int data1 = 1;
};

class Test2 {
    friend class Test3;

public:
    void accessTest1(Test1& t1) {
        cout << "Test2访问Test1: " << t1.data1 << endl;  // 可以
    }
};

class Test3 {
public:
    void accessTest1(Test1& t1) {
        // cout << "Test3访问Test1: " << t1.data1 << endl;  // 错误！友元不能传递
    }
};


int main() {
    cout << "========== 友元类 ==========" << endl;

    Girl girl("小红", 22);
    FriendClass friendClass("小明");

    // ==================== 1. 友元类访问 ====================
    cout << "\n----- 1. 友元类访问所有成员 -----" << endl;
    friendClass.visitGirl(girl);

    cout << "\n----- 2. 修改Girl的成员 -----" << endl;
    friendClass.modifyGirl(girl);
    friendClass.visitGirl(girl);  // 验证修改

    // ==================== 2. 友元关系单向 ====================
    cout << "\n----- 3. 友元关系单向 -----" << endl;
    A a;
    B b;
    b.accessA(a);  // B可以访问A，因为A声明B是友元

    // a.accessB();  // 错误！A不是B的友元（A没有访问B的权限）

    // ==================== 3. 总结 ====================
    cout << "\n----- 总结 -----" << endl;
    cout << "1. 友元类的所有成员函数都可以访问原类的所有成员" << endl;
    cout << "2. 友元关系是单向的" << endl;
    cout << "3. 友元关系不能传递" << endl;
    cout << "4. 语法: friend class 类名;" << endl;
    cout << "5. 友元破坏封装，但有时是必要且合理的设计" << endl;

    return 0;
}
