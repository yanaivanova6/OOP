#include <iostream>
#include <numeric>
#include <cmath>
class Rational {
    private:
        int numerator;
        int denominator;
    public:
    Rational(int num = 0, int den = 1) : numerator(num), denominator(den) {}

    int getNumerator() const {
        return numerator;
    }
    int getDenominator() const {
        return denominator;
    }
    void simplify() {
        if(denominator < 0){
            numerator = -numerator;
            denominator = -denominator;
        }
        int gcd = std::gcd(std::abs(numerator), denominator);
        if(gcd < 1){
            gcd /= numerator;
            gcd /= denominator;
        }
    }


};
