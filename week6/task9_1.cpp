#include <iostream>
#include <vector>
#include <string>
#include <fstream>

template <typename T>
class VectorStream{
private:
    const std::vector<T> &data;
    size_t currentIndex;
public: 
VectorStream(std::vector<T>& d) : data(d), currentIndex(0){}
VectorStream& operator>>(T& target){
    if(data.empty()){
        target = T();
    }
    else if(currentIndex >= data.size()){
        target = data.back();
    } else {
        target = data[currentIndex++];
    }
    return *this;
}
void reset() {
    currentIndex = 0;
}
T peek() const{
    if(data.empty()){
        return T();
    } 
    if(currentIndex >= data.size()){
        return data.back();
    }
    return data[currentIndex];
}
};
int main(){
    std::vector<int> numbers;
    std::ifstream inputFile("data.txt");

    if(inputFile.is_open()){
        int temp;
        while(inputFile >> temp){
            numbers.push_back(temp);
        }
        inputFile.close();
    }
    VectorStream<int> vs(numbers);
    int x;

    std::cout << "Next to be read (peek): " << vs.peek() << std::endl;
    
    vs >> x;
    std::cout << "Read value: " << x << std::endl;
    
    vs >> x;
    std::cout << "Read value: " << x << std::endl;

    std::ofstream outputFile("result.txt");
    if (outputFile.is_open()) {
        outputFile << "Last peek was: " << vs.peek() << "\n";
        outputFile.close();
    }

    return 0;
}
