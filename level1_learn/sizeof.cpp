# include<iostream>
using namespace std;
int main()
{
    int a = 10,*b = &a;
    cout << "sizeof(a): " << sizeof(a) << endl;
    cout << "sizeof(int): " << sizeof(int) << endl;
    cout << "sizeof(short): " << sizeof(short) << endl;
    cout << "sizeof(long): " << sizeof(long) << endl;
    cout << "sizeof(long long): " << sizeof(long long) << endl;
    cout << "sizeof(float): " << sizeof(float) << endl;
    cout << "sizeof(double): " << sizeof(double) << endl;
    cout << "sizeof(long double): " << sizeof(long double) << endl;
    /* 
    short < int <= long <= long long
    在 C++ 标准中，只规定 long 的范围 ≥ int 的范围，不规定具体大小。
    Windows 为了兼容 16 位代码（那时 int 是 2 字节，long 是 4 字节），保留了这个设计。
    */
    cout << "sizeof(1): " << sizeof(1) << endl;
    cout << "sizeof(10): " << sizeof(10) << endl;
    cout << "sizeof(10.0): " << sizeof(10.0) << endl;
    cout << "sizeof(10.0f): " << sizeof(10.0f) << endl;
    /*
    字面量默认类型规则：
    字面量	默认类型	说明
    10	    int	       整数默认 int
    10.0	double	   浮点默认 double
    10.0f	float	   加 f 后缀才是 float
    10L	    long	   加 L 后缀才是 long
    所以 sizeof(10.0) = sizeof(double) = 8。
    */
    cout << "sizeof(char): " << sizeof(char) << endl;
    cout << "sizeof('a'): " << sizeof('a') << endl;
    cout << "sizeof(true): " << sizeof(true) << endl;
    cout << "sizeof(false): " << sizeof(false) << endl;
    cout << "sizeof(nullptr): " << sizeof(nullptr) << endl;
    //nullptr 的类型是 std::nullptr_t，它是一个指针类型。在 64 位系统上，所有指针大小都是 8 字节。
    cout << "sizeof(&a): " << sizeof(&a) << endl;
    cout << "sizeof(*&a): " << sizeof(*&a) << endl;
    cout << "sizeof(&*b): " << sizeof(&*b) << endl;
    cout << "sizeof(b): " << sizeof(b) << endl;
    cout << "sizeof(*b): " << sizeof(*b) << endl;
    /*
    sizeof(&x) = 指针大小（地址）
    sizeof(*&x) = sizeof(x)（先取地址再解引用，互相抵消）
    sizeof(&*p) = sizeof(p)（先解引用再取地址，互相抵消）
    */
    return 0;
}