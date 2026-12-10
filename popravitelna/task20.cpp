#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

class TaskExecutionException : public std::runtime_error {
    public:
    explicit TaskExecutionException(const std::string& msg) : std::runtime_error(msg){}
};

class Task{
    protected:
        std::string name;
    public:
    Task(const std::string& n = " " ) : name(n){}

    std::string getName() const { return name; }

    virtual ~Task() = default;
    virtual Task *clone() const = 0;
    virtual int getEffort() const = 0;
    virtual int getDuration() const = 0;

    virtual std::vector<int> getPeoplePerMonth() const = 0;
};
class SimpleTask : public Task{
    private:
        int human_month;
    public:
    SimpleTask(const std::string& n = " ", int h = 0) : Task(n), human_month(h){}
    Task* clone() const override {
        return new SimpleTask(*this);
    }
    int getEffort() const override {
        return human_month;
    }
    int getDuration() const override {
        return human_month;
    }
    std::vector<int> getPeoplePerMonth() const override {
        return std::vector<int>(human_month, 1);
    }
};
class CompositeTask : public Task {
protected:
    std::vector<Task*> tasks;

    void clear() {
        for (Task* t : tasks) {
            delete t;
        }
        tasks.clear();
    }

    void copyFrom(const CompositeTask& other) {
        for (const Task* t : other.tasks) {
            tasks.push_back(t->clone());
        }
    }

public:
    CompositeTask(const std::string& n = "") : Task(n) {}

    virtual ~CompositeTask() override {
        clear();
    }

    // Rule of 5: Реализира се веднъж тук за всички съставни задачи!
    CompositeTask(const CompositeTask& other) : Task(other) {
        copyFrom(other);
    }

    CompositeTask& operator=(const CompositeTask& other) {
        if (this != &other) {
            Task::operator=(other);
            clear();
            copyFrom(other);
        }
        return *this;
    }

    CompositeTask(CompositeTask&& other) noexcept : Task(std::move(other)) {
        this->tasks = std::move(other.tasks);
        other.tasks.clear();
    }

    CompositeTask& operator=(CompositeTask&& other) noexcept {
        if (this != &other) {
            Task::operator=(std::move(other));
            clear();
            this->tasks = std::move(other.tasks);
            other.tasks.clear();
        }
        return *this;
    }

    virtual void add(const Task& t) {
        tasks.push_back(t.clone());
    }

    int getEffort() const override {
        int total = 0;
        for (const Task* t : tasks) {
            total += t->getEffort();
        }
        return total;
    }
};
class ParallelTask : public CompositeTask{
    private:
        std::vector<Task *> tasks;

        void clear() {
            for(Task* t : tasks){
                delete t;
            }
            tasks.empty();
        }
        void copyFrom(const ParallelTask& other){
            for(const Task* t : other.tasks){
                tasks.push_back(t->clone());
            }
        }
    public:
    ParallelTask(const std::string& n = " ") : CompositeTask(n) {}
    ~ParallelTask() {
        clear();
    }
    ParallelTask(const ParallelTask& other){
        copyFrom(other);
    }
    ParallelTask& operator=(const ParallelTask& other){
        if(this != &other){
            clear();
            copyFrom(other);
        }
        return *this;
    }
    ParallelTask(ParallelTask&& other) noexcept{
        this->tasks = other.tasks;
        other.tasks.clear();
    }
    ParallelTask& operator=(ParallelTask&& other) noexcept {
        if(this != &other){
            clear();
            this->tasks = other.tasks;
            other.tasks.clear();
        }
        return *this;
    }
    void addParTask(const Task& t){
        tasks.push_back(t.clone());
    }
    Task* clone() const override {
        return new ParallelTask(*this);
    }
    int getEffort() const override {
        int total = 0;
        for(const Task* t : tasks){
            total += t->getEffort();
        }
        return total;
    }
    int getDuration() const override {
        if(tasks.empty()) return 0;
        int max = 0;
        for(const Task* t : tasks) {
            max = std::max(max, t->getDuration());
        }
        return max;
    }
    std::vector<int> getPeoplePerMonth() const override {
        if(tasks.empty()) return {};
        int maxLen = getDuration();
        std::vector<int> result(maxLen, 0);

        for(const Task* t : tasks){
            std::vector<int> people = t->getPeoplePerMonth();
            for (size_t i = 0; i < people.size(); i++){
                result[i] += people[i];
            }
        }
        return result;
    }
};
class SequentallTask : public CompositeTask{
    private:
        std::vector<Task *> tasks;

