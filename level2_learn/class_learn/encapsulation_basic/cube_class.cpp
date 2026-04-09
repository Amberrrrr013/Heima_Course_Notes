#include<iostream>
using namespace std;

class cube{
public:    
    int volume(){
        return length*width*high;
    }
    void set(int l,int w,int h){
        length=l;
        width=w;
        high=h;
    }
private:
    int length,width,high;
};

bool compare_cube(cube cube1, cube cube2){
    return cube1.volume()==cube2.volume();
}

int main(){
    cube c1,c2;
    c1.set(1,2,3);
    c2.set(3,2,1);
    cout<<compare_cube(c1,c2);
}