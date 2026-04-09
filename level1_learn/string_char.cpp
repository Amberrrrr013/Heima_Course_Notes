# include <iostream>
# include <string>
# include <string.h>
int main(){
    using namespace std;
    char chartest[20] = "abcdefg";
    //char chartest[] = "abcdefg";为内存越界写入，可能导致安全隐患，需要保留足够空间
    std::string stringtest = "xyz";
    std::cout<<chartest<<endl;
    std::cout<<stringtest<<endl;
    stringtest+='.';
    //char chartest1 = 'h';无法实现，这个相当于指针！
    char chartest1[2] = "h";
    strcat(chartest,chartest1);
    cout<<chartest<<endl;
}
