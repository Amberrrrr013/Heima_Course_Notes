#include <iostream>
#include <cmath>
#include <string>
using namespace std;

/*
 * ==========================================
 * 主题：纯虚函数和抽象类
 * ==========================================
 *
 * 纯虚函数：没有实现的虚函数，要求派生类必须重写
 * 语法：virtual 返回类型 函数名(参数) = 0;
 *
 * 抽象类：包含纯虚函数的类，不能实例化对象
 * 作用：定义接口规范，强制派生类实现特定功能
 */

// ==================== 1. 抽象类示例 ====================
class Shape {
public:
    // 纯虚函数：没有实现，要求派生类必须重写
    virtual double getArea() = 0;
    virtual double getPerimeter() = 0;

    // 普通虚函数：可以有默认实现
    virtual void show() {
        cout << "[Shape] 显示形状信息" << endl;
    }

    // 普通成员函数
    void setColor(string c) {
        color = c;
    }

    string getColor() {
        return color;
    }

protected:
    string color = "白色";
};


// ==================== 2. 具体类实现 ====================
class Rectangle : public Shape {
public:
    Rectangle(double w, double h) : width(w), height(h) {}

    // 必须重写纯虚函数，否则 Rectangle 也是抽象类
    double getArea() override {
        return width * height;
    }

    double getPerimeter() override {
        return 2 * (width + height);
    }

    void show() override {
        cout << "[Rectangle] 宽=" << width << ", 高=" << height
             << ", 颜色=" << color << endl;
    }

private:
    double width;
    double height;
};


class Circle : public Shape {
public:
    Circle(double r) : radius(r) {}

    double getArea() override {
        return 3.14159 * radius * radius;
    }

    double getPerimeter() override {
        return 2 * 3.14159 * radius;
    }

    void show() override {
        cout << "[Circle] 半径=" << radius << ", 颜色=" << color << endl;
    }

private:
    double radius;
};


class Triangle : public Shape {
public:
    Triangle(double a, double b, double c) : sideA(a), sideB(b), sideC(c) {}

    double getArea() override {
        // 海伦公式
        double s = (sideA + sideB + sideC) / 2;
        return sqrt(s * (s - sideA) * (s - sideB) * (s - sideC));
    }

    double getPerimeter() override {
        return sideA + sideB + sideC;
    }

    void show() override {
        cout << "[Triangle] 三边=" << sideA << "," << sideB << "," << sideC
             << ", 颜色=" << color << endl;
    }

private:
    double sideA, sideB, sideC;
};


/*
 * ==========================================
 * 抽象类的特点：
 * 1. 不能实例化对象：Shape s; // 错误！
 * 2. 可以定义指针和引用：Shape* p; // 正确
 * 3. 派生类必须重写所有纯虚函数，否则也成为抽象类
 * 4. 可以包含普通成员变量和函数
 * 5. 可以包含普通虚函数（有默认实现）
 */


// ==================== 3. 接口设计示例 ====================
class Drawable {
public:
    // 接口：只包含纯虚函数
    virtual void draw() = 0;
    virtual void erase() = 0;
    virtual ~Drawable() {}
};

class Text : public Drawable {
public:
    Text(string t) : text(t) {}

    void draw() override {
        cout << "[Text] 绘制文本: " << text << endl;
    }

    void erase() override {
        cout << "[Text] 擦除文本" << endl;
    }

private:
    string text;
};

class Image : public Drawable {
public:
    Image(string f) : filename(f) {}

    void draw() override {
        cout << "[Image] 绘制图片: " << filename << endl;
    }

    void erase() override {
        cout << "[Image] 擦除图片" << endl;
    }

private:
    string filename;
};


// 统一绘制接口
void render(Drawable* obj) {
    obj->draw();
}


int main() {
    cout << "========== 纯虚函数和抽象类 ==========" << endl;

    // ==================== 1. 抽象类不能实例化 ====================
    cout << "\n----- 1. 抽象类不能实例化 -----" << endl;
    // Shape s;  // 错误！不能创建抽象类对象

    // 但可以创建派生类对象
    Rectangle rect(5, 3);
    rect.show();

    // ==================== 2. 通过基类指针操作 ====================
    cout << "\n----- 2. 基类指针操作派生类 -----" << endl;
    Shape* shapes[] = {&rect, new Circle(2), new Triangle(3, 4, 5)};
    int size = sizeof(shapes) / sizeof(shapes[0]);

    for (int i = 0; i < size; i++) {
        shapes[i]->show();
        cout << "  面积: " << shapes[i]->getArea() << endl;
        cout << "  周长: " << shapes[i]->getPerimeter() << endl;
    }

    // ==================== 3. 接口示例 ====================
    cout << "\n----- 3. 接口设计示例 -----" << endl;
    Drawable* items[] = {new Text("Hello"), new Image("photo.png")};

    for (int i = 0; i < 2; i++) {
        render(items[i]);
    }

    // ==================== 4. 抽象类作为参数 ====================
    cout << "\n----- 4. 抽象类作为函数参数 -----" << endl;
    void printShapeInfo(Shape& s);
    printShapeInfo(rect);

    cout << "\n========== 总结 ==========" << endl;
    cout << "纯虚函数：virtual void func() = 0; （没有实现）" << endl;
    cout << "抽象类：包含纯虚函数的类，不能实例化对象" << endl;
    cout << "派生类必须重写所有纯虚函数，否则也成为抽象类" << endl;
    cout << "应用场景：定义接口规范，强制派生类实现特定功能" << endl;
    cout << "接口类：仅包含纯虚函数的抽象类（接口设计）" << endl;
}


void printShapeInfo(Shape& s) {
    s.show();
    cout << "  面积: " << s.getArea() << endl;
}
