#include <iostream>
#include <cstring>

class Student{
private:
    char *name;
    int group, year, fn;
    double average_grade;

    void validate() {
    if(year < 1 || year > 4)
      year = 1;

    if(average_grade < 2 || average_grade > 6)
      average_grade = 2;
  }
public:
    Student(const char* name, int year, int group, int fn, double average_grade) : 
    name(new char[strlen(name) + 1]), year(year),group(group), fn(fn), average_grade(average_grade){
        strcpy(this->name, name);
        validate();
    }
    Student(const Student& other) : 
    name(new char[strlen(other.name) + 1]),
    year(other.year), group(other.group), fn(other.fn), average_grade(other.average_grade){
        strcpy(name, other.name);
    }
    Student& operator=(const Student& other){
        if(this != &other){
            delete[] name;

           name = new char[strlen(other.name) + 1];
           year = other.year;
           group = other.group;
           fn = other.fn;
           average_grade = other.average_grade;
        }
        return *this;
    }
    ~Student(){
        delete[] name;
    }
    void print() const {
        std::cout << "Name: " << name << '\n'
                  << "Year: " << year << '\n'
                  << "Group: " << group << '\n'
                  << "Fn: " << fn << '\n'
                  << "Average grade: " << average_grade << '\n';
    }
    bool canPassNextYear() const{
        return average_grade >= 3.0;
    }
    
};
int main(){
    Student student("Ivan", 1, 3, 84200, 5.75);

    student.print();

    if(student.canPassNextYear())
    std::cout << "Student can pass to next year\n";
  else
    std::cout << "Student cannot pass\n";

  return 0;
}