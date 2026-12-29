#include <iostream>

using namespace std;

void fun1 (char * p, int & v)
{
    // i
}

using FP1 = void (*)(char * p, int & v); // typedef void (*FP1)(char * p, int & v);  // ii

void fun2 (FP1 fp1)
{
    // iii
    int i = 0;
    char carr [12] = "Hello World"; // hidden terminating 0 !
    fp1(carr, i);
}

using FP2 = void (*)(FP1);

FP2 fun3 ()
{
    // iV
    return fun2;
}

int main()
{
    return 0;
}