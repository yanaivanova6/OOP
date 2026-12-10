#include <iostream>
#include <string>
#include <vector>

class Dish{
    private:
        std::string name;
        double price;
        size_t quantity;
        int calories;
    public:
    Dish(const std::string& n = " ", double p = 0.0, size_t q = 0, int c = 0) : 
    name(n), price(p), quantity(q), calories(c){}

    std::string getName() const { return name; }
    double getPrice() const { return price; }
    size_t getQuantity() const { return quantity; }
    int getCalories() const { return calories; }
    
    double getPriceToQuantity() const {
        return price / quantity;
    }
    bool operator<(const Dish& other) const {
        double ratio = getPriceToQuantity();
        double ratioOther = other.getPriceToQuantity();

        if(ratio != ratioOther){
            return ratio < ratioOther;
        }
        return calories < other.calories;
        
    }
    friend std::ostream& operator<<(std::ostream& os, const Dish& d){
        os << "Dish: " << d.name << "Price: " << d.price << "Quantity: " << d.quantity << "Calories: " << d.calories;
        return os;
    }
    friend std::istream& operator>>(std::istream& is, Dish& d){
        std::cout << "Enter name: "; is >> d.name;
        std::cout << "Enter price: "; is >> d.price;
        std::cout << "Enter quantuty: "; is >> d.quantity;
        std::cout << "Enter calories: "; is >> d.calories;
        return is;
    }
};
class Menu{
    Dish *dishes;
    int size;
    int capacity;

    void resize(){
        capacity = (capacity == 0) ? 2 : capacity * 2;
        Dish *newDishes = new Dish[capacity];
        for (size_t i = 0; i < size; i++){
            newDishes[i] = dishes[i];
        }
        delete[] dishes;
        dishes = newDishes;
    }
    public:
    Menu() : dishes(nullptr), size(0), capacity(0){}
    Menu(const Menu& other){
        size = other.size;
        capacity = other.capacity;
        dishes = new Dish[capacity];
        for (size_t i = 0; i < size; i++){
            dishes[i] = other.dishes[i];
        }
    }
    Menu& operator=(const Menu& other){
        if(this != &other){
            delete[] dishes;
            size = other.size;
            capacity = other.capacity;
            dishes = new Dish[capacity];
            for (size_t i = 0; i < size; i++){
                dishes[i] = other.dishes[i];
            }
            return *this;
        }
    }
    ~Menu(){
        delete[] dishes;
    }
    int getSize() const { return size; }

    const Dish* getDishByName(const std::string& name) const{
        for (size_t i = 0; i < size; i++){
            if(dishes[i].getName() == name){
                return &dishes[i];
            }
        }
        return nullptr;
    }
    bool addDish(const Dish& d){
        if(size >= capacity){
            resize();
        }
        dishes[size++] = d;
        return true;
    }
    
    bool removeDish(const std::string& name) {
        for (size_t i = 0; i < size; ++i) {
            if (dishes[i].getName() == name) {
                for (size_t j = i; j < size - 1; ++j) {
                    dishes[j] = dishes[j + 1];
                }
                --size;
                return true;
            }
        }
        return false;
    }
};
