#include <iostream>
using namespace std;

class Student {
private:
    string name;
    int age;

public:
    // ==================== 1. 默认构造函数 ====================
    Student() {
        name = "未知";
        age = 0;
        cout << "[默认构造] " << name << endl;
    }

    // ==================== 2. 带参构造函数 ====================
    Student(string n, int a) {
        name = n;
        age = a;
        cout << "[带参构造] " << name << endl;
    }

    // ==================== 3. 拷贝构造函数 ====================
    Student(const Student& s) {
        name = s.name + "_副本";
        age = s.age;
        cout << "[拷贝构造] " << name << " (来自 " << s.name << ")" << endl;
    }

    // ==================== 析构函数 ====================
    ~Student() {
        cout << "[析构] " << name << endl;
    }

    // 获取信息
    string getName() { return name; }
    int getAge() { return age; }
};


// ==================== 场景二：值传递触发拷贝构造 ====================
void funcByValue(Student s) {
    cout << "[funcByValue] 参数名: " << s.getName() << endl;
}   // 函数结束，s被析构


// ==================== 场景三：值返回触发拷贝构造 ====================
Student funcByReturn() {
    Student temp("返回值", 22);
    cout << "[funcByReturn] local temp 地址: " << &temp << endl;
    return temp;  // 返回时触发拷贝构造
}


// ==================== 主函数 ====================
int main() {
    cout << "========== 拷贝构造三种触发场景 ==========" << endl;


    // ==================== 场景一：已创建对象初始化新对象 ====================
    cout << "\n----- 场景一：已创建对象初始化新对象 -----" << endl;

    Student s1("张三", 20);        // 带参构造 s1
    cout << "--- s1已创建完毕 ---" << endl;

    Student s2(s1);                // 拷贝构造：用s1初始化s2
    cout << "s1地址: " << &s1 << ", s2地址: " << &s2 << endl;
    cout << "s1名字: " << s1.getName() << ", s2名字: " << s2.getName() << endl;


    // ==================== 场景二：值传递触发拷贝构造 ====================
    cout << "\n----- 场景二：值传递触发拷贝构造 -----" << endl;
    cout << "调用 funcByValue(s1) 之前..." << endl;
    funcByValue(s1);                // 按值传递，触发拷贝构造
    cout << "funcByValue 调用完毕，s1未受影响: " << s1.getName() << endl;


    // ==================== 场景三：值返回触发拷贝构造 ====================
    cout << "\n----- 场景三：值返回触发拷贝构造 -----" << endl;
    cout << "调用 funcByReturn() 之前..." << endl;
    Student s3 = funcByReturn();    // 返回值触发拷贝构造
    cout << "s3地址: " << &s3 << endl;
    cout << "s3名字: " << s3.getName() << endl;


    // ==================== 总结 ====================
    cout << "\n========== 总结 ==========" << endl;
    cout << "1. 已创建对象初始化新对象: Student s2(s1);" << endl;
    cout << "2. 值传递: funcByValue(s1); 会拷贝一份" << endl;
    cout << "3. 值返回: Student s3 = funcByReturn(); 返回时拷贝" << endl;


    cout << "\n--- main 即将结束 ---" << endl;
    return 0;
}
