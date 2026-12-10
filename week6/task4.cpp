#include <iostream>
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
    Shape **shapes;
    int size;
    int capacity;

    void copy(const ShapeCollection& other){
        size = other.size;
        capacity = other.capacity;;
        shapes = new Shape *[capacity];
        for (int i = 0; i < size; i++){
            shapes[i] = other.shapes[i]->clone();
        }
    } 
    void destruct(){
        for (int i = 0; i < size;i++){
            delete[] shapes[i];
        }
        delete[] shapes;
    }
    public: 
    ShapeCollection(int cap = 30) : size(0), capacity(cap){
        shapes = new Shape *[capacity];
    }
    ShapeCollection(const ShapeCollection& other){
        copy(other);
    }
    ShapeCollection& operator=(const ShapeCollection& other){
        if(this != &other){

        destruct();
        copy(other);
        }
        return *this;
    }
    ~ShapeCollection(){
        destruct();
    }
    void addShape(Shape* s){
        if(size < capacity){
            shapes[size++] = s;
        }
    }
    void removeAt(int index){
        if(index < 0 || index >= size) return;
        delete shapes[index];
        for (int i = 0; i < size - 1; i++){
            shapes[i] = shapes[i + 1];
        }
        size--;
    }
    double getTotalArea() const{
        double total = 0;
        for (int i = 0; i < size; i++){
            total += shapes[i]->area();
        }
        return total;
    }
    void print() const{
        for (int i = 0; i < size; i++){
            shapes[i]->print();
        }
        std::cout << "Total area is: " << getTotalArea() << std::endl;
    }
};
int main() {
    ShapeCollection original(10);
    original.addShape(new Circle(5));
    original.addShape(new Rectangle(4, 5));
    original.addShape(new Circle(2));
    original.addShape(new Rectangle(2, 2));
    original.addShape(new Circle(10));

    std::cout << "Original before copy: ";
    original.print();

    ShapeCollection copy = original;
    
    original.removeAt(0);
    
    std::cout << "Original after modification (removed first shape): ";
    original.print();
    
    std::cout << "Copy (should remain unchanged): ";
    copy.print();

    return 0;
}
