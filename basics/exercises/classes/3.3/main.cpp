#include "Histogram.h"
#include <ctime>

using namespace std;

struct FloatValue
{
    FloatValue() {}
    FloatValue(float _val) : val(_val) {}
    // operator float()
    // {
    //     return val;
    // }
    friend ostream& operator << (ostream & os, const FloatValue & v)
    {
        os << v.val;
        return os;
    }
    typedef float Type;

    float val;    
};

namespace std {
    template<>
    class numeric_limits<FloatValue> {
    public:
        static FloatValue max() { return numeric_limits<FloatValue::Type>::max(); }
        static FloatValue min() { return numeric_limits<FloatValue::Type>::min(); }
    };
}

int main()
{
    time_t t = time(nullptr);
    srand(t);
    Histogram<double> hs({0.0, 3.14, 20.0, 42.42}); // Arguments c-tor
    for (int i = 0; i < 32; ++i)
    hs.update(double(rand())/RAND_MAX*100);

    hs.display();
    cout << "-----------" << endl;

    // copy c-tor test
    Histogram hs2 = hs; // Copy c-tor
    hs2.display();
    cout << "-----------" << endl;

    // move c-tor
    Histogram hs3(move(hs)); // Move c-tor
    hs3.display();
    cout << "-----------" << endl;

    hs.display();
    cout << "-----------" << endl;

    // copy assignment:
    hs = hs3;  // Copy assignment
    hs.display();
    cout << "-----------" << endl;

    // move assignment:
    hs = move(hs3);
    hs.display();
    cout << "-----------" << endl;

    hs3.display();
    cout << "-----------" << endl;

    //Historgram with abstract class:
    Histogram<FloatValue> hsv({FloatValue(0.0f), FloatValue(3.14f), FloatValue(20.0f), FloatValue(42.42f)}); // Arguments c-tor

    Histogram<const char*> hsc({"Hello", "World"});
    hsc.update("Apple");
    hsc.update("Banana");
    hsc.update("Cherry");
    hsc.update("Date");
    hsc.update("Elderberry");
    hsc.update("Fig");
    hsc.update("Grape");
    hsc.update("Honeydew");
    hsc.update("Iris");
    hsc.update("Jackfruit");
    hsc.update("wwII");
    hsc.update("Zara");
    hsc.display();

    return 0;
}

// explicit instatiation (not necessary in our case)
template class Histogram<int>;
template class Histogram<char*>;