#include<iostream>
using namespace std;
void swap1(int x, int y){
    swap(x,y);
    cout<<"after swap1, in the function the x & y is:"<<endl;
    cout<<"x="<<x<<",y="<<y<<endl;
}
void swap2(int* x, int* y){
    swap(*x,*y);//注意要带*解引用，不然交换的是地址，是swap2里的局部指针，不影响main
    cout<<"after swap2, in the function the x & y is:"<<endl;
    cout<<"x="<<*x<<",y="<<*y<<endl;
}
int main(){
    int x=10;
    int y=20;
    cout<<"before swap1/swap2, x & y is:"<<endl;
    cout<<"x="<<x<<",y="<<y<<endl;
    swap1(x,y);
    cout<<"after swap1, in the main() the x & y is:"<<endl;
    cout<<"x="<<x<<",y="<<y<<endl;
    swap2(&x,&y);
    cout<<"after swap2, in the main() the x & y is:"<<endl;
    cout<<"x="<<x<<",y="<<y<<endl;
}