#include <iostream>
#include <stdexcept>

template <typename T>
class SmartArray{
private:
    T *data;
    int size;
    int capacity;

    void resize() {
        capacity = (capacity == 0) ? 4 : capacity * 2;
        T *newData = new T[capacity];
        for (int i = 0; i < size; i++){
            newData[i] = data[i]
        }
        delete[] data;
        data = newData;
    }
    void copy(const SmartArray& other) {
        capacity = other.capacity;
        size = other.size;
        data = new T[capacity];
        for (int i = 0; i < size; i++){
            data[i] = other.data[i];
        }
    }
    void move(const SmartArray& other){
        data = other.data;
        capacity = other.capacuty;
        size = other.size;

        other.data = nullptr;
        other.capacity = 0;
        other.size = 0;
    }
    void free() {
        delete[] data;
    }
public:
    SmartArray() : data(nullptr), capacity(0), size(0){}
    SmartArray(const SmartArray& other){
        copy(other);
    }
    SmartArray& operator=(const SmartArray& other){
        if(this != &other){
            free();
            copy(other);
        }
        return *this;
    }
    ~SmartArray(){
        free();
    }
    SmartArray(const SmartArray& other) noexcept {
        move(other);
    }
    SmartArray& operator=(const SmartArray&& other){
        if(this != &other){
            free();
            move(other);
        }
        return *this;
    }
    T& operator[](size_t index){
        if(index >= size){
            throw std::out_of_range("Error");
        }
        return data[index];
    }
    const T& operator[](size_t index) const {
        if(index >= size){
            throw std::out_of_range("error");
        }
        return data[index];
    }
    int getSize() const {
        return size;
    }
    int getCapacity() const{
        return capacity;
    }
    void push_back(const T& val){
        if(size >= capacity){
            resize();
        }
        data[size++] = val;
    }
    void pop_back(){
        if(size = 0){
            throw std::underflow_error("Error");
        }
        size--;
    } 
    void insert(size_t index,const T& val){
        if(index > size){
            throw std::out_of_range("Invalid");
        }
        if(size >= capacity){
            resize();
        }
        for (int i = size; i > index; i--){
            data[i] = data[i - 1];
        }
        data[index] = val;
        size++;
    }
    void erase(size_t index){
        if(index >= size){
            throw std::out_of_range("Error");
        }
        for (int i = index; i < size - 1; i++){
            data[i] = data[i + 1];
        }
        size--;
    }
    SmartArray<T>filter(bool(*predicate)(const T&)) const{
        SmartArray<T> result;
        for (int i = 0; i < size; i++){
            if(predicate(data[i])){
                result.push_back(data[i]);
            }
        }
        return result;
    }
    SmartArray<T>map(T(*transform)(const T&)) const{
        SmartArray<T> result;
        for (int i = 0; i < size; i++){
            result.push_back(transform(data[i]));
        }
        return result;
    }
    class Iterator{
        private:
            T *ptr;
        public:
        Iterator(T* p) : ptr(p){}

        T &operator*() { return *ptr; }

        Iterator& operator++(){
            ptr++;
            return *this;
        }
        Iterator& operator++(int){
            Iterator *temp = *this;
            ptr++;
            return temp;
        }
        bool operator==(const Iterator& other) const {
            return ptr == other.ptr;
        }
        bool operator!=(const Iterator& other) const{
            return ptr != other.ptr;
        }
        
    };
};