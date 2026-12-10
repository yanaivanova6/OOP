#include <iostream>
#include <cstring>
class String{
    private:
        char *data;
        int size;
    public:
    String() : size(0){
        data = new char[1];
        data[0] = '\0';
    }
    String(const char* s) {
        if (s == nullptr) {
            size = 0;
            data = new char[1];
            data[0] = '\0';
        } else {
            size = strlen(s);
            data = new char[size + 1];
            strcpy(data, s);
        }
    }
    ~String(){
        delete[] data;
    }
    String(const String& other){
        size = other.size;
        data = new char[size + 1];
        strcpy(data, other.data);
    }
    String& operator=(const String& other){
        if(this != &other){
            delete[] data;
            size = other.size;
            data = new char[size + 1];
            strcpy(data, other.data);
        }
        return *this;
    }
    char &operator[](size_t index) { return data[index]; }
    const char &operator[](size_t index) const { return data[index]; }

    String& operator+=(const String& other){
        size_t newSize = size + other.size;
        char *newData = new char[newSize + 1];

        strcpy(newData, data);
        strcat(newData, other.data);

        delete[] data;
        data = newData;
        size = newSize;

        return *this;
    }
    String operator+(const String& other) const{
        String result(*this);
        result += other;
        return result;
    }
    bool operator==(const String& other) const {
        return strcmp(data, other.data) == 0;
    }
    bool operator<(const String& other) const {
        return strcmp(data, other.data) < 0;
    }
    friend std::ostream& operator<<(std::ostream& os, const String& str){
        os << str.data;
        return os;
    }
    friend std::istream& operator>>(std::istream& is, String& str){
        char buffer[256];
        is >> buffer;
        str = String(buffer);
        return is;
    }
};
int main() {
    String a("Hello");
    String b(" World");
    
    String c = a + b;
    std::cout << "Concatenation: " << c << std::endl; // Hello World
    
    std::cout << "First char: " << c[0] << std::endl; // H
    
    c[0] = 'h';
    std::cout << "Modified: " << c << std::endl;     // hello World
    
    if (a < b) {
        std::cout << "a is lexicographically smaller than b" << std::endl;
    }

    return 0;
}