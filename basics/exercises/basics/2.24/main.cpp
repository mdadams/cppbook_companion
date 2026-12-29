#include <iostream>
#include <cstring>
#include <cmath>

using namespace std;

// C style:
long str_to_int1(char * ps)
{
    int S = strlen(ps) - 1;
    long number = 0;
    while (*ps)
    {
        number += (long(*ps++) - 48)*pow(10, S--);
    }
    return number;
}

// C++ (STL) style:
long str_to_int2(string s)
{
    int S = 0;
    long number = 0;
    for (auto it = s.rbegin(); it != s.rend(); ++it)
    {
        number += (long(*it)-48)*pow(10, S++);
    }
    return number;
}

int main(int argc, char * argv [])
{
    if (argc < 2)
    {
        cout << "Please provide number for testing" << endl;
        return -1;
    } 
    
    cout << str_to_int1(argv[1]) << endl;
    cout << str_to_int2(argv[1]) << endl;

    // Test against C atoi:
    cout << atoi(argv[1]) << endl;

    return 0;
}