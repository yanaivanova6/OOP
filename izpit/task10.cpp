#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

class AcademicUnit{
    protected:
        std::string name;
    public: 
        AcademicUnit(const std::string& n) : name(n){}
        virtual size_t getDuration() const = 0;
        virtual AcademicUnit *clone() const = 0;
        virtual ~AcademicUnit() {}
        std::string getName() const {
            return name;
        }
};
class Lecture : public AcademicUnit{
    std::string subject;
    public:
    Lecture(const std::string& n, const std::string& s) : AcademicUnit(n), subject(s){}
    size_t getDuration() const override {
       return subject.size();
    }
    AcademicUnit* clone() const override {
        return new Lecture(*this);
    }
};
class LabPracticum : public Lecture {
    public:
    LabPracticum(const std::string& n, const std::string& s) : Lecture(n , s){}
    size_t getDuration() const override {
        return Lecture::getDuration() + 10;
    }
    AcademicUnit* clone() const override {
        return new LabPracticum(*this);
    }
};
class Curriculum : public AcademicUnit{
    std::vector<AcademicUnit *> units;
    void clearMemory(){
        for(AcademicUnit* u : units){
            delete u;
        }
        units.clear();
    }
    public:
    Curriculum(const std::string& n) : AcademicUnit(n){}
    ~Curriculum(){
        clearMemory();
    }
    Curriculum(const Curriculum& other ) : AcademicUnit(other.name){
        for(AcademicUnit* u : other.units){
            this->units.push_back(u->clone());
        }
    }
    Curriculum& operator=(const Curriculum& other){
        if(this != &other){
            clearMemory();
            this->name = other.name;
            for(AcademicUnit* u : units){
                this->units.push_back(u->clone());
            }
        }
        return *this;
    }
    Curriculum(Curriculum&& other) noexcept : AcademicUnit(other.name){
        this->units = other.units;
        other.units.clear();
    }
    Curriculum& operator=(Curriculum&& other) noexcept{
        if(this != &other){
            clearMemory();
            this->name = other.name;
           this->units = other.units;

           other.units.clear();
        }
        return *this;
    }
    AcademicUnit* clone() const override {
        return new Curriculum(*this);
    }
    size_t getDuration() const override {
        size_t total = 0;
        for(AcademicUnit* u : units){
            total += u->getDuration();
        }
        return total;
    }
    void addUnit(AcademicUnit* unit){
        if(unit != nullptr){
            units.push_back(unit->clone());
        }
    }
    AcademicUnit* getUnit(int index) const {
        if (index >= units.size()) {
            std::out_of_range("Invalid");
        }
        return units[index];
    }
    size_t getCount() const {
        return units.size();
    }
};
int main(){
    try{
        Curriculum myCurr("FMI");
        Lecture *l1 = new Lecture("Maths", "Algebra");
        LabPracticum *p1 = new LabPracticum("OOP", "Polymorphism");

        myCurr.addUnit(l1);
        myCurr.addUnit(p1);

        Curriculum *c = new Curriculum("DIS");
        c->addUnit(new Lecture("Integrals", "UPr"));

        myCurr.addUnit(c);
        delete l1;
        delete p1;
        delete c;

        std::cout << "Program: " << myCurr.getName() << std::endl;
        std::cout << "Moduls: " << myCurr.getCount() << std::endl;
        std::cout << "Duration: " << myCurr.getDuration() << std::endl;

        myCurr.getUnit(5);
    }
    catch(const std::out_of_range& e) {
        std::cerr << "INVALID" << e.what() << std::endl;
    }
    catch(const std::exception& e) {
        std::cerr << "OTHER ERROR" << e.what() << std::endl;
    }
    return 0;
}
