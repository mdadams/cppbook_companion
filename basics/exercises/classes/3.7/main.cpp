#include "Stack.h"
#include <vector>
#include <iostream>

using namespace std;

int main()
{
    using IntStack = Stack<vector<int>>;
    IntStack s;
    s.push(10);
    s.push(20);
    s.push(30);

    cout << "Size:" << s.size() << endl;
    cout << "Top:" << s.top() << endl;
    s.pop();
    cout << "Size:" << s.size() << endl;
    cout << "Top:" << s.top() << endl;

    auto it = s.begin(); // alternatively: IntStack::Iterator it = s.begin();

    while (it != s.end())
    {
        cout << *it++ << endl;
    }

    return 0;
}