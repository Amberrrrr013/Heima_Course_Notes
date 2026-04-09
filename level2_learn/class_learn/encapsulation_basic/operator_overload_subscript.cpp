#include <iostream>
#include <vector>
#include <stdexcept>
using namespace std;

/*
 * ==========================================
 * 主题：下标运算符重载 []
 * ==========================================
 *
 * 下标运算符 [] 常用于：
 * - 访问数组元素
 * - STL容器（vector、string等）的元素访问
 * - 实现类似数组的类
 *
 * 要点：
 * 1. 返回引用（以便修改元素）
 * 2. const版本用于只读访问
 * 3. 可以实现下标越界检查
 */

class IntArray {
private:
    vector<int> data;
    int size;

public:
    // ==================== 构造函数 ====================
    IntArray(int s) : size(s) {
        data.resize(s);
    }

    // ==================== 1. 普通下标运算符重载 ====================
    int& operator[](int index) {
        if (index < 0 || index >= size) {
            throw out_of_range("下标越界: " + to_string(index));
        }
        return data[index];
    }

    // ==================== 2. const版本（只读访问）====================
    const int& operator[](int index) const {
        if (index < 0 || index >= size) {
            throw out_of_range("下标越界: " + to_string(index));
        }
        return data[index];
    }

    int getSize() const { return size; }
};


class String {
private:
    vector<char> chars;

public:
    String(const char* s = "") {
        while (*s) {
            chars.push_back(*s);
            s++;
        }
        chars.push_back('\0');
    }

    // ==================== 3. 像string一样的下标访问 ====================
    char& operator[](int index) {
        if (index < 0 || index >= (int)chars.size()) {
            throw out_of_range("String下标越界");
        }
        return chars[index];
    }

    const char& operator[](int index) const {
        if (index < 0 || index >= (int)chars.size()) {
            throw out_of_range("String下标越界");
        }
        return chars[index];
    }

    // C风格字符串
    const char* c_str() const {
        return chars.data();
    }
};


class Matrix {
private:
    vector<vector<double>> data;
    int rows, cols;

public:
    // ==================== 4. 二维矩阵的下标访问 ====================
    Matrix(int r, int c) : rows(r), cols(c) {
        data.resize(rows);
        for (int i = 0; i < rows; i++) {
            data[i].resize(cols);
        }
    }

    // 只支持只读访问，返回一维数组的引用
    const vector<double>& operator[](int row) const {
        if (row < 0 || row >= rows) {
            throw out_of_range("Matrix行下标越界");
        }
        return data[row];
    }

    vector<double>& operator[](int row) {
        if (row < 0 || row >= rows) {
            throw out_of_range("Matrix行下标越界");
        }
        return data[row];
    }

    int getRows() const { return rows; }
    int getCols() const { return cols; }
};


int main() {
    cout << "========== 下标运算符重载 ==========" << endl;

    // ==================== 1. 基本的IntArray ====================
    cout << "\n----- 1. IntArray -----" << endl;

    IntArray arr(5);
    for (int i = 0; i < 5; i++) {
        arr[i] = i * 10;  // 使用[]赋值
    }

    cout << "arr: ";
    for (int i = 0; i < 5; i++) {
        cout << arr[i] << " ";  // 使用[]读取
    }
    cout << endl;

    arr[2] = 999;
    cout << "修改后 arr[2] = " << arr[2] << endl;

    // ==================== 2. const版本 ====================
    cout << "\n----- 2. const版本 -----" << endl;

    const IntArray constArr = arr;  // const对象
    cout << "constArr[0] = " << constArr[0] << endl;  // 调用const版本

    // constArr[0] = 100;  // 错误！const版本返回const引用

    // ==================== 3. String示例 ====================
    cout << "\n----- 3. String示例 -----" << endl;

    String s("Hello");
    cout << "s = " << s.c_str() << endl;
    cout << "s[0] = " << s[0] << endl;
    s[0] = 'h';  // 修改
    cout << "修改后 s = " << s.c_str() << endl;

    // ==================== 4. 二维矩阵 ====================
    cout << "\n----- 4. 二维矩阵 -----" << endl;

    Matrix m(3, 3);

    // 初始化矩阵
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            m[i][j] = i * 3 + j + 1;  // m[i][j] = i*3+j+1
        }
    }

    // 打印矩阵
    cout << "矩阵:" << endl;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << m[i][j] << "\t";
        }
        cout << endl;
    }

    // ==================== 5. 下标越界检查 ====================
    cout << "\n----- 5. 下标越界检查 -----" << endl;
    try {
        cout << "arr[10] = " << arr[10] << endl;  // 越界，抛出异常
    } catch (const out_of_range& e) {
        cout << "捕获异常: " << e.what() << endl;
    }


    // ==================== 总结 ====================
    cout << "\n----- 总结 -----" << endl;
    cout << "1. 返回引用: int& operator[](int index)" << endl;
    cout << "2. const版本: const int& operator[](int index) const" << endl;
    cout << "3. 建议实现越界检查，防止访问无效内存" << endl;
    cout << "4. 可以返回其他类型，如vector等" << endl;
    cout << "5. 下标运算符使类像数组一样使用" << endl;

    return 0;
}
