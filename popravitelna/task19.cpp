#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
class ExecutionException : public std::exception {
private:
    std::string message;
    std::string taskId;

public:
    ExecutionException(const std::string& msg, const std::string& id)
        : taskId(id) {
        message = "Error in " + taskId + msg;
    }

    // Предефиниране на what() за извеждане на съобщението за грешка
    const char* what() const noexcept override {
        return message.c_str();
    }
};

class ExamTask{
    protected:
        std::string id;
        std::vector<char> buffer;

    public:
    ExamTask(const std::string& i = " ",const std::vector<char>& b = {})  : id(i), buffer(b) {}
        virtual void execute() const = 0;
        virtual ExamTask *clone() const = 0;
        virtual ~ExamTask() = default;

        std::string getId() const { return id; }
};
class CodeTask : public ExamTask{
    private:
        double timeLimit;
    public:
    CodeTask(const std::string& i = " ",const std::vector<char>& b= {}, double l = 0.0) : 
    ExamTask(i, b), timeLimit(l){}

    void execute() const override {
        double totalTime = 5.0;
        if(timeLimit < totalTime){
            throw std::runtime_error("error");
        }
        std::cout << "Successfull: " << totalTime;
    }
    ExamTask* clone() const override {
        return new CodeTask(*this);
    }
};
class QuizTask : public ExamTask {
    private:
        std::string question;
        std::string correctAnswear;
    public:
    QuizTask(const std::string& i = " ", const std::vector<char>& b = {}, 
    const std::string& q = "  ", const std::string& cAns = " ") : ExamTask(i, b), question(q), correctAnswear(cAns){}

    ExamTask* clone() const override {
        return new QuizTask(*this);
    }
    void execute() const override {
        std::cout << "Question: " << question << std::endl;
        std::string userAnswear;
        std::cin >> userAnswear;

        if(userAnswear != correctAnswear){
            throw std::invalid_argument("Error");
        }
        std::cout << "Correct";
    }
};
class Exam{
    private:
        std::vector<ExamTask *> tasks;
    public:
        Exam() = default;

        Exam(const std::vector<ExamTask*> t) : tasks(t) {}
        ~Exam() {
            for(ExamTask* t : tasks){
                delete t;
            }
            tasks.clear();
        }
        Exam(const Exam& other) {
            for(const ExamTask* t : other.tasks){
                tasks.push_back(t->clone());
            }
        }
        Exam& operator=(const Exam& other){
            if(this != &other){
                for(ExamTask* t : tasks){
                    delete t;
                }
                tasks.clear();
                for(const ExamTask* t : other.tasks){
                    tasks.push_back(t->clone());
                }
            }
            return *this;
        }
        Exam(Exam&& other) noexcept {
            this->tasks = other.tasks;
            other.tasks.clear();
        }
        Exam& operator=(Exam&& other) noexcept{
            if(this != &other){
                for(ExamTask* t : tasks){
                    delete t;
                }
                tasks.clear();
                this->tasks = other.tasks;
                other.tasks.clear();
            }
        return *this;
    }
    void addTask(const ExamTask& task){
        tasks.push_back(task.clone());
    }
    void runExam() const {
        std::cout << "_____ START EXAM: ____" << std::endl;
        for(ExamTask* t : tasks){
            try {
                t->execute();
            }
            catch(const ExecutionException& e){
                std::cout << "ERROR DETECTED: " << e.what();
            }
            catch (const std::invalid_argument& e){
                std::cout << "ERROR DETECTED: " << e.what();
            }
            catch (const std::exception& e){
                std::cout << "ERROR DETECTED: " << e.what();
            }
            std::cout << std::endl;
        }
    }

};
int main() {
    Exam e1;

    std::vector<char> dummyBuffer = { 'R', 'E', 'S', 'O', 'U', 'R', 'C', 'E' };

    CodeTask t1("T01", dummyBuffer, 2.0); 
    QuizTask t2("T02", dummyBuffer, "Which year is Bulgaria made?", "681");

    e1.addTask(t1);
    e1.addTask(t2);

    
    Exam e2 = Exam(e1); 
    e2.runExam();

    return 0;
}