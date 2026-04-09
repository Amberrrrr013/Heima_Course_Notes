#include <iostream>
using namespace std;

/*
 * ==========================================
 * 主题：智能指针运算符重载 (-> 和 *)
 * ==========================================
 *
 * 智能指针（如C++11的unique_ptr、shared_ptr）的原理：
 * - 重载 -> 运算符，让对象像指针一样访问成员
 * - 重载 * 运算符，让对象像指针一样解引用
 *
 * 应用场景：
 * - 实现自己的智能指针
 * - 实现代理类（Proxy）
 * - 延迟加载等设计模式
 */

class Resource {
private:
    string name;

public:
    Resource(const string& n) : name(n) {
        cout << "[Resource构造] " << name << endl;
    }

    ~Resource() {
        cout << "[Resource析构] " << name << endl;
    }

    void show() {
        cout << "Resource: " << name << endl;
    }

    void doSomething() {
        cout << name << " 正在做事..." << endl;
    }
};


// ==================== 1. 简单的智能指针类 ====================
template<typename T>
class SmartPtr {
private:
    T* ptr;  // 指向对象的指针

public:
    // ==================== 构造函数 ====================
    SmartPtr(T* p = nullptr) : ptr(p) {}

    // ==================== 析构函数：自动释放内存 ====================
    ~SmartPtr() {
        if (ptr) {
            delete ptr;
            ptr = nullptr;
        }
    }

    // ==================== 2. 重载解引用运算符 * ====================
    T& operator*() {
        return *ptr;
    }

    const T& operator*() const {
        return *ptr;
    }

    // ==================== 3. 重载箭头运算符 -> ====================
    // 关键：-> 必须返回指针类型，实际调用时编译器会自动解引用
    T* operator->() {
        return ptr;
    }

    const T* operator->() const {
        return ptr;
    }

    // 是否为空
    bool isNull() const { return ptr == nullptr; }
};


class Proxy {
private:
    Resource* resource;

public:
    Proxy(Resource* r = nullptr) : resource(r) {}

    // ==================== 4. Proxy代理类：重载->转发给resource ====================
    Resource* operator->() {
        return resource;
    }

    // 可以添加额外逻辑
    void beforeAccess() {
        cout << "[Proxy] 访问前检查..." << endl;
    }
};


class LazyInit {
private:
    Resource* resource;
    bool initialized;

public:
    LazyInit() : resource(nullptr), initialized(false) {}

    // ==================== 5. 延迟加载：第一次访问时才初始化 ====================
    Resource* operator->() {
        if (!initialized) {
            cout << "[LazyInit] 第一次访问，初始化Resource" << endl;
            resource = new Resource("延迟资源");
            initialized = true;
        }
        return resource;
    }

    ~LazyInit() {
        if (resource) {
            delete resource;
        }
    }
};


int main() {
    cout << "========== 智能指针运算符重载 ==========" << endl;

    // ==================== 1. SmartPtr基本使用 ====================
    cout << "\n----- 1. SmartPtr基本使用 -----" << endl;

    {
        SmartPtr<Resource> sp(new Resource("资源A"));

        // 使用 * 解引用
        cout << "通过*访问: ";
        (*sp).show();

        // 使用 -> 访问成员
        cout << "通过->访问: ";
        sp->show();

        cout << "SmartPtr是否为空: " << (sp.isNull() ? "是" : "否") << endl;
    }  // sp离开作用域，自动delete资源

    // ==================== 2. -> 运算符的调用细节 ====================
    cout << "\n----- 2. -> 运算符调用细节 -----" << endl;

    SmartPtr<Resource> sp2(new Resource("资源B"));
    sp2->doSomething();
    // 等价于: (sp2.operator->())->doSomething()
    // 返回 Resource*，然后调用 ->doSomething()

    // ==================== 3. Proxy代理类 ====================
    cout << "\n----- 3. Proxy代理类 -----" << endl;

    Proxy proxy(new Resource("代理资源"));
    proxy.beforeAccess();  // Proxy自己的方法
    proxy->show();        // 转发给Resource

    // ==================== 4. 延迟加载 ====================
    cout << "\n----- 4. 延迟加载 -----" << endl;

    LazyInit lazy;
    cout << "创建LazyInit对象（未初始化）" << endl;

    cout << "第一次访问:" << endl;
    lazy->show();  // 此时才初始化

    cout << "第二次访问:" << endl;
    lazy->show();  // 已初始化，不再创建

    // ==================== 5. 注意事项 ====================
    cout << "\n----- 5. 注意事项 -----" << endl;
    cout << "- -> 必须返回指针类型（或另一个重载->的对象）" << endl;
    cout << "- * 用于解引用访问对象本身" << endl;
    cout << "- 重载->可以实现访问控制、延迟加载等高级功能" << endl;


    // ==================== 总结 ====================
    cout << "\n----- 总结 -----" << endl;
    cout << "1. T& operator*() - 重载解引用，像*ptr一样使用" << endl;
    cout << "2. T* operator->() - 重载箭头，像ptr->member一样使用" << endl;
    cout << "3. 智能指针利用这两个运算符实现指针行为" << endl;
    cout << "4. -> 可以返回另一个代理对象，实现链式转发" << endl;
    cout << "5. 可以添加额外逻辑（访问控制、延迟加载等）" << endl;

    return 0;
}
