#include <iostream>
#include <vector>
#include <functional>
class Agregator{
    public:
    virtual void add(double val) = 0;
    virtual double result() const = 0;
    virtual ~Agregator(){}
};
class Sum : public Agregator{
    double curr_sum = 0;
    public: 
    void add(double val) override {
        curr_sum += val;
    }
    double result() const override{
        return curr_sum;
    }
};
class Average : public Agregator{
    double sum = 0;
    int count = 0;
    public:
    void add(double val) override{
        sum += val;
        count++;
    }
    double result() const override{
        if(count == 0)
            return 0;
        else {
           return sum / count;
        }
    }
};
class Foldr : public Agregator{
    std::function<double(double, double)> op;
    double curr_res;
    bool first = true;
public:
    Foldr(std::function<double(double, double)> o) : op(o), curr_res(0) {}
    void add(double val) override{
        if(first){
            curr_res = val;
            first = false;
        } else {
            curr_res = op(curr_res, val);
        }
    }
    double result() const override{
        return curr_res;
    }
};
double reduce(const std::vector<double>& seq, Agregator& agg){
    for(double val : seq){
        agg.add(val);
    }
    return agg.result();
}
int main() {
    std::vector<double> numbers = {10, 2, 5, 3}; 

    Sum s;
    std::cout << "Sum of numbers: " << reduce(numbers, s) << std::endl;

    Average avg;
    std::cout << "Average of numbers: " << reduce(numbers, avg) << std::endl; 

    Foldr product([](double a, double b) { return a * b; });
    std::cout << "Product (Foldr): " << reduce(numbers, product) << std::endl; 

    Foldr maxFinder([](double a, double b) { return (a > b) ? a : b; });
    std::cout << "Max number (Foldr): " << reduce(numbers, maxFinder) << std::endl; 

    return 0;
}