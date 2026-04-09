#include <iostream>
#include <string>
using namespace std;

class Student {
private:
    string name;
    int age;

public:
    // ==================== 1. 静态成员变量 ====================
    static int totalCount;  // 声明：所有对象共享同一份

public:
    Student(string n, int a) : name(n), age(a) {
        totalCount++;
        cout << "[构造] " << name << "，当前学生数: " << totalCount << endl;
    }

    ~Student() {
        totalCount--;
        cout << "[析构] " << name << "，当前学生数: " << totalCount << endl;
    }

    // ==================== 2. 静态成员函数 ====================
    static int getTotalCount() {
        // 静态函数只能访问静态成员
        return totalCount;
    }

    // 普通成员函数可以访问所有成员
    void showInfo() {
        cout << name << ", age=" << age << ", 总人数=" << totalCount << endl;
    }
};

// ==================== 3. 静态成员必须在类外初始化 ====================
int Student::totalCount = 0;  // 类外初始化，注意不是 static


class MathTool {
public:
    // ==================== 4. 静态函数的应用场景 ====================
    // 不需要创建对象就能调用的函数
    static int max(int a, int b) {
        return a > b ? a : b;
    }

    static int min(int a, int b) {
        return a < b ? a : b;
    }

    static double pow(double base, int exp) {
        double result = 1;
        for (int i = 0; i < exp; i++) {
            result *= base;
        }
        return result;
    }
};


class Singleton {
private:
    static Singleton* instance;  // 静态指针，指向唯一实例
    int data;

    // 私有构造函数，禁止外部创建
    Singleton(int d) : data(d) {
        cout << "[Singleton构造] data=" << data << endl;
    }

public:
    // ==================== 5. 单例模式（静态指针的应用）====================
    static Singleton* getInstance() {
        if (instance == nullptr) {
            instance = new Singleton(100);
        }
        return instance;
    }

    void show() {
        cout << "Singleton data=" << data << endl;
    }
};

Singleton* Singleton::instance = nullptr;  // 初始化静态指针


int main() {
    cout << "========== 静态成员变量和静态成员函数 ==========" << endl;

    // ==================== 1. 静态成员变量演示 ====================
    cout << "\n----- 1. 静态成员变量 -----" << endl;
    cout << "初始总人数: " << Student::getTotalCount() << endl;

    Student s1("张三", 20);
    Student s2("李四", 21);
    Student s3("王五", 22);

    cout << "最终总人数: " << Student::totalCount << endl;  // 通过类名访问
    cout << "通过对象访问: " << s1.totalCount << endl;    // 也可以通过对象访问

    // ==================== 2. 静态成员函数演示 ====================
    cout << "\n----- 2. 静态成员函数 -----" << endl;
    cout << "总人数(类名调用): " << Student::getTotalCount() << endl;
    cout << "总人数(对象调用): " << s1.getTotalCount() << endl;

    // ==================== 3. 静态函数应用 ====================
    cout << "\n----- 3. 静态函数应用场景 -----" << endl;
    cout << "max(3,5)=" << MathTool::max(3, 5) << endl;
    cout << "min(3,5)=" << MathTool::min(3, 5) << endl;
    cout << "pow(2,8)=" << MathTool::pow(2, 8) << endl;

    // ==================== 4. 单例模式演示 ====================
    cout << "\n----- 4. 单例模式 -----" << endl;
    Singleton* obj1 = Singleton::getInstance();
    Singleton* obj2 = Singleton::getInstance();
    cout << "obj1==obj2? " << (obj1 == obj2 ? "是" : "否") << endl;
    obj1->show();


    // ==================== 5. 静态成员的特点 ====================
    cout << "\n----- 5. 静态成员特点总结 -----" << endl;
    cout << "1. 所有对象共享同一份内存" << endl;
    cout << "2. 可以通过 类名::成员 或 对象.成员 访问" << endl;
    cout << "3. 静态函数只能访问静态成员，不能访问普通成员" << endl;
    cout << "4. 静态成员必须在类外初始化（除非是 const int）" << endl;


    cout << "\n--- main结束 ---" << endl;
    return 0;
}
