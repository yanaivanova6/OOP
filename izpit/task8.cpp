#include <iostream>
#include <string>
#include <vector>
#include <fstream>

class Question{
    protected:
        std::string text;
        std::string correct_answear;
        unsigned points;
    public:
        Question(const std::string& t= "", const std::string& c = "", unsigned p = 0) : 
        text(t), correct_answear(c), points(p){}

        virtual void print(std::ostream &os) const {
            os << "Question: " << text << "Answear: " << correct_answear << "Points: " << points;
        }
        virtual void read(std::istream &is) {
            std::getline(is, text);
            std::getline(is, correct_answear);
            is >> points;
            is.ignore();
        }
        virtual unsigned ask() const = 0;
        virtual ~Question() = default;
        virtual Question *clone() const = 0;
};
class ClosedQuestion : public Question {
    private:
        std::vector<std::string> options;
    public:
    ClosedQuestion (const std::string& t = "") : Question(t, "", 0){}
    ClosedQuestion& addCorrect(const std::string& option){
        options.push_back(option);
        correct_answear = option;
        points = 5;
        return *this;
    }
    ClosedQuestion& addWrong(const std::string& option) {
        options.push_back(option);
        return *this;
    }
    unsigned ask() const override {
        std::cout << "Question: " << text << "\n";
        for (size_t i = 0; i < options.size(); i++){
            std::cout << options[i];
        }
        std::cout << "Choose option number: ";
        size_t choice;
        std::cin >> choice;
        std::cin.ignore(); 

        if (choice > 0 && choice <= options.size() && options[choice - 1] == correct_answear) {
            return points;
        }
        return 0;
    }
    void print(std::ostream& os) const override {
        Question::print(os);
        os << options.size();
        for(const auto& op : options){
            os << op << "\n";
        }
    }
    void read(std::istream& is) override {
        Question::read(is);
        size_t count;
        is >> count;
        is.ignore();
        options.clear();
        for (size_t i = 0; i < count; i++){
            std::string opt;
            std::getline(is, opt);
            options.push_back(opt);
        }
    }
};
class OpenQuestion : public Question {
    public:
    OpenQuestion(const std::string& t = "", const std::string& c = "", unsigned p = 0) :
    Question(t, c, 0){}
    unsigned ask() const override {
        std::cout << "Your answear: ";
        std::string user_answear;
        std::getline(std::cin, user_answear);

        if(user_answear == correct_answear){
            return points;
        }
    }
    Question* clone() const override {
        return new OpenQuestion(*this);
    }
};
class Test {
    private:
        std::vector<Question *> questions;

        void clear() {
            for(Question* q : questions){
                delete q;
            }
        }
    public:
        Test() = default;
        ~Test() {
            clear();
        }
        Test(const Test& other){
            for(Question* q : questions){
                questions.push_back(q->clone());
            }
        }
        Test& operator=(const Test& other){
            if(this != &other){
                clear();
                for(Question* q : questions){
                    questions.push_back(q->clone());
                }
            }
            return *this;
        }
        
};
