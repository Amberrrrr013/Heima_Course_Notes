#include<iostream>
using namespace std;
int main(){
    int a=10,b=10,c=20;
    cout<<"int a=10,b=10"<<endl;

    // rule：*修饰左边的内容

    const int* p1=&a;//只是说"不能通过p1修改"，但a本身不是const！
    //*p1=100; //这个不允许！因为不能通过p1修改！有const修饰int
    p1=&b;//这个行为允许！因为p1的指向并没有被const限制！
    cout<<"const int* p1=&a, p1=&b"<<endl;
    cout<<"p1:"<<p1<<"\ta:"<<a<<"\tb:"<<b<<endl;
    p1=&c;//这个同上！
    cout<<"p1=&c"<<endl;
    cout<<"p1:"<<p1<<"\ta:"<<a<<"\tb:"<<b<<"\tc:"<<c<<endl;

    int* const p2=&a;
    *p2=20;//这个行为允许！因为只要p2还是指向a就行，改内容不要紧
    //p2 = &b;p2不能指向别的地址！
    cout<<"int* const p2=&a,*p2=20"<<endl;
    cout<<"p2:"<<p2<<"\ta:"<<a<<"\tb:"<<b<<endl;

    const int* const p3=&a;
    //这个就彻底不能动了，因为const不仅修饰了int而且修饰了p的地址指向
    // *p3 = 30;不行        
    // p3 = &b;不行                 
    cout<<"const int* const p3=&a"<<endl;
    cout<<"p3:"<<p3<<"\ta:"<<a<<"\tb:"<<b<<endl;

}