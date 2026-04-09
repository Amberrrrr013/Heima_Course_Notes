#include <iostream>
#include <cmath>
using namespace std;

class Point {
public:
    void set(double x, double y) {
        this->x = x;
        this->y = y;
    }
    double getX() { return x; }
    double getY() { return y; }
private:
    double x, y;
};

class Circle {
public:
    void set(double centerX, double centerY, double r) {
        center.set(centerX, centerY);
        radius = r;
    }
    Point getCenter() { return center; }
    double getRadius() { return radius; }

    // 计算点到圆心的距离
    double distanceToCenter(Point p) {
        double dx = p.getX() - center.getX();
        double dy = p.getY() - center.getY();
        return sqrt(dx * dx + dy * dy);
    }

    // 判断点和圆的位置关系
    // 返回值: 0=圆上, 1=圆内, -1=圆外
    int pointRelation(Point p) {
        double dist = distanceToCenter(p);
        if (abs(dist - radius) < 1e-9)  // 圆上
            return 0;
        else if (dist < radius)          // 圆内
            return 1;
        else                             // 圆外
            return -1;
    }

private:
    Point center;     // 圆心
    double radius;    // 半径
};

// 比较两个圆是否相同（半径相同）
bool compare_circle(Circle c1, Circle c2) {
    return c1.getRadius() == c2.getRadius();
}

int main() {
    Circle c1, c2;
    Point p1, p2, p3;

    // 设置圆1: 圆心(0,0), 半径5
    c1.set(0, 0, 5);

    // 设置圆2: 圆心(0,0), 半径5
    c2.set(0, 0, 5);

    // 设置三个点
    p1.set(4, 3);    // 在圆上 (距离=5)
    p2.set(2, 2);    // 在圆内 (距离≈2.83<5)
    p3.set(6, 0);    // 在圆外 (距离=6>5)

    // 比较两个圆
    cout << "两圆相等: " << compare_circle(c1, c2) << endl;

    // 判断各点和圆的位置关系
    cout << "点(3,0) 位置: " << c1.pointRelation(p1) << endl; // 0=圆上
    cout << "点(2,2) 位置: " << c1.pointRelation(p2) << endl; // 1=圆内
    cout << "点(6,0) 位置: " << c1.pointRelation(p3) << endl; // -1=圆外

    return 0;
}
