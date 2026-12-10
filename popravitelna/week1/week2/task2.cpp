#include <iostream>
#include <cmath>

class Triangle{
    private:
    double a, b, c;

    bool isValidTriangle(double sideA, double sideB, double sideC) const {
        return (sideA > 0 && sideB > 0 && sideC > 0) &&
               (sideA + sideB > sideC) &&
               (sideA + sideC > sideB) &&
               (sideB + sideC > sideA);
    }
    public:
    Triangle(double sideA = 1.0, double sideB = 1.0, double sideC = 1.0) {
        if (isValidTriangle(sideA, sideB, sideC)) {
            a = sideA;
            b = sideB;
            c = sideC;
        } else {
            std::cerr << "Error";
            a = b = c = 1.0;
        }
    }

    double getA() const { return a; }
    double getB() const { return b; }
    double getC() const { return c; }

    bool setA(double newA) {
        if (isValidTriangle(newA, b, c)) { a = newA; return true; }
        return false;
    }
    bool setB(double newB) {
        if (isValidTriangle(a, newB, c)) { b = newB; return true; }
        return false;
    }
    bool setC(double newC) {
        if (isValidTriangle(a, b, newC)) { c = newC; return true; }
        return false;
    }

    double perimeter() const {
        return a + b + c;
    }
    double area() const {
        double s = perimeter() / 2;
        return std::sqrt(s * (s - a) * (s - b) * (s - c));
    }
    double inscribed_circle() const {
        double r = perimeter() / 2.0;
        return area() / r;
    }
    double circumscribed_circle() const {
        double S = area();
        return (a * b * c) / (4.0 * S);
    }

};
int main(){
    Triangle t(5.0, 9.0, 4.0);
    std::cout << t.getA() << t.getB() << t.getC();
    std::cout << "Perimeter: " << t.perimeter() << std::endl;
    std::cout << "Area: " << t.area() << std::endl;
    std::cout << "Inscribed circle: " << t.inscribed_circle() << std::endl;
    std::cout << "Circumscribed circle: " << t.circumscribed_circle() << std::endl;
    return 0;
}