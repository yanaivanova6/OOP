#include <iostream>
#include <cmath>
class Shape{
public:
    virtual double area() const = 0;
    virtual void print() const = 0;
    virtual ~Shape() {}
};
class Circle : public Shape{
    double radius;
public:
    Circle(double r) : radius(r){}
    double area() const override {
        return M_PI * radius * radius;
    }
    void print() const override{
        std::cout << "Circle" << radius;
    }
};
class Rectangle : public Shape{
    double height, width;
public:
    Rectangle(double h, double w) : height(h), width(w) {}
    double area() const override {
        return height * width;
    }
    void print() const override {
        std::cout << "Rectangle: " << height << " x " << width;
    }
};
class Triangle : public Shape{
    double base, height; 
public: 
    Triangle(double b, double h) : base(b), height(h) {}
    double area() const override{
        return 0.5 * height * base;
    }
    void print() const override{
        std::cout << "Triangle: " << base << height;
    }
};
int main() {
    const int SIZE = 3;
    Shape *shapes[SIZE];

    shapes[0] = new Circle(3.5);
    shapes[1] = new Rectangle(12.0, 4.0);
    shapes[2] = new Triangle(15.0, 8.0);

    Shape *maxShape = shapes[0];
    for (int i = 0; i < SIZE; i++){
        shapes[i]->print();
        double currentArea = shapes[i]->area();
        std::cout << "area:" << currentArea;

        if(currentArea > maxShape->area()){
            maxShape = shapes[i];
        }
    }
    maxShape->print();
    std::cout << maxShape->area();

    for (int i = 0; i < SIZE; i++){
        delete shapes[i];
    }
    return 0;
}