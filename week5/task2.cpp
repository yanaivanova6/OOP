#include <iostream>
#include <functional>
#include <string>

template <typename T>
class DataCollection{
private:
    T* data;
    int capacity;
    int currSize;

    void resize(){
        capacity *= 2;
        T *newData = new T[capacity];
        for (int i = 0; i < currSize; i++){
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
    }
public: 
DataCollection(int cap = 5) : capacity(cap), currSize(0){
    data = new T[capacity];
}
~DataCollection() {
    delete[] data;
}
DataCollection(const DataCollection& other){
    capacity = other.capacity;
    currSize = other.currSize;
    data = new T[capacity];
    for (int i = 0; i < currSize; i++){
        data[i] = other.data[i];
    }
}
DataCollection& operator=(const DataCollection& other){
    if(this != &other){
        delete[] data;
        capacity = other.capacity;
        currSize = other.currSize;
        data = new T[capacity];
        for (int i = 0; i < currSize; i++){
            data[i] = other.data[i];
        }
    }
    return *this;
}
void add(const T& element){
    if(capacity == currSize){
        resize();
    }
    data[currSize] = element;
    currSize++;
}
int getSize() const{
    return currSize;
}
const T& operator[](int index) const{
    return data[index];
}
friend std::ostream& operator<<(std::ostream& os, const DataCollection<T>& collection){
    os << "[";
    for (int i = 0; i < collection.currSize; i++){
        os << collection.data[i];
        if(i < collection.currSize - 1) os << " , ";
    }
    os << " ]";
    return os;
}
DataCollection<T> filter(std::function<bool(const T&)> predicate) const{
    DataCollection<T> result;
    for (int i = 0; i < currSize; i++){
        if(predicate(data[i])){
            result.add(data[i]);
        }
    }
    return result;
}
int countIf(std::function<bool(const T&)> predicate) const{
    int count = 0;
    for (int i = 0; i < currSize; i++){
        if(predicate(data[i])) {
            count++;
        }
    }
    return count;
}

};
int main() {
    DataCollection<int> numbers;
    for (int i = 1; i <= 10; i++){
        numbers.add(i);
    }
    DataCollection<int> numbersCopy = numbers;
    std::cout << "Original: " << numbers;
    std::cout << "Copy original: " << numbersCopy;

    DataCollection<int> evens = numbers.filter([](const int &x)
        { return x % 2 == 0; });
    std::cout << evens;
    DataCollection<int> greaterThan = numbers.filter([](const int &x)
        { return x > 5; });
    std::cout << greaterThan;
    DataCollection<std::string> words;
    words.add("Yana");
    std::cout << words;

    int longWordsCount = words.countIf([](const std::string &word)
       { return word.length() > 5; });
    std::cout << longWordsCount << std::endl;

    return 0;
}