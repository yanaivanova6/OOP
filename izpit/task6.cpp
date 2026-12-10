#include <iostream>
#include <vector>
#include <functional>

class Aggregator{
    public:
       virtual void feed(int val) = 0;
       virtual int aggregate() const = 0;
       virtual ~Aggregator() = default;
};
class MaxAggregator : public Aggregator{
    private:
        int max_val;
        bool has_elements;
    public:
    MaxAggregator() : max_val(0), has_elements(false){}
    void feed(int val) override { 
        if(!has_elements || val > max_val){
            max_val = val;
        }
        has_elements = true;
    }
    int aggregate() const override {
        if(!has_elements) return 0;
        return max_val;
    }
};
class ModAggregator : public Aggregator{
    private:
        int K;
        int sum;
    public:
    ModAggregator(int k) : K(k), sum(0){
        if(K <= 0 ) K = 1;
    }
    void feed(int val) override {
        sum += val % K;
    }
    int aggregate() const override{
        return sum;
    } 
};
class CustomAggregator : public Aggregator{
    private:
        std::function<int(int, int)> op;
        int current;
    public:
    CustomAggregator(std::function<int(int,int)> operation, int curr) : op(operation), current(curr){}
    void feed(int val) override{
        current = op(current, val);
    }
    int aggregate() const override{
        return current;
    }
};
int aggregateSeq(const std::vector<int>& seq, Aggregator* evaluator){
    if(!evaluator) return 0;

    for(int num : seq){
        evaluator->feed(num);
    }
    return evaluator->aggregate();
}
template <typename T> 
class Window{
    private:
        std::vector<T> data;
        size_t k;
        size_t start;
    public:
    Window(const std::vector<T>& d, size_t window_size) : data(d), k(window_size), start(0){}
    std::vector<T> current() const{
        std::vector<T> result;
        for (int i = start; i < start + k && i < data.size(); i++){
            result.push_back(data[i]);
        }
        return result;
    }
    Window& operator++(){
        if(start + k < data.size()){
            ++start;
        }
        return *this;
    }
    Window& operator++(int){
        Window temp = *this;
        if(start + k < data.size()){
            ++start;
        }
        return temp;
    }
    friend std::ostream& operator<<(std::ostream& os, const Window<T>& ws){
        std::vector<current> = ws.current();
        for (size_t i = 0; i < current.size(); i++){
            os << current[i];
            if (i < current.size() - 1) {
                os << " ";
            }
        }
        return os;
    }
};
int main() {
    std::vector<int> test_seq = {5, 5, 10};

    Aggregator *m = new CustomAggregator([](int a, int b) { return a + b; }, 0);
    std::cout << aggregateSeq(test_seq, m) << std::endl; 
    delete m;
    return 0;
}

