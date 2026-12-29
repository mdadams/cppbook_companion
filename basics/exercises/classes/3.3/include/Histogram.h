#ifndef HHISTOGRAM
#define HHISTOGRAM

#include <vector>
#include <list>
#include <iomanip>
#include <iostream>
#include <limits>
#include <cstring>

template<typename T>
class Histogram
{
    struct RangeList : public std::list<T>
    {
        RangeList(T maxVal) : m_maxVal(maxVal) {}
        friend std::ostream& operator << (std::ostream & os, const RangeList& rl)
        {
            using namespace std;
            if (rl.m_maxVal < numeric_limits<T>::max())
                os << left << setw(15) << rl.m_maxVal;
            else
                os << left << setw(15) << "Below MAX";
                
            return os;
        }
        T m_maxVal;
    };

public:
    Histogram() = delete;
    Histogram(std::initializer_list<T> && buckets)
    {
        using namespace std;
        cout << "Arguments c-tor" << endl;
        m_buckets.reserve(buckets.size()+1);
        for (auto && bucket : buckets)
            m_buckets.push_back(RangeList(bucket));
        m_buckets.push_back(RangeList(std::numeric_limits<T>::max()));
    }
    // copy c-tor
    Histogram(const Histogram & other) : m_buckets(other.m_buckets)
    {
        std::cout << "Copy c-tor" << std::endl;
    }
    // copy assignment
    Histogram& operator=(const Histogram & other)
    {
        std::cout << "Copy assignment" << std::endl;
        m_buckets = other.m_buckets;
        return *this;
    }
    // move c-tor:
    Histogram(Histogram && other) : m_buckets(move(other.m_buckets))
    {
        std::cout << "Move c-tor" << std::endl;
    }
    // move assignment:
    Histogram& operator=(Histogram && other)
    {
        std::cout << "Move assignment" << std::endl;
        m_buckets = move(other.m_buckets);
        return *this;
    }

    void clear()
    {
        m_buckets.clear();
    }

    void update(const T& val)
    {
        for (auto && bucket : m_buckets)
        {
            if (val < bucket.m_maxVal)
            {
                bucket.push_back(val);
                return;
            }
        }
        m_buckets.back().push_back(val);
    }

    void display()
    {
        using namespace std;
        for (auto && bucket : m_buckets)
        {
            cout << bucket;
            for (auto && val : bucket) cout << '|';
            cout << endl;
        }
    }

    const std::vector<RangeList> & getBuckets()
    {
        return m_buckets;
    }

private:
    std::vector<RangeList> m_buckets;
};

const std::string maxString = "zzzzzzzzz";

// (Explicit) Template specialization for char elements:
template<>
class Histogram<const char *>
{
    struct RangeList : public std::list<const char*>
    {
        
        RangeList(const char * maxVal) : m_maxVal(maxVal) {}
        friend std::ostream& operator << (std::ostream & os, const RangeList& rl)
        {
            using namespace std;
            if (strcmp(rl.m_maxVal, maxString.c_str()) < 0)
                os << left << setw(15) << rl.m_maxVal;
            else
                os << left << setw(15) << "Below MAX";
                
            return os;
        }
        const char * m_maxVal;
    };

public:
    Histogram(std::initializer_list<const char *> && buckets)
    {
        using namespace std;
        cout << "Arguments c-tor" << endl;
        m_buckets.reserve(buckets.size());
        for (auto && bucket : buckets)
            m_buckets.push_back(RangeList(bucket));
        m_buckets.push_back(RangeList(maxString.c_str()));
    }
    void clear()
    {
        m_buckets.clear();
    }
    void update(const char * val)
    {
        for (auto && bucket : m_buckets)
        {
            if (strcmp(val, bucket.m_maxVal) < 0)
            {
                bucket.push_back(val);
                return;
            }
        }
        m_buckets.back().push_back(val);
    }
    void display()
    {
        using namespace std;
        for (auto && bucket : m_buckets)
        {
            cout << bucket;
            for (auto && val : bucket) cout << '|';
            cout << endl;
        }
    }

private:
    std::vector<RangeList> m_buckets;
};

#endif

// Below 0..............||
// Below 3.14..............|
// Below 20..............||
// Below 42.42..............|
// Below MAX..............|
