#include <iostream>
#include <string>
#include <vector>

class Question{
    protected:
        std::string text;
        int max_points;
    public:
        Question(std::string t, int m) : text(t), max_points(m){}
        virtual void ask() = 0;
        virtual int grade() const = 0;
        virtual ~Question() = default;
};
class YesAndNoQuestion : public Question{
    private:
        std::string right_answear;
        std::string user_answear;
    public:
    YesAndNoQuestion(const std::string& t, int m, const std::string& r, const std::string u) :
    Question(t, m), right_answear(r), user_answear(u){}
    void ask() override{
        std::cout << text << "da/ne";
        std::cin >> user_answear;
    }
    int grade() const override{
        if(user_answear == right_answear){
            return max_points;
        }
        return 0;
    }
};
class MultipleChoice : public Question{
    std::vector<std::string> possible_answear;
    std::vector<std::string> correct_answear;
    std::vector<std::string> user_answear;
    int x_points;

public:
    
};