#include <iostream>
#include <vector>
#include <functional>

class Reducer{
    public:
        virtual void add(double val) = 0;
        virtual double compute() const = 0;
        virtual ~Reducer() {}
};
class Product : public Reducer{
    double current_pr = 1.0;
    public:
    void add(double val) override{
        current_pr *= val;
    }
    double compute() const override{
        return current_pr;
    }
};
class CountAbove : public Reducer{
    double threshold;
    int count = 0;
    public: 
    CountAbove(double t) : threshold(t){}
    void add(double val) override{
        if(val > threshold){
            count++;
        }
    }
    double compute() const override{
        return count;
    }
};
class Accumulator : public Reducer{
    std::function<double(double, double)> op;
    double result;
    public:
    Accumulator(std::function<double(double, double)> o, double null_value) : op(o), result(null_value){}
    void add(double val) override{
        result = op(result, val);
    }
    double compute() const override{
        return result;
    }
};
double process(const std::vector<double>& data, Reducer* comb){
    if(!comb) return 0;
    for(double x : data){
        comb->add(x);
    }
    return comb->compute();
}
//zad 2
template <typename T>
class VectorWriter{
    std::vector<T> vec;
    size_t pos;
public:
VectorWriter(const std::vector<T> v) : vec(v), pos(0){}
VectorWriter& operator>>()
};
