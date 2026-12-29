#include "IntArray2.h"

using namespace std;

// DynIntArray2 ---------------------------

DynIntArray2::DynIntArray2(int W, int H) : IntArray2Base(W, H)
{
    for (int r = 0; r < H; ++r)
    {
        m_arr.push_back(vector<int>(W));
    }
}

DynIntArray2::DynIntArray2(DynIntArray2 && other) : IntArray2Base(other)
{
    m_arr.clear();
    m_arr.swap(other.m_arr); // steal the resource from other and assign it to this
}

DynIntArray2& DynIntArray2::operator=(DynIntArray2 && other)
{
    IntArray2Base::operator=(other); // assignment operator is NOT inherited
    m_arr = other.m_arr;
    return *this;
}

