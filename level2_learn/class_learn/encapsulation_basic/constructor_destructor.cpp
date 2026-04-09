#include <iostream>
using namespace std;

class Student {
private:
    string name;
    int age;
    int* score;      // 演示析构函数清理动态内存

public:
    // ==================== 1. 默认构造函数 ====================
    Student() {
        name = "未知";
        age = 0;
        score = nullptr;
        cout << "[默认构造] " << name << " 已创建" << endl;
    }

    // ==================== 2. 带参构造函数 ====================
    Student(string n, int a) {
        name = n;
        age = a;
        score = new int(0);  // 动态分配内存
        cout << "[带参构造] " << name << " 年龄=" << age << " 已创建" << endl;
    }

    // ==================== 3. 拷贝构造函数 ====================
    Student(const Student& s) {
        name = s.name + "_副本";
        age = s.age;
        score = new int(*s.score);  // 深拷贝
        cout << "[拷贝构造] " << name << " 已创建" << endl;
    }

    // ==================== 4. 析构函数 ====================
    ~Student() {
        if (score != nullptr) {
            delete score;  // 释放动态内存
            score = nullptr;
        }
        cout << "[析构函数] " << name << " 已销毁" << endl;
    }

    // 成员函数
    void setInfo(string n, int a) {
        name = n;
        age = a;
    }
    void show() {
        cout << "  " << name << ", 年龄=" << age << endl;
    }
};

// ==================== 全局函数，验证栈上对象的构造析构 ====================
void testLocalObject() {
    cout << "\n--- 进入 testLocalObject 函数 ---" << endl;
    Student s3("局部学生", 22);
    cout << "--- 即将离开 testLocalObject 函数 ---" << endl;
}


int main() {
    cout << "========== 构造函数和析构函数演示 ==========" << endl;

    // 1. 默认构造函数
    cout << "\n--- 1. 默认构造 ---" << endl;
    Student s1;

    // 2. 带参构造函数
    cout << "\n--- 2. 带参构造 ---" << endl;
    Student s2("张三", 20);

    // 3. 拷贝构造函数
    cout << "\n--- 3. 拷贝构造 ---" << endl;
    Student s2_copy(s2);

    // 4. 栈上对象，作用域结束自动析构
    cout << "\n--- 4. 局部对象自动析构 ---" << endl;
    testLocalObject();

    // 5. 堆上对象，需手动 delete 才会析构
    cout << "\n--- 5. 堆对象手动析构 ---" << endl;
    Student* p = new Student("堆学生", 25);
    delete p;  // 手动调用析构函数

    cout << "\n--- 6. main 即将结束 ---" << endl;

    return 0;
}
