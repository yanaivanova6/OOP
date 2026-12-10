#include <iostream>
#include <string>

template <typename T>
class Set{
private:
    T *data;
    int capacity;
    int currentSize;
void resize() {
    capacity *= 2;
    T *newData = new T[capacity];
    for (int i = 0; i < currentSize; i++){
        newData[i] = data[i];
    }
    delete[] data;
    data = newData;
}
public: 
Set(int cap = 5) : capacity(cap), currentSize(0){
    if(capacity <= 0) capacity = 1;
    data = new T[capacity];
}
~Set() {
    delete[] data;
}
Set(const Set& other){
    capacity = other.capacity;
    currentSize = other.currentSize;
    data = new T[capacity];
    for (int i = 0; i < currentSize; i++){
        data[i] = other.data[i];
    }
}
Set& operator=(const Set& other){
    if(this != &other){
        delete[] data;
        capacity = other.capacity;
        currentSize = other.currentSize;
        data = new T[capacity];
        for (int i = 0; i < currentSize; i++){
            data[i] = other.data[i];
        }
    }
    return *this;
}
bool contains(const T& element) const{
    for (int i = 0; i < currentSize; i++){
        if (data[i] == element) return true;

    }
    return false;
}
bool adds(const T& element) {
    if(contains(element)) return false;
    if(currentSize == capacity) {
        resize();
    }
    data[currentSize] = element;
    return true;
}

};