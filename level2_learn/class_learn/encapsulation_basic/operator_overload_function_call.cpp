#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

/*
 * ==========================================
 * 主题：函数调用运算符重载
 * ==========================================
 *
 * 函数调用运算符: ()
 * 重载后使对象像函数一样被调用，故称"仿函数"或"函数对象"
 *
 * 特点：
 * 1. 可以保存状态（普通函数做不到）
 * 2. 可以有多个调用运算符重载（参数不同）
 * 3. 匿名函数对象：创建一个临时对象立即调用
 */

class Add {
private:
    int base;  // 保存状态

public:
    // ==================== 1. 构造函数保存初始值 ====================
    Add(int n) : base(n) {}

    // ==================== 2. 重载函数调用运算符 ====================
    int operator()(int x, int y) {
        return base + x + y;
    }

    int operator()(int x) {
        return base + x;
    }
};


class Multiply {
public:
    int operator()(int x, int y) {
        return x * y;
    }
};


// ==================== 3. 函数对象的优势：保存状态 ====================
class Counter {
private:
    int count;
    int step;

public:
    Counter(int s = 1) : count(0), step(s) {}

    int operator()() {
        count += step;
        return count;
    }

    void reset() { count = 0; }
    int getCount() const { return count; }
};


// ==================== 4. 匿名函数对象的妙用 ====================
class Print {
public:
    // 重载operator()
    void operator()(int x) const {
        cout << x << " ";
    }

    void operator()(const string& s) const {
        cout << s << " ";
    }
};


class Filter {
private:
    int threshold;

public:
    Filter(int t) : threshold(t) {}

    // 只打印大于阈值的数
    void operator()(int x) const {
        if (x > threshold) {
            cout << x << " ";
        }
    }
};


int main() {
    cout << "========== 函数调用运算符重载 ==========" << endl;

    // ==================== 1. 基本使用 ====================
    cout << "\n----- 1. 基本使用 -----" << endl;

    Add add5(5);  // 创建函数对象，base=5
    cout << "add5(1, 2) = " << add5(1, 2) << endl;   // 5+1+2=8
    cout << "add5(10) = " << add5(10) << endl;      // 5+10=15

    Add add10(10);
    cout << "add10(1, 2) = " << add10(1, 2) << endl; // 10+1+2=13

    // ==================== 2. 函数对象 vs 普通函数 ====================
    cout << "\n----- 2. 函数对象保存状态 -----" << endl;

    Counter counter1(2);  // 步长为2
    Counter counter2(5);  // 步长为5

    cout << "counter1: ";
    for (int i = 0; i < 5; i++) {
        cout << counter1() << " ";  // 2, 4, 6, 8, 10
    }
    cout << endl;

    cout << "counter2: ";
    for (int i = 0; i < 5; i++) {
        cout << counter2() << " ";  // 5, 10, 15, 20, 25
    }
    cout << endl;

    // ==================== 3. STL中使用函数对象 ====================
    cout << "\n----- 3. STL算法中使用 -----" << endl;

    vector<int> nums = {1, 2, 3, 4, 5};

    // 使用Multiply函数对象
    Multiply mul;
    cout << "所有元素乘2: ";
    for (int n : nums) {
        cout << mul(n, 2) << " ";  // 2, 4, 6, 8, 10
    }
    cout << endl;

    // 使用Print打印
    Print print;
    cout << "打印所有元素: ";
    for_each(nums.begin(), nums.end(), print);
    cout << endl;

    // 使用Filter过滤
    cout << "过滤大于3的元素: ";
    for_each(nums.begin(), nums.end(), Filter(3));
    cout << endl;

    // ==================== 4. 匿名函数对象的妙用 ====================
    cout << "\n----- 4. 匿名函数对象 -----" << endl;

    // 创建一个临时的函数对象，立即调用
    cout << "匿名(10, 20) = " << Add(0)(10, 20) << endl;
    // 解释：Add(0)创建匿名Add对象，然后(10,20)调用operator()

    // 直接创建并调用
    cout << "乘积: " << Multiply()(3, 4) << endl;
    cout << "打印: "; Print()(999); cout << endl;

    // 在STL中常用匿名函数对象
    cout << "平方: ";
    for (int n : nums) {
        // [](int x){ return x*x; } 是C++11的lambda，这是函数对象方式
        cout << [&n]() -> int { return n * n; }() << " ";
    }
    cout << endl;

    // ==================== 总结 ====================
    cout << "\n----- 总结 -----" << endl;
    cout << "1. 函数调用运算符: 返回类型 operator()(参数列表) { }" << endl;
    cout << "2. 函数对象可以保存状态，普通函数做不到" << endl;
    cout << "3. 函数对象可以像函数一样被调用：obj(args)" << endl;
    cout << "4. 匿名函数对象：Type(args)(实际参数) 创建临时对象并调用" << endl;
    cout << "5. STL算法中经常使用函数对象作为谓词" << endl;

    return 0;
}
