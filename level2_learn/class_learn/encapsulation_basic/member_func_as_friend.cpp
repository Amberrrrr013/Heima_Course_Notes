#include <iostream>
#include <string>
using namespace std;

/*
 * ==========================================
 * 主题：成员函数做友元
 * ==========================================
 *
 * 之前介绍了全局函数做友元和友元类
 * 现在介绍：让另一个类的成员函数成为友元
 *
 * 语法：
 *   friend 返回类型 其他类名::成员函数名(参数);
 *
 * 注意：
 *   需要先声明其他类（声明顺序很重要）
 */

class Building;  // 前向声明

class Visitor {
public:
    // 声明这是一个成员函数
    void visit(Building& building);

    // 另一个成员函数，不是友元
    void justLook(Building& building);
};


class Building {
    // ==================== 1. 让其他类的成员函数成为友元 ====================
    friend void Visitor::visit(Building& building);

private:
    string bedroom = "卧室（私密）";
    string livingRoom = "客厅（公开）";

public:
    string address = "北京路123号";

    void show() {
        cout << "地址: " << address << endl;
        cout << "客厅: " << livingRoom << endl;
        cout << "卧室: " << bedroom << endl;
    }
};


// ==================== 2. 实现成员函数 ====================
void Visitor::visit(Building& building) {
    // visit是友元，可以访问Building的所有成员
    cout << "【visit-友元】访问客厅: " << building.livingRoom << endl;
    cout << "【visit-友元】访问卧室: " << building.bedroom << endl;  // 可以访问private！
}

void Visitor::justLook(Building& building) {
    // justLook不是友元，只能访问public成员
    cout << "【justLook-非友元】访问地址: " << building.address << endl;
    // cout << "【justLook-非友元】访问卧室: " << building.bedroom << endl;  // 错误！
}


// ==================== 3. 更复杂的例子：指定类的所有成员函数做友元 ====================
class Teacher;

class Student {
public:
    void askQuestion(Teacher& t);
    void chatWith(Teacher& t);
};

class Teacher {
    // Student类的所有成员函数都是Teacher的友元
    friend class Student;

private:
    string name = "王老师";
    int salary = 20000;  // 隐私

public:
    string subject = "数学";
};

void Student::askQuestion(Teacher& t) {
    cout << "学生问" << t.name << ": 这道题怎么做?" << endl;
    // 可以访问private
    cout << "老师工资: " << t.salary << " (访问了private)" << endl;
}

void Student::chatWith(Teacher& t) {
    cout << "学生和" << t.name << "聊天" << endl;
    cout << "老师工资: " << t.salary << " (访问了private)" << endl;
}


// ==================== 4. 一个类做另一个类的友元（对比）====================
class A;

class B {
public:
    void accessA(A& a);
};

class A {
    friend class B;  // 整个B类都是友元

private:
    int secret = 999;
};

void B::accessA(A& a) {
    cout << "B访问A的secret: " << a.secret << endl;
}


int main() {
    cout << "========== 成员函数做友元 ==========" << endl;

    Building building;
    Visitor visitor;

    // ==================== 1. 成员函数做友元 ====================
    cout << "\n----- 1. 成员函数做友元 -----" << endl;
    visitor.visit(building);      // visit是友元，可以访问所有成员
    visitor.justLook(building);   // justLook不是友元，只能访问public

    // ==================== 2. 友元类对比 ====================
    cout << "\n----- 2. Student所有成员函数都是Teacher友元 -----" << endl;
    Teacher teacher;
    Student student;
    student.askQuestion(teacher);
    student.chatWith(teacher);

    // ==================== 3. 一个类做友元 ====================
    cout << "\n----- 3. 一个类做友元（整个类）-----" << endl;
    A a;
    B b;
    b.accessA(a);

    // ==================== 4. 总结 ====================
    cout << "\n----- 总结 -----" << endl;
    cout << "1. 成员函数做友元: friend 返回类型 类名::函数名(参数);" << endl;
    cout << "2. 需要前向声明类，并确保函数在类外部实现" << endl;
    cout << "3. 一个类做友元: friend class 类名; (所有成员函数都是友元)" << endl;
    cout << "4. 选择哪种友元取决于需求:" << endl;
    cout << "   - 只让某个成员函数访问 → 成员函数做友元" << endl;
    cout << "   - 让所有成员函数访问 → 类做友元" << endl;

    return 0;
}
