#include <iostream>
class Rational{
private:
    int numerator;
    int denominator;

    int abs(int value) const{
        if(value < 0){
            return -value;
        }
        return value;
    }

    int gcd(int a, int b) const {
        a = abs(a);
        b = abs(b);
        while(b != 0) {
            int temp = b;
            b = a % b;
            a = temp;
        }
        return a;
    }
public:
    Rational(int num = 0, int den = 1){
        numerator = num;
        if(den == 0 ){
            denominator = 1;
        } else {
            denominator = den;
        }
    }
    void simplify() {
        if(denominator < 0 ){
            numerator = -numerator;
            denominator = -denominator;
        }
        int commonDivisor = gcd(numerator, denominator);
        if(commonDivisor > 1) {
            numerator /= commonDivisor;
            denominator /= commonDivisor;
        }
    }
    void plus(const Rational& other){
        numerator = (numerator * other.denominator) + (other.numerator * denominator);
        denominator = other.denominator;
        simplify();
    }
    void multiply(const Rational& other){
        numerator *= other.numerator;
        denominator *= other.denominator;
        simplify();
    }
    int compare(const Rational& other) const{
        int leftS = numerator * other.denominator;
        int rightS = other.numerator * denominator;

        if(leftS > rightS) return 1;
        if (leftS == rightS) return 0;
        return -1;
    }
    void print() const{
        if(denominator == 0 || numerator == 1){
            std::cout << numerator;
        } else {
            std::cout << numerator << "/" << denominator;
        }

    }
};
int main(){
    Rational r1(1, 2);
    Rational r2(3, 4);

   r1.print(); 
   r2.print();

   r1.compare(r2);
   r2.compare(r1);

   Rational tempAdd = r1; 
    tempAdd.plus(r2);
    tempAdd.print(); 

    
    Rational tempMul = r1;
    tempMul.multiply(r2);
    tempMul.print(); 

    Rational r3(10, 0);
    r3.print();
    
    return 0;
}
