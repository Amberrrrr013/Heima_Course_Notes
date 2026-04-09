#include <iostream>
using namespace std;

/*
 * ==========================================
 * 主题：多态 - 同一个接口，不同的行为
 * ==========================================
 *
 * 多态的条件：
 * 1. 继承关系
 * 2. 基类方法声明为virtual
 * 3. 派生类重写该方法
 * 4. 通过基类指针/引用调用
 */

class Animal {
public:
    // ==================== 1. 虚函数：允许派生类重写 ====================
    virtual void speak() {
        cout << "[Animal] 动物发出声音" << endl;
    }

    // 虚析构函数（后续会讲）
    virtual ~Animal() {
        cout << "[Animal] 析构" << endl;
    }
};


class Dog : public Animal {
public:
    // ==================== 2. 重写基类的virtual方法 ====================
    void speak() override {
        cout << "[Dog] 汪汪汪！" << endl;
    }
};


class Cat : public Animal {
public:
    void speak() override {
        cout << "[Cat] 喵喵喵！" << endl;
    }
};


class Duck : public Animal {
public:
    void speak() override {
        cout << "[Duck] 嘎嘎嘎！" << endl;
    }
};


// ==================== 3. 统一的接口处理所有动物 ====================
void letSpeak(Animal& animal) {
    // 同一个函数，传入不同动物，行为不同
    animal.speak();
}


int main() {
    cout << "========== 多态 ==========" << endl;

    // ==================== 1. 普通方式：每个动物单独处理 ====================
    cout << "\n----- 1. 普通方式（不用多态）-----" << endl;
    Dog dog;
    Cat cat;
    Duck duck;

    dog.speak();
    cat.speak();
    duck.speak();

    // ==================== 2. 多态方式：统一接口 ====================
    cout << "\n----- 2. 多态方式（用virtual）-----" << endl;
    letSpeak(dog);
    letSpeak(cat);
    letSpeak(duck);

    // ==================== 3. 基类指针实现多态 ====================
    cout << "\n----- 3. 基类指针实现多态 -----" << endl;
    Animal* animals[] = {&dog, &cat, &duck};

    for (int i = 0; i < 3; i++) {
        animals[i]->speak();  // 根据实际对象类型调用对应方法
    }


    // ==================== 4. 多态的优势：扩展性强 ====================
    cout << "\n----- 4. 多态的优势 -----" << endl;
    cout << "如果新增一种动物，只需创建新类继承Animal，无需修改letSpeak函数" << endl;


    // ==================== 总结 ====================
    cout << "\n========== 总结 ==========" << endl;
    cout << "多态：同一个接口（基类指针），不同对象有不同行为" << endl;
    cout << "virtual：让基类指针调用派生类的方法" << endl;
    cout << "override：派生类显式声明重写基类方法" << endl;
    cout << "应用场景：统一接口处理不同类型的对象" << endl;

    return 0;
}
