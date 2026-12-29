#include <fstream>
#include "functors.h"

using namespace std;


// comparator for set:
struct DataComparator
{
    bool operator () (const Data & d1, const Data & d2) const
    {
        return d1.d < d2.d;
    }
};

using DataSet = set<Data, DataComparator>;

// processor for set:
template<typename F>
auto process(const DataSet & dataset, F f)
{
    for (auto && el : dataset)
    {
        f(el);
    }
        
    return f.result;    
}

int main(int argc, char * argv [])
{
    DataSet dataset;
    ifstream ifs("./data.txt");

    string token;
    float value;
    while (ifs >> token)
    {
        ifs >> value;
        dataset.insert({value, token});
    }

    //process(datamap, [](const Data & d){ cout << "Name: " << d.s << "   Value: " << d.d << endl;});
    process(dataset, DataPrinter());
    auto res2 = process(dataset, UniqueStrCounter());
    cout << "Number of unique strings: " << res2 << endl;
    auto res3 = process(dataset, MaxData());
    cout << "Max value: " << res3 << endl;

    return 0;
}