#include "IntArray2.h"
#include <iostream>

using namespace std;

int main()
{
    DynIntArray2 dynarr(2,3);

    cout << dynarr.getSize() << endl;
    dynarr.init({1,2,3,4,5,6});
    cout << dynarr.getSumAll() << endl;

    StatIntArray2<2,3> statarr;
    cout << statarr.getSize() << endl;
    statarr.init({1,2,3,4,5,6});
    cout << statarr.getSumAll() << endl;


    return 0;
}

// Compilation: g++ main.cpp IntArray2.cpp -Iinclude -o main