# include<iostream>
using namespace std;

void log(const char *s);

static void print(char *s)
{
    cout << s << "\n";  
    log (s);
}
/**
 * Entry point for the program.
 *
 * This function prints out the size of an integer and then prints out a string
 * using the print function.
 */

int main()
{
    int a = 10;
    cout << "sizeof(a): " << sizeof(a) << "\n";
    char s[] = "hello";
    print(s);
    log(s);
    return 0;
}