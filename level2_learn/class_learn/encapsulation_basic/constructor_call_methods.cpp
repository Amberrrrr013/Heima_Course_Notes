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

    // ==================== 2. 单参数构造函数（可隐式转换）====================
    Student(string n) {
        name = n;
        age = 0;
        cout << "[单参构造] " << name << endl;
    }

    // 专门接受 const char* 的构造函数（让字符串字面量隐式转换生效）
    Student(const char* n) {
        name = n;
        age = 0;
        cout << "[const char*构造] " << name << endl;
    }

    // ==================== 3. 双参数构造函数 ====================
    Student(string n, int a) {
        name = n;
        age = a;
        cout << "[双参构造] " << name << ", age=" << age << endl;
    }

    // ==================== 4. 拷贝构造函数 ====================
    Student(const Student& s) {
        name = s.name + "_副本";
        age = s.age;
        cout << "[拷贝构造] " << name << endl;
    }

    // ==================== 析构函数 ====================
    ~Student() {
        cout << "[析构] " << name << endl;
    }

    void show() {
        cout << "  " << name << ", age=" << age << endl;
    }
};


int main() {
    cout << "========== 构造函数调用方法汇总 ==========" << endl;

    // ==================== 一、括号法（常用）====================
    cout << "\n----- 一、括号法 -----" << endl;

    // 1. 默认构造：不要加括号！
    // Student s1();  // ❌ 错误：编译器认为是函数声明，不是对象
    Student s1;       // ✅ 正确：不加括号
    Student s1_2;    // 另一个默认构造

    // 2. 带参构造：必须加括号
    Student s2("张三", 20);  // ✅ 正确

    // 3. 拷贝构造
    Student s3(s2);         // ✅ 正确


    // ==================== 二、显式法 ====================
    cout << "\n----- 二、显式法 -----" << endl;

    // 1. 默认构造
    Student s4 = Student();  // ✅ 显式调用默认构造

    // 2. 带参构造
    Student s5 = Student("李四", 21);  // ✅ 显式调用带参构造

    // 3. 拷贝构造
    Student s6 = Student(s2);          // ✅ 显式调用拷贝构造

    // 4. 匿名对象（没有名字的对象，用完即销毁）
    cout << "创建匿名对象..." << endl;
    Student("临时学生", 99);  // 匿名对象，所在语句结束后销毁
    cout << "匿名对象已销毁" << endl;

    // 注意：不要用拷贝构造初始化匿名对象！
    // Student(s2);  // ❌ 错误：编译器无法识别这是对象还是函数声明


    // ==================== 三、隐式转换法 ====================
    cout << "\n----- 三、隐式转换法 -----" << endl;

    // 场景：只有一个string参数时，可以隐式转换
    Student s7 = "王五";      // ✅ 隐式转换：Student("王五", 0)
    s7.show();

    // 注意：隐式转换只能单参数时使用
    // Student s8 = 100;  // ❌ 错误：无法隐式转换int

    // 显式禁止隐式转换
    cout << "\n----- 四、explicit 禁止隐式转换 -----" << endl;
    // 如果构造函数前加了 explicit：
    // Student s9 = "赵六";  // ❌ 编译错误，无法隐式转换


    // ==================== 四、拷贝构造的其他调用时机 ====================
    cout << "\n----- 五、拷贝构造的其他调用时机 -----" << endl;

    // 1. 作为函数参数（按值传递）
    auto func = [](Student temp) {
        temp.show();
    };
    cout << "传值参数将触发拷贝构造..." << endl;
    func(s2);

    // 2. 作为函数返回值（按值返回）- 演示用lambda
    auto func2 = []() -> Student {
        Student temp("返回值", 22);
        cout << "  返回时触发拷贝构造..." << endl;
        return temp;
    };
    Student ret = func2();


    // ==================== 总结 ====================
    cout << "\n========== 总结 ==========" << endl;
    cout << "1. 默认构造：Student s;  （不要加括号！）" << endl;
    cout << "2. 带参构造：Student s(\"名\", 年);" << endl;
    cout << "3. 拷贝构造：Student s(s2);" << endl;
    cout << "4. 匿名对象：Student(\"名\", 年); 用完即销毁" << endl;
    cout << "5. 隐式转换：Student s = \"单参数\";（单参数时可用）" << endl;
    cout << "6. 显式调用：Student s = Student(参数);" << endl;

    return 0;
}
