#include <iostream>
#include <fstream>
#include <string>

class Shape{
    public:
        virtual void print() const = 0;
        virtual void move(double dx, double dy) = 0;
        virtual void scale(double factor) = 0;

        virtual Shape* clone() const = 0;

        virtual void serialize(std::ostream &os) const = 0;
        virtual void deserialize(std::istream &is) = 0;
};
enum ShapeType
{
    TYPE_POINT = 1,
    TYPE_LINE,
    TYPE_CIRCLE,
    TYPE_RECTANGLE,
    TYPE_GROUP
};
class Point : public Shape{
    private:
        double x, y;
    public:
        Point(double _x = 0, double _y = 0) : x(_x), y(_y){}
        void print() const override{
            std::cout << "Point: " << x << " , " << y;
        }
        void move(double dx, double dy) override{
            x += dx;
            y += dy;
        }
        void scale(double factor) override{
            x *= factor;
            y *= factor;
        }
        void serialize(std::ostream& os) const override {
        int type = TYPE_POINT;
        os.write((const char*)&type, sizeof(type));
        os.write((const char*)&x, sizeof(x));
        os.write((const char*)&y, sizeof(y));
        }
        void deserialize(std::istream& is) override {
        is.read((char*)&x, sizeof(x));
        is.read((char*)&y, sizeof(y));
        }
       Shape* clone() const override { return new Point(*this); }
};
class Line : public Shape{
    private:
        double x1, y1, x2, y2;
    public:
    Line(double _x1, double _y1, double _x2, double _y2) : x1(_x1), y1(_y1), x2(_x2), y2(_y2){}
    void print() const override{
        std::cout << "Line: " << x1 << " , " << y1 << "|" << x2 << " , " << y2;
    }
    void move(double dx, double dy) override{
        x1 += dx;
        y1 += dy;
        x2 += dx;
        y2 += dy;
    }
    void scale(double factor) override {
        x1 *= factor;
        y1 *= factor;
        x2 *= factor;
        y2 *= factor;
    }
    void serialize(std::ostream& os) const override {
        int type = TYPE_LINE;
        os.write((const char *)&type, sizeof(type));
        os.write((const char *)&x1, sizeof(x1));
        os.write((const char *)&y1, sizeof(y1));
        os.write((const char *)&x2, sizeof(x2));
        os.write((const char *)&y2, sizeof(y2));
    }
    void deserialize(std::istream& is) override{
        is.read((char *)&x1, sizeof(x1));
        is.read((char *)&y1, sizeof(y1));
        is.read((char *)&x2, sizeof(x2));
        is.read((char *)&y2, sizeof(y2));
    }
    Shape *clone() const override { return new Line(*this); }
};
class Circle : public Shape{
    
};