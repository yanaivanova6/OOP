#include <iostream>
#include <string>
#include <vector>

class Question{
    protected:
        std::string text;
        double max_grade;
    public:
    Question(const std::string& t = " ", double m = 0.0) : text(t), max_grade(m){}
    virtual ~Question() = default;
    virtual void ask() = 0;
    virtual double grade() const = 0;

    virtual Question *clone() const = 0;
};
class YesOrNoQuestion : public Question{
    private:
        bool correctAnswear;
        bool studentAnsw;
    public:
    YesOrNoQuestion(const std::string& t, double m, bool cAns) : 
    Question(t, m), correctAnswear(cAns), studentAnsw(false){}

    void ask() override {
        std::cout << "Yes or No question: " << text;
        std::string input;
        std::cin >> input;

        if(input == "Yes" || input == "1") {
            studentAnsw = true;
        } else {
            studentAnsw = false;
        }
    }
    double grade() const override{
        if(studentAnsw == correctAnswear){
            return max_grade;
        }
        return 0.0;
    }
    Question* clone() const override {
        return new YesOrNoQuestion(*this);
    }
};
class MultipleChoice : public Question{
    private:
        double points;
        std::vector<std::string> options;
        std::vector<bool> correctOpt;
        std::vector<bool> userChoice;
    public:
    MultipleChoice(const std::string& t, double p, const std::vector<std::string>& o, 
    const std::vector<bool>& correctOpt) : Question(t, p * o.size()), points(p), options(o), correctOpt(correctOpt){
        userChoice.resize(options.size(), false);
    }
    Question* clone() const override {
        return new MultipleChoice(*this);
    }
    void ask() override {
        std::cout << text;
        for (size_t i = 0; i < options.size(); i++){
            std::cout << " " << i + 1 << ")" << options[i];
        }
        for (size_t i = 0; i < options.size(); i++){
            std::cout << "Options 1: " << i + 1 << ":";
            int choice;
            std::cin >> choice;
            userChoice[i] = (choice == 1);
        }
    }
    double grade() const override {
        double score = 0.0;
        for (size_t i = 0; i < options.size(); i++){
            if(userChoice[i] == correctOpt[i]){
                score += points;
            } else {
                score -= points;
            }
        }
        return score;
    }
};
class OpenQuestion : public Question{
    std::string userAnswear;
    public:
        OpenQuestion(const std::string &t, double m) : Question(t, m), userAnswear(""){}
        Question* clone() const override {
            return new OpenQuestion(*this);
        }
        void ask() override{
            std::cout << "Open question: " << text;
            std::cin.ignore();
            std::getline(std::cin, userAnswear);
        }
        double grade() const override {
            if(userAnswear.empty()){
                std::cout << "Open Question is: " << text << "No answear";
                return 0.0;
            }
            std::cout << "Grading open question: ";
            std::cout << "Answear: " << userAnswear;

            double percentage;
            std::cin >> percentage;

            if (percentage < 0) percentage = 0;
            if (percentage > 100) percentage = 100;

           return (percentage / 100.0) * max_grade;
        }
};
class Test {
    private:
        std::vector<Question*> questions;

        void clear() {
            for(Question* q : questions){
                delete q;
            }
            questions.clear();
        }

        void copyFrom(const Test& other) {
            for(const Question* q : other.questions){
                questions.push_back(q->clone());
            }
        }
    public:
        Test() = default;
        ~Test() {
            clear();
        }
        Test(const Test& other){
            copyFrom(other);
        }
        Test& operator=(const Test& other){
            if(this != &other){
                clear();
                copyFrom(other);
            }
            return *this;
        }
        void addQuestion(const Question& q){
            questions.push_back(q.clone());
        }
        void doTest(){
            for(Question* q : questions){
                q->ask();
            }
        }
        double gradeTest() const {
            double total = 0.0;
            for (size_t i = 0; i < questions.size(); i++){
                double score = questions[i]->grade();
                total += score;
            }
            return total;
        }
};
    int main() {
    Test test;

    YesOrNoQuestion q1("София ли е столицата на България?", 5.0, true);

    std::vector<std::string> opts = { "C++", "HTML", "Java", "CSS" };
    std::vector<bool> correct = { true, false, true, false };
    MultipleChoice q2("Кои от посочените са езици за програмиране?", 2.0, opts, correct);

    OpenQuestion q3("Опишете какво е ООП с едно изречение.", 10.0);

    test.addQuestion(q1);
    test.addQuestion(q2);
    test.addQuestion(q3);

    // Разбъркване на въпросите

    // Провеждане и оценяване
    test.doTest();
    double result = test.gradeTest();

    std::cout << "\n========================================\n";
    std::cout << "Result " << result << " points.\n";
    std::cout << "========================================\n";

    return 0;
}
