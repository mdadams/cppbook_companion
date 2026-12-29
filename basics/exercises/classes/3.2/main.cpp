#include <iostream>
#include <cmath>

using namespace std;

struct Exponent
{
    struct Temp
    {
        Temp(double _exp) : exp(_exp) {}
        friend double operator*(double b, Temp e)
        {
            return pow(b, e.exp);
        }
        double exp;
    };
    
    Exponent(double _exp) : exp(_exp) {}
    
    // Prefix unary operator:
    Temp operator*() const
    {
        return Temp(exp);
    }
    
    double exp;
};

int main()
{
    const double x = 2.0;
    const Exponent y = 4.0;
    std::cout << x ** y << "\n";
    
    return 0;
}