#include <iostream>
#include <set>
#include <string>
#include <limits>

// Intoduce the Data type:
struct Data 
{
    double d;
    std::string s;
};

// Functors:
template<typename T>
struct BaseProcessor
{
    BaseProcessor(T _result) : result(_result) {}
    virtual void operator() (const Data & d)
    {
    }
    T result;
};

struct UniqueStrCounter : BaseProcessor<int>
{
    UniqueStrCounter() : BaseProcessor(0) {}
    void operator()(const Data & d) override
    {
        uniqueStrings.insert(d.s);
        result = uniqueStrings.size();
    }
    std::set<std::string> uniqueStrings;
};

struct DataPrinter : BaseProcessor<std::string>
{
    DataPrinter() : BaseProcessor("No result") {}
    void operator()(const Data & d) override
    {
        using namespace std;
        cout << "Name: " << d.s << "   Value: " << d.d << endl;
    }
};

struct MaxData : BaseProcessor<double>
{
    MaxData() : BaseProcessor(std::numeric_limits<double>().min()) {}
    void operator()(const Data & d) override
    {
        if (d.d > result)
            result = d.d;
    }
};