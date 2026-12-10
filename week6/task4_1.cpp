#include <iostream>
#include <vector>
#include <cmath>

class Shape{
    public:
        virtual double area() const = 0;
        virtual void print() const = 0;
        virtual Shape *clone() const = 0;

        virtual ~Shape(){}
};
class Circle : public Shape{
    double radius;
    public:
    Circle(double r) : radius(r) {}

    double area() const override{
        return M_PI * radius * radius;
    }
    void print() const override{
        std::cout << "Circle - r: " << radius << std::endl;
    }
    Shape* clone() const override{
        return new Circle(*this);
    }
};
class Rectangle : public Shape{
    double height, width;
    public:
    Rectangle(double h, double w) : height(h), width(w) {}
    double area() const override{
        return height * width;
    }
    void print() const override{
        std::cout << "Rectangle - w and h: " << height << width << std::endl;
    }
    Shape* clone() const override{
        return new Rectangle(*this);
    }
};
class ShapeCollection{
    std::vector<Shape*> shapes;

    void copy(const ShapeCollection& other) {
        for(Shape* s : other.shapes){
            this->shapes.push_back(s->clone());
        }
    }
    void clear(){
        for(Shape* s : shapes){
            delete s;
        }
        shapes.clear();
    }
    public:
        ShapeCollection() = default;
        ~ShapeCollection() {
            clear();
        }
        ShapeCollection(const ShapeCollection& other){
            copy(other);
        }
        ShapeCollection& operator=(const ShapeCollection& other){
            if(this != &other){
                clear();
                copy(other);
            }
            return *this;
        }
        void addShape(Shape* s){
            shapes.push_back(s);
        }
        void removeAt(int index){
            if(index >= 0 && index < shapes.size()){
                delete shapes[index];
                shapes.erase(shapes.begin() + index);
            }
        }
        void print() const{
            for(const auto s : shapes){
                s->print();
                std::cout << " ";
            }
            std::cout << std::endl;
        }
};
