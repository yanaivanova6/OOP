#include <iostream>
#include <string>

class Drawable{
    public:
    virtual void draw() const = 0;
    virtual ~Drawable() {}
};
class Circle : public Drawable{
    double radius;
    public: 
    Circle(double r) : radius(r){}
    void draw() const override{
        std::cout << "Draw circle with radius: " << radius << std::endl;
    }
};
class Line : public Drawable{
    double lenght;
    public:
    Line(double l) : lenght(l){}
    void draw() const override{
        std::cout << "Draw line with lenght: " << lenght << std::endl;
    }
};
class Text : public Drawable{
    std::string content;
    public: 
    Text(std::string c) : content(c){}
    void draw() const override{
        std::cout << "Draw text with content: " << content << std::endl;
    }
};
void renderAll(Drawable* items[], int count){
    for (int i = 0; i < count; i++){
        if(items[i] != nullptr){
            items[i]->draw();
        }
    }
}
int main(){
    const int count = 3;
    Drawable *shapes[count];
    shapes[0] = new Circle(5.5);
    shapes[1] = new Line(20);
    shapes[2] = new Text("Hello OOP");

    renderAll(shapes, count);
    for (int i = 0; i < count; i++){
        delete[] shapes[i];
    }
    return 0;
}
