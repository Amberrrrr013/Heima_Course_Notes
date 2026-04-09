#include <iostream>
using namespace std;

class ShallowCopy {
private:
    string name;
    int* score;  // 指针成员

public:
    // 构造函数
    ShallowCopy(string n, int s) {
        name = n;
        score = new int(s);  // 动态分配内存
        cout << "[构造] " << name << ", score地址: " << score << endl;
    }

    // 编译器提供的默认拷贝构造函数（浅拷贝）
    // ShallowCopy(const ShallowCopy& s) : name(s.name), score(s.score) {}

    // 析构函数
    ~ShallowCopy() {
        cout << "[析构] " << name << ", score地址: " << score << endl;
        delete score;  // 释放内存
        score = nullptr;
    }

    void show() {
        cout << name << ", score=" << *score << ", score地址: " << score << endl;
    }

    void setScore(int s) {
        *score = s;
    }
};


class DeepCopy {
private:
    string name;
    int* score;  // 指针成员

public:
    // 构造函数
    DeepCopy(string n, int s) {
        name = n;
        score = new int(s);  // 动态分配内存
        cout << "[构造] " << name << ", score地址: " << score << endl;
    }

    // 自定义拷贝构造函数（深拷贝）
    DeepCopy(const DeepCopy& s) {
        name = s.name + "_副本";
        score = new int(*s.score);  // 重新分配内存，复制数据
        cout << "[深拷贝] " << name << ", score地址: " << score << endl;
    }

    // 析构函数
    ~DeepCopy() {
        cout << "[析构] " << name << ", score地址: " << score << endl;
        delete score;
        score = nullptr;
    }

    void show() {
        cout << name << ", score=" << *score << ", score地址: " << score << endl;
    }

    void setScore(int s) {
        *score = s;
    }
};


int main() {
    cout << "========== 浅拷贝问题 ==========" << endl;

    cout << "\n--- 创建s1 ---" << endl;
    ShallowCopy s1("浅拷贝学生", 90);

    cout << "\n--- 用s1拷贝构造s2（浅拷贝）---" << endl;
    ShallowCopy s2(s1);  // 默认浅拷贝，只复制指针地址

    cout << "\n--- s1和s2的地址信息 ---" << endl;
    s1.show();
    s2.show();

    cout << "\n--- 修改s2的score ---" << endl;
    s2.setScore(100);
    s1.show();
    s2.show();

    cout << "\n--- main结束，析构s2和s1 ---" << endl;
    // 问题：s1和s2的score指针指向同一块内存
    // s2先析构释放了score，s1析构时再次释放 → 程序崩溃！


    cout << "\n\n========== 深拷贝解决 ==========" << endl;

    cout << "\n--- 创建d1 ---" << endl;
    DeepCopy d1("深拷贝学生", 90);

    cout << "\n--- 用d1拷贝构造d2（深拷贝）---" << endl;
    DeepCopy d2(d1);  // 自定义深拷贝，重新分配内存

    cout << "\n--- d1和d2的地址信息 ---" << endl;
    d1.show();
    d2.show();

    cout << "\n--- 修改d2的score ---" << endl;
    d2.setScore(100);
    d1.show();
    d2.show();

    cout << "\n--- main结束，析构d2和d1 ---" << endl;
    // d1和d2各有独立的score内存，互不影响，正确释放


    cout << "\n========== 总结 ==========" << endl;
    cout << "浅拷贝：只复制指针地址，多个对象指向同一块内存" << endl;
    cout << "       → 析构时重复delete，程序崩溃！" << endl;
    cout << "深拷贝：重新分配内存，复制数据，各对象独立" << endl;
    cout << "       → 安全可靠，推荐使用" << endl;

    return 0;
}
