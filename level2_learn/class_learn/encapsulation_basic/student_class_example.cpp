#include<iostream>
#include<string>
using namespace std;
class student_example{
public:
    string name;
    int number;
    void set_name(){
        cout<<"please set name:"<<endl;
        cin>>name;
    }
    void set_number(){
        cout<<"please set number:"<<endl;
        cin>>number; 
    }
    void show_info(){
        cout<<"student"<<number<<":"<<name<<endl;
    }
};