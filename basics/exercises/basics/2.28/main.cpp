#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

// main\0 text1.txt\0 text2.txt\0 \0

// 2D Jagged array:
// main\0 <------------ argv[0]: char [5]
// text1.txt\0 <------- argv[1]: char [11]
// text2.txt\0 <------- argv[2]: char [11]
// \0          <------- argv[3]: NULL

int main(int argc, char* argv[])
{
    using C = char*;
    C * p = argv;
    ++p;
    while (*p)
    {
        ifstream ifs(*p);
        cout << ifs.rdbuf() << endl;
        ifs.close();
        ++p;
    }
    return 0;
}