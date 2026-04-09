#include <iostream>
#include <string>
using namespace std;

/*
 * ==========================================
 * 主题：全局函数做友元
 * ==========================================
 *
 * 友元（friend）是一种突破封装的技术。
 * 友元函数可以访问类的private和protected成员。
 *
 * 全局函数做友元的语法：
 *   friend 返回类型 函数名(参数);
 *
 * 注意：
 * - 友元函数不是类的成员函数
 * - 友元函数可以访问类的私有成员
 * - 友元关系不能传递（A是B的友元，B是C的友元 ≠ A是C的友元）
 * - 友元关系不能继承
 */

class Building {
    // ==================== 1. 声明友元函数 ====================
    // 让全局函数 visitBuilding 成为友元
    friend void visitBuilding(Building& building);
    // 让全局函数 visitBedroom 成为友元
    friend void visitBedroom(Building& building);

public:
    string address;
    string livingRoom;  // 客厅是public的，普通函数可以访问
    string kitchen;    // 厨房也是public的

private:
    string bedroom;     // 卧室是private的，只有友元能访问

public:
    Building(string addr) : address(addr), livingRoom("客厅"), kitchen("厨房"), bedroom("卧室") {}

    void showAll() {
        cout << "地址: " << address << endl;
        cout << "客厅: " << livingRoom << endl;
        cout << "厨房: " << kitchen << endl;
        cout << "卧室: " << bedroom << endl;
    }
};


// ==================== 2. 普通全局函数（不是友元）====================
void visitLivingRoom(Building& building) {
    // 客厅和地址是public的，可以直接访问
    cout << "【普通函数】访问客厅: " << building.livingRoom << endl;
    cout << "【普通函数】访问地址: " << building.address << endl;
    // cout << "【普通函数】访问卧室: " << building.bedroom << endl;  // 错误！不能访问private
}


// ==================== 3. 友元全局函数（可以访问所有成员）====================
void visitBuilding(Building& building) {
    cout << "【友元函数】访问客厅: " << building.livingRoom << endl;
    cout << "【友元函数】访问厨房: " << building.kitchen << endl;
    cout << "【友元函数】访问卧室: " << building.bedroom << endl;  // 可以访问private！
}

void visitBedroom(Building& building) {
    cout << "【友元函数】访问卧室: " << building.bedroom << endl;
}


// ==================== 4. 带参数的友元函数 ====================
class Teacher {
    friend void teach(Teacher& t, string subject);

private:
    string name = "老师";
    int salary = 10000;  // 隐私数据
};

void teach(Teacher& t, string subject) {
    cout << t.name << " 教 " << subject << endl;
    // 可以访问private成员
    cout << t.name << " 的工资是 " << t.salary << endl;
}


int main() {
    cout << "========== 全局函数做友元 ==========" << endl;

    Building building("北京路123号");

    // ==================== 1. 普通全局函数 ====================
    cout << "\n----- 1. 普通全局函数 -----" << endl;
    visitLivingRoom(building);

    // ==================== 2. 友元全局函数 ====================
    cout << "\n----- 2. 友元全局函数 -----" << endl;
    visitBuilding(building);

    cout << "\n----- 3. 另一个友元函数 -----" << endl;
    visitBedroom(building);

    // ==================== 3. 带参数的友元 ====================
    cout << "\n----- 4. 带参数的友元函数 -----" << endl;
    Teacher teacher;
    teach(teacher, "数学");

    // ==================== 4. 总结 ====================
    cout << "\n----- 总结 -----" << endl;
    cout << "1. 友元函数不是类的成员函数" << endl;
    cout << "2. 在类内部用 friend 声明全局函数，该函数就可以访问类的私有成员" << endl;
    cout << "3. 语法: friend 返回类型 函数名(参数);" << endl;
    cout << "4. 友元可以访问private/protected成员，打破了封装" << endl;

    return 0;
}
