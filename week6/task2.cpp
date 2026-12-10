#include <iostream>
#include <string>
#include <vector>
#include <fstream>
class Person{
protected:
    std::string name;
    int age;
    std::string email;
public:
   Person(std::string n, int a, std::string e) : name(n), age(a), email(e) {}
   virtual void print() const{
       std::cout << "Name: " << name << " Age: " << age << " Email: " << email;
    }
    virtual void send_mail(const std::string& message) const{
        std::ofstream file(email, std::ios::app);
        if(file.is_open()){
            file << "To: " << name << ": " << message;
            file.close();
        }
    }
    void view_inbox() const {
        std::ifstream file(email);
        std::string line;
        std::cout << "Inbox: " << email;
        if(!file.is_open()){
            std::cout << "Box is empty!" << std::endl;
            return;
        }
        while(getline(file, line)){
            std::cout << line << std::endl;
        }
        file.close();
    }
    std::string getName() const { return name; }
    virtual ~Person() {}
};
class Student : public Person{
    std::string faculty_number;
public:
   Student(std::string n, int a, std::string e, std::string fn) : 
   Person(n, a, e), faculty_number(fn){}

   void print() const override{
       std::cout << "Student name: " << name << "Age: " << age
       << "Email: " << email << "FN: " << faculty_number;
    }
    void send_mail(const std::string& message) const override{
        std::ofstream file(email, std::ios::app);
        if(file.is_open()) {
            file << "To: " << name << " , " << faculty_number << ": " << message;
            file.close();
        }
    }
};
class Lecturer : public Person{
    std::string department_name;
public:
   Lecturer(std::string n, int a, std::string e, std::string dm) : 
   Person(n, a, e), department_name(dm){}
   
   void print() const override{
       std::cout << "Lecturer name: " << name << "Age: " << age
       << "Email: " << email << "FN: " << department_name;
   }
   void send_mail(const std::string& message) const override{
       std::ofstream file(email, std::ios::app);
       if(file.is_open()) {
           file << "To: " << name << " part of the " << department_name << ": " << message;
            file.close();
       }
   }
};
class University {
    std::string uniName;
    std::vector<Student *> students;
    std::vector<Lecturer *> lecturers;
public: 
    University(std::string name) : uniName(name){}

    void add_students(Student* s) {
        students.push_back(s);
    }
    void add_lecturer(Lecturer* l){
        lecturers.push_back(l);
    }
    void remove_student(std::string name) {
        for (auto it = students.begin(); it != students.end(); it++){
            if((*it) -> getName() == name){
                students.erase(it);
                return;
            }
        }
    }
    void remove_lecturer(std::string name) {
        for (auto it = lecturers.begin(); it != lecturers.end(); it++){
            if((*it) -> getName() == name){
                lecturers.erase(it);
                return;
            }
        }
    }
    void print() const{
        std::cout << "University: " << uniName << std::endl;
        std::cout << "Students: " << std::endl;
        for(auto s : students) s->print();
        std::cout << "Lecturers: " << std::endl;
        for(auto l : lecturers) l->print();
    }
    void send_mail_to_students(const std::string& msg){
        for(auto s : students)
            s->send_mail(msg);
    }
    void send_mail_to_lecturers(const std::string& msg){
        for(auto l : lecturers)
            l->send_mail(msg);
    }
    void send_mail_to_all(const std::string& msg){
        send_mail_to_students(msg);
        send_mail_to_lecturers(msg);
    }
};
int main() {
    University myUni("Sofia University");

    Student *s1 = new Student("Ivan", 20, "ivan_ivanov@gmail.com", "2MI0500890");
    Lecturer *l1 = new Lecturer("Dr. Gerjikov", 45, "stefi_gerjo@abv.bg", "Logics");

    myUni.add_students(s1);
    myUni.add_lecturer(l1);

    myUni.send_mail_to_all("Have a nice day!");
    myUni.send_mail_to_students("Exam tomorrow");
    myUni.send_mail_to_lecturers("Angel D e otstranen");

    s1->view_inbox();
    l1->view_inbox();

    myUni.print();

    delete s1;
    delete l1;

    return 0;
}