#include <iostream>
#include <cstring>

class String{
    private:
        char *data;
        int lenght;

        void free(){
            delete[] data;
        }
        void copy(const char* str) {
            if(!str){
                lenght = 0;
                data = new char[1];
                data[0] = '\0';
                return;
            }
            lenght = std::strlen(str);
            data = new char[lenght + 1];
            std::strcpy(data, str);
        }
    public:
    String(const char* str = ""){
        copy(str);
    }
    ~String() {
        free();
    }
    String(const String& other){
        copy(other.data);
    }
    String& operator=(const String& other){
        if(this != &other){
            free();
            copy(other.data);
        }
        return *this;
    }
    bool empty() const{
        return lenght == 0;
    }
    int size() {
        return lenght;
    }
    void copyFrom(String& dest, size_t count) const{
        if(count > lenght){
            count = lenght;
        }
        delete[] dest.data;
        dest.lenght = count;
        dest.data = new char[count + 1];

        for (size_t i = 0; i < count; i++){
            dest.data[i] = data[i];
        }
        dest.data[count] = '\0';
    }

};