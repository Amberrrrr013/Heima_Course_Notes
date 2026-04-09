#include<iostream>
#include<string>
using namespace std;

struct Student {
    string name;
    int age;
    int score;
};

struct Teacher {
    string name;
    int age;
    Student students[50];
    int studentCount;
};

int main() {
    // 方法 1：逐个赋值
    Student s1 = {"小明", 18, 85};
    Student s2 = {"小红", 19, 92};
    Student s3 = {"小刚", 18, 78};

    Teacher t1;
    t1.name = "张老师";
    t1.age = 35;
    t1.students[0] = s1;
    t1.students[1] = s2;
    t1.students[2] = s3;
    t1.studentCount = 3;

    // 方法 2：直接初始化（ C++11 ）
    Teacher t2 = {
        "李老师",
        40,
        {
            {"小红", 19, 92},
            {"小华", 18, 88}
        },
        2  // studentCount
    };

    // 打印 t1
    cout << "=== " << t1.name << " ===" << endl;
    cout << "age: " << t1.age << endl;
    for (int i = 0; i < t1.studentCount; i++) {
        cout << "  student: " << t1.students[i].name
             << ", age: " << t1.students[i].age
             << ", score: " << t1.students[i].score << endl;
    }

    // 打印 t2
    cout << "\n=== " << t2.name << " ===" << endl;
    cout << "age: " << t2.age << endl;
    for (int i = 0; i < t2.studentCount; i++) {
        cout << "  student: " << t2.students[i].name
             << ", age: " << t2.students[i].age
             << ", score: " << t2.students[i].score << endl;
    }
}