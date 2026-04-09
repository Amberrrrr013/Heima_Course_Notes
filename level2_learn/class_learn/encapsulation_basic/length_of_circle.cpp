#include<iostream>
using namespace std;

const double PI=3.1415926;

class circle{
public:
    double radius;
    double calculate_length(){
        return 2*PI*radius;
    }
};

int main(){
    circle circle1;
    circle1.radius=10;
    cout<<"length of this circle is:"<<circle1.calculate_length();
}