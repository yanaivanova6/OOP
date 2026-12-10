#include <iostream>
#include <string>


class Student{
    private:
        std::string name;
        int course;
        int group;
        std::string fn;
        double average_success;
        
        bool isValidCourse(int y) const {
            return y >= 1 && y <= 4;
        }
        bool isValidAverage(double x) const{
            return x >= 2.00 && x <= 6.00;
        }
    public:
    Student(const std::string& n = nullptr, 
    int c = 1, int g = 1, const std::string& f = nullptr, double av = 2.00){
        name = n;
        group = g;
        fn = f;
    }

    Student(const Student& other){


    }
};