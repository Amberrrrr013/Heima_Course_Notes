#include<vector>
#include<iostream>
using namespace std;

struct Student {
    string name;
    int age;
    int score;
};

struct Teacher {
    string name;
    int age;
    vector<Student> students;  // 不限制数量
};

int main() {
    Teacher t1;
    t1.name = "王老师";
    
    t1.students.push_back({"小红", 19, 92});
    t1.students.push_back({"小华", 18, 88});
    t1.students.push_back({"小明", 18, 85});
    
    // 遍历
    for (auto& s : t1.students) {
        cout << s.name << endl;
    }
}