#include <iostream>
#include <string>

class Worker{
    protected:
        std::string name;
        double salary;
    public:
    Worker(std::string n, double s) : name(n), salary(s) {}
    virtual ~Worker() {}
    virtual void print() const {
        std::cout << "Worker: " << name << salary << std::endl;
    }
};
class Developer : virtual public Worker{
    protected:
    std::string language;
    public: 
    Developer(std::string n, double s, std::string l) : Worker(n, s), language(l){}
    void print() const override{
        Worker::print();
        std::cout << "language: " << language << std::endl;
    }
};
class Manager : virtual public Worker{
    protected:
    int teamSize;
    public: 
    Manager(std::string n, double s, int t) : Worker(n, s), teamSize(t){}
    void print() const override{
        Worker::print();
        std::cout << "Team size: " << teamSize << std::endl;
    }
};
class TeamLead : public Developer, public Manager {
public:
    TeamLead(std::string n, double s, std::string l, int ts)
        : Worker(n, s), Developer(n, s, l), Manager(n, s, ts) {}

    void print() const override {
        Worker::print();
        std::cout << " | Language: " << language << " | Team Size: " << teamSize << std::endl;
    }
};
int main(){
    TeamLead tl("Ivan Ivanov", 2670.20, "C++", 20);
    tl.print();
    return 0;
}
