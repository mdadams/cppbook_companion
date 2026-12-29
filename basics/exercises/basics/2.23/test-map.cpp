#include <fstream>
#include <map>
#include "functors.h"

using namespace std;

using DataMap = map<double, string>;

// processor for map:
template<typename F>
auto process(const DataMap & datamap, F f)
{
    for (auto && el : datamap)
    {
        Data d {el.first, el.second};
        f(d);
    }
        
    return f.result;    
}

int main(int argc, char * argv [])
{
    DataMap datamap;
    ifstream ifs("./data.txt");

    string token;
    float value;
    while (ifs >> token)
    {
        ifs >> value;
        datamap[value] = token;
    }

    // Strategy design pattern:
    process(datamap, DataPrinter());
    auto res2 = process(datamap, UniqueStrCounter());
    cout << "Number of unique strings: " << res2 << endl;
    auto res3 = process(datamap, MaxData());
    cout << "Max value: " << res3 << endl;

    return 0;
}