#include <iostream>
#include <cmath>

class Complex{
private:
    double real;
    double imag;
public: 
Complex(double r = 0.0, double i = 0.0) : real(r), imag(i){}

double getReal() const { return real; }
double getImag() const{ return imag; }

void setReal(double r) { real = r; }
void setImag(double i) { imag = i; }

double modul() const{
    return std::sqrt(real * real + imag * imag);
}
void printAlgebraic() const{
    std::cout << real;
    if(imag >= 0){
        std::cout << " + " << imag << " i ";
    } else {
        std::cout << " - " << imag << " i ";
    }
}
void trigonometric() const {
    double r = modul();

}
Complex& operator+=(const Complex& other){
    real += other.real;
    imag += other.imag;
    return *this;
}
Complex& operator-=(const Complex& other){
    real -= other.real;
    imag -= other.imag;
    return *this;
}
Complex& operator*=(const Complex& other){
    double newReal = (real * other.real) - (imag * other.imag);
    double newImag = (real * other.real) + (imag * other.imag);
    real = newReal;
    imag = newImag;
    return *this;
}
Complex& operator/=(const Complex& other){
    double denominator;
}
};
