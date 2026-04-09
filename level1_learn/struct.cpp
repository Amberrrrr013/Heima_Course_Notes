#include<iostream>
#include<string>
using namespace std;
struct Stu{
    string name;
    int age;
    int score;
}student3;
int main(){
    struct Stu student1;
    student1.name="肖水根";
    student1.age=18;
    student1.score=100;

    struct Stu student2{"肖大众",18, 99};

    cout<<"student1:"<<endl;
    cout<<"name:"<<student1.name<<"\tage:"
    <<student1.age<<"\tscore:"<<student1.score<<endl;
    cout<<"student2:"<<endl;
    cout<<"name:"<<student2.name<<"\tage:"
    <<student2.age<<"\tscore:"<<student2.score<<endl;
}