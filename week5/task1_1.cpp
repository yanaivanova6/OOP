#include <iostream>
class DynamicArray{
private:
    double *data;
    int capacity;
    int currentSize;

    void resize(){
        capacity *= 2;
        double *newData = new double[capacity];
        for (int i = 0; i < currentSize; i++){
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
    }
public:
DynamicArray(int cap = 1) : capacity(cap), currentSize(0) {
    if(capacity <= 0) capacity = 1;
    data = new double[capacity];
} 
~DynamicArray() {
    delete[] data;
}
DynamicArray(const DynamicArray& other) {
    capacity = other.capacity;
    currentSize = other.currentSize;
    data = new double[capacity];
    for (int i = 0; i < currentSize; i++){
        data[i] = other.data[i];
    }
}
DynamicArray& operator=(const DynamicArray& other){
    if(this != &other){
        delete[] data;
        capacity = other.capacity;
        currentSize = other.currentSize;
        data = new double[capacity];
        for (int i = 0; i < currentSize; i++){
        data[i] = other.data[i];
        }
    }
    return *this;
}
void push(double val){
    if(currentSize == capacity){
        resize();
    }
    data[currentSize] = val;
    currentSize++;
}
void pop() {
    if(currentSize > 0) {
        currentSize--;
    }
}
double get(int index) const {
    if(index < 0 || index  >= currentSize){
        return 1;
    }
    return data[index];
}
int getSize() const{
    return currentSize;
}
void print() const{
    for (int i = 0; i < currentSize; i++) {
        std::cout << data[i];
        if (i < currentSize - 1) std::cout << ", ";
    }
    std::cout << "Size: " << currentSize << " Capacity: " << capacity;
}

};
int main() {
    DynamicArray arr1(2);
    for (int i = 1; i <= 15; ++i) {
        arr1.push(i * 1.5);
    }
    arr1.print();

}