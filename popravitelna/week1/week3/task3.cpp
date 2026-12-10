#include <iostream>
#include <string>

class Task{
    private:
        std::string name;
        std::string description;
        std::string status;

        bool isValidStatus(const std::string& st) const{
            return st == "ToDo" || st == "InProgress" || st == "Done";
        }
    public:
    Task(const std::string& n = "", const std::string& d = "", const std::string& s = "ToDo") : 
    name(n), description(d), status(s){
        if(isValidStatus(s)){
            status = s;
        } else {
            status = "ToDo";
        }
    }
    std::string getName() const { return name; }
    std::string getDesription() const { return description; }
    std::string getStatus() const { return status; }

    void setName(std::string& n) const { n = name; }
    void setDescription(std::string &d) const { d = description; }

    bool setStatus(const std::string& s) {
        if(isValidStatus(s)){
            status = s;
            return true;
        }
            std::cout << "Invalid";
            return false;
    }
    void print() const {
        std::cout << "Name: " << name << std::endl;
        std::cout << "Description: " << description << std::endl;
        std::cout << "Status: " << status << std::endl;
    }

};
class TaskList{
    private:
    Task *tasks;
    int size;
    int capacity;

    void resize() {
        capacity = (capacity == 0) ? 2 : capacity * 2;
        Task *newTask = new Task[capacity];
        for (size_t i = 0; i < size; i++){
            newTask[i] = tasks[i];
        }
        delete[] tasks;
        tasks = newTask;
    }
    void free() {
        delete[] tasks;
    }
    void copy(const TaskList& other) {
        size = other.size;
        capacity = other.capacity;
        tasks = new Task[capacity];
        for (size_t i = 0; i < size; i++){
            tasks[i] = other.tasks[i];
        }
    }
    public:
    TaskList() : tasks(nullptr), size(0), capacity(0){}
    ~TaskList() {
        free();
    }
    TaskList(const TaskList& other) {
        copy(other);
    }
    TaskList& operator=(const TaskList& other){
        if(this != &other){
            free();
            copy(other);
        }
        return *this;
    }
    bool exists(const std::string& name) const{
        for (size_t i = 0; i < size; i++){
            if(tasks[i].getName() == name){
                return true;
            }
        }
        return false;
    }
    bool add(const Task& task){
        if(exists(task.getName())){
            return false;
        }
        if(size >= capacity){
            resize();
        }
        tasks[size++] = task;
        return true;
    }
    bool remove(std::string& name){
        for (size_t i = 0; i < size; i++){
            if(tasks[i].getName() == name){
                for (size_t j = 0; j < size - 1; j++){
                    tasks[j] = tasks[j + 1];
                }
                size--;
                return true;
            }
        }
        return false;
    }
    bool updateTaskStatus(const std::string &name, const std::string& newStatus){
        for (size_t i = 0; i < size; i++){
            if(tasks[i].getName() == name){
                if(tasks[i].setStatus(newStatus)){
                    return true;
                }
                return false;
            }
        }
        return false;
    }
    void printByStatus(const std::string& targetStatus){
        std::cout << "Status of the tasks:  " << targetStatus << std::endl;
        bool found = false;
        for (size_t i = 0; i < size; i++){
            if(tasks[i].getStatus() == targetStatus){
                tasks[i].print();
            found = true;
        }
    }
    if(!found){
        found = false;
    }
}
void printAll() const{
    std::cout << "List of all the tasks: " << std::endl;
    if(size <= 0){
        return;
    }
    for (size_t i = 0; i < size; i++){
        tasks[i].print();
    }
}   
};
int main(){
    TaskList list;
    list.add(Task("OOP practicum", "Task", "InProgress"));
    list.add(Task("Preparation for exam", "Studying templates and function", "ToDo"));
    list.add(Task("Shopping", "Dinner", "Done"));

    list.printAll();
    list.printByStatus("ToDo");
    list.updateTaskStatus("Preparation for exam", "InProgress");

    list.printAll();

    return 0;
}