        void clear(){
            for(Task* t : tasks){
                delete t;
            }
            tasks.clear();
        }
        void copyFrom(const SequentallTask& other){
            for(const Task* t : other.tasks){
                tasks.push_back(t->clone());
            }
        }
    public:
    SequentallTask(const std::string& n = " ") : CompositeTask(n){}
    ~SequentallTask(){
        clear();
    }
    SequentallTask(const SequentallTask& other){
        copyFrom(other);
    }
    SequentallTask& operator=(const SequentallTask& other){
        if(this != &other){
            clear();
            copyFrom(other);
        }
        return *this;
    }
    SequentallTask(SequentallTask&& other) noexcept {
        this->tasks = other.tasks;
        other.tasks.clear();
    }
    SequentallTask& operator=(SequentallTask&& other) noexcept {
        if(this != &other){
            clear();
            this->tasks = other.tasks;
            other.tasks.clear(); 
        }
        return *this;
    }
    Task* clone() const override{
        return new SequentallTask(*this);
    }
    void add(const Task& t){
        tasks.push_back(t.clone());
    }
    int getEffort() const override {
        int total = 0;
        for(Task* t : tasks){
            total += t->getEffort();
        }
        return total;
    }
    int getDuration() const override {
        int total = 0;
        for(Task* t : tasks){
            total += t->getDuration();
        }
        return total;
    }
    std::vector<int> getPeoplePerMonth() const override {
        std::vector<int> result;
        for(const Task* t : tasks){
            std::vector<int> people = t->getPeoplePerMonth();
            result.insert(result.end(), people.begin(), people.end());
        }
        return result;
    }
};
class Plan{
    private:
        std::vector<Task*> tasks;
    public:
        Plan() = default;
        Plan(const std::vector<Task*> t) : tasks(t){}
        ~Plan() {
            for(Task* t : tasks){
                delete t;
            }
            tasks.clear();
        }
        Plan(const Plan& other){
            for(const Task* t : other.tasks){
                tasks.push_back(t->clone());
            }
        }
        Plan& operator=(const Plan& other){
            if(this != &other){
                for(Task* t : tasks){
                    delete t;
                }
                tasks.clear();
                for(const Task* t : tasks){
                    tasks.push_back(t->clone());
                }
            }
            return *this;
        }
        Plan(Plan&& other) noexcept {
            this->tasks = other.tasks;
            other.tasks.clear();
        }
        Plan& operator=(Plan&& other) noexcept {
            if(this != &other){
                for(Task* t : tasks){
                    delete t;
                }
                tasks.clear();
                this->tasks = other.tasks;
                other.tasks.clear();
            }
            return *this;
        }
        int getTotalDuration() {
            int total = 0;
            for (const Task* t : tasks){
                total += t->getDuration();
            }
            return total;
        }
        std::vector<int> getPeoplePerMonth() const {
            std::vector<int> result;
            for(const Task* t : tasks){
                std::vector<int> people = t->getPeoplePerMonth();
                result.insert(result.end(), people.begin(), people.end());
            }
            return result;
        }

};
int main() {
    try {
        // 1. Проста задача 1: 1 месец
        SimpleTask req("Requirements", 1);

        // 2. Паралелни задачи (Backend и Frontend): по 2 месеца всяка
        ParallelTask dev("Parallel Development");
        dev.addParTask(SimpleTask("Backend", 2));
        dev.addParTask(SimpleTask("Frontend", 2));

        // 3. Проста задача 3: 1 месец
        SimpleTask test("Testing", 1);

        // Създаване на пълния проект като SequentialTask
        SequentallTask fullProject("Full App Project");
        fullProject.add(req);
        fullProject.add(dev);
        fullProject.add(test);

        std::cout << "Total duration: " << fullProject.getDuration() << "months\n";
        std::cout << "Total effort: " << fullProject.getEffort() << " human_months\n";

        std::vector<int> schedule = fullProject.getPeoplePerMonth();
        std::cout << "Needs:  [ ";
        for (int people : schedule) {
            std::cout << people << " ";
        }
        std::cout << "]\n";

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}