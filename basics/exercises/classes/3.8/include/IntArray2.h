#include <vector>
#include <initializer_list>
#include <iostream>

// CRTP to reuse code for inherited types
template<typename Inherited>
class IntArray2Base
{
public:
    IntArray2Base(int W, int H) : m_W(W), m_H(H) {}
    IntArray2Base(const IntArray2Base & other) = default;
    IntArray2Base& operator=(const IntArray2Base & other) = default;
    // eventually no need to force zero out the other's members
    // since the role of the move c-tor is stealing resources but not necessarily setting
    // resources of other to zero (at least not specified by standard), so we remain with simple copy:
    IntArray2Base(IntArray2Base && other) = default;
    IntArray2Base& operator=(IntArray2Base && other) = default;

    virtual ~IntArray2Base() {}

    int getWidth()
    {
        return m_W;
    }

    int getHeight()
    {
        return m_H;
    }

    int getSize()
    {
        return m_W*m_H;
    }

    void init(std::initializer_list<int> values)
    {
        using namespace std;
        if (values.size() != getSize())
        {
            cout << "Size of initialize list must be equal to the size of the container!" << endl;
            return;
        }
        auto it = values.begin();
        for (int r = 0; r < m_H; ++r)
        {
            for (int c = 0; c < m_W; ++c, ++it)
                static_cast<Inherited*>(this)->m_arr[c][r] = *it;
        }
    }
    
    int getSumAll()
    {
        int sum = 0;
        for (int r = 0; r < this->m_H; ++r)
        {
            for (int c = 0; c < this->m_W; ++c)
                sum += static_cast<Inherited*>(this)->m_arr[c][r];
        }
        return sum;
    }

protected:
    int m_W{0};
    int m_H{0};
};


class DynIntArray2 : public IntArray2Base<DynIntArray2>
{
    friend class IntArray2Base<DynIntArray2>; // to access m_arr
public:
    DynIntArray2() = default; // i.e. W and H remain 0
    DynIntArray2(int W, int H);
    DynIntArray2(const DynIntArray2& other) = default; // will call the default copy c-tor of base class
    DynIntArray2& operator=(const DynIntArray2& other) = default; // will call the default copy operator of base class
    DynIntArray2(DynIntArray2 && other); // will NOT call the default move c-tor of base class
    DynIntArray2& operator=(DynIntArray2 && other); // will NOT call the default move c-tor of base class
private:
    std::vector<std::vector<int>> m_arr;
};


// caveat: cannot be StatIntArray2<0,0>
template<int TW, int TH>
class StatIntArray2 : public IntArray2Base<StatIntArray2<TW, TH>>
{
    friend class IntArray2Base<StatIntArray2<TW, TH>>; // to access m_arr
public:
    StatIntArray2() : IntArray2Base<StatIntArray2<TW, TH>>(TW, TH) {}
    StatIntArray2(const StatIntArray2& other) = default;
    StatIntArray2 & operator=(const StatIntArray2& other) = default;
    // with static array move copy and assignment lose their sense:
    // by its nature StatIntArray2 does not have any dynamic resources that can be easily (effectively) stolen:
    // since the bytes that make up m_arr are part of the objects layout (size)
    // so copy will copy member-wise which for m_arr (aggregate type) would mean per-byte copy
    // and the move will not be able to just swap the pointers (since m_arr is NOT a pointer but array)
    StatIntArray2(StatIntArray2 && other) = default;
    StatIntArray2 & operator=(StatIntArray2 && other) = default;

protected:
    int (*m_row)[TH];
    int m_arr[TW][TH];
};