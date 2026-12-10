#include <iostream>
#include <vector>
#include <string>

class Resource{
    protected:
        std::string title;
        std::string author;
        double price;
    public:
    Resource(std::string t, std::string a, double p) : title(t), author(a), price(p){}
    virtual double getPrice() const{
        return price;
    }
    virtual void print() const{
        std::cout << "Title: " << title << "Author: " << author << "Price: " << price << std::endl;
    }
    virtual Resource *clone() const = 0;
    virtual ~Resource() {}
};
class EBook : public Resource{
    int pageCount;
    public:
    EBook(std::string t, std::string a, double p, int c) : Resource(t, a, p), pageCount(c){}
    double getPrice() const override{
        return price + (pageCount * 0.01);
    }
    void print() const override{
        std::cout << "EBook: " << title << author << price << pageCount;
    }
    Resource* clone() const override {
        return new EBook(*this);
    }
};
class AudioBook : public Resource{
    double minutes;
    public: 
    AudioBook(std::string t, std::string a, double p, double m) : Resource(t, a, p), minutes(m){}
    double getPrice() const override{
        return price + (minutes * 0.05);
    }
    void print() const override{
         std::cout << "Audio book: " << title << author << price << minutes;
    }
    Resource* clone() const override{
        return new AudioBook(*this);
    }
};
class Library{
    std::vector<Resource*> data;

    void copy(const Library& other){
        for(Resource* r : other.data){
            this->data.push_back(r->clone());
        }
    }
    void destruct(){
        for(Resource* r : data){
            delete r;
        }
        data.clear();
    }
public:
        Library() = default;
        ~Library(){
            destruct();
        }
        Library(const Library& other){
            copy(other);
        }
        Library& operator=(const Library& other){
            if(this != &other){
                destruct();
                copy(other);
            }
            return *this;
        }
        void addResource(const Resource& r){
            data.push_back(r.clone());
        }
        void printAll() const{
            for(auto r : data)
                r->print();
        }
};
int main() {
    Library myLib;

    myLib.addResource(EBook("Harry Potter", "J.K. Rowling", 12.2, 300));
    myLib.addResource(AudioBook("The Teacher", "Freida McFadden", 5.8, 60));

    std::cout << "--- Original Library ---" << std::endl;
    myLib.printAll();

    Library copyLib = myLib; 
    std::cout << "\n--- Copy Library ---" << std::endl;
    copyLib.printAll();

    return 0;
}