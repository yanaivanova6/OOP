#include <iostream>
#include <string>
#include <fstream>
#include <vector>

class Component{
    public:
        virtual int getDuration() const = 0;
        virtual std::string title() const = 0;
        virtual Component *clone() const = 0;
        virtual ~Component() = default;
        virtual void toCVS(std::ostream &os, std::string current_project) const = 0;
};
class Task : public Component{
    private:
        std::string task_title;
        int hours;
    public:
    Task(std::string t, int h) : task_title(t), hours(h){}
    int getDuration() const override {
        return hours;
    }
    Component* clone() const override{
        return new Task(*this);
    }
    std::string title() const override {
        return task_title;
    }
    void toCVS(std::ostream &os, std::string current_project) const override{
        os << current_project << "Task: " << task_title << "Hours " << hours;
    }
};
class Project : public Component{
    private:
        std::vector<Component *> projects;
        std::string project_name;
    public:
    Project(std::string p) : project_name(p){}
    std::string title() const override{
        return project_name;
    }
    int getDuration() const override {
        int total = 0;
        for(const Component* c : projects){
            total += c->getDuration();
        }
        return total;
    }
    void toCVS(std::ostream& os, std::string current_project) const override{
        std::string newTitle = current_project + project_name;
        os << newTitle;
        for(Component* c : projects) {
            c->toCVS(os, newTitle);
        }
    }
    Component* clone() const override {
        return new Project(*this);
    }
    Project(const Project& other){
        project_name = other.project_name;
        for(Component* c : other.projects){
            this->projects.push_back(c->clone());
        }
    }
    ~Project() {
        for(Component* c : projects){
            delete c;
        }
    }
    Project& operator+=(Component* comp){
        if(comp != nullptr){
            projects.push_back(comp);
        }
        return *this;
    }
    friend std::ostream& operator<<(std::ostream& os, const Project& p) {
    p.toCVS(os, ""); 
    return os;    
}

};
int main(){
    Project myProject("Main Project");
    myProject += new Task("Task1", 5);
    myProject += new Task("Task2", 3);

    std::cout << myProject;
    std::cout << "Obshto vreme: " << myProject.getDuration() << " chasa." << std::endl;
    return 0;
}
