#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
class Dish{
private:
    std::string name;
    double price;
    double quantity;
    int calories;
public:
    Dish(std::string n = " ", double p = 0.0, double q = 0.0, int c = 0) : 
    name(n), price(p), quantity(q), calories(c){}
    std::string getName() const { return name; }
    double getPrice() const { return price; }
    double getQuantity() const { return quantity; }
    int getCalories() const { return calories; }

    bool operator<(const Dish& other){
        double ratio = price / quantity;
        double otherRatio = other.price / other.quantity;

        if(std::abs(ratio - otherRatio) > 0.0001){
            return ratio < otherRatio;
        }
        return calories < other.calories;
    }
    friend std::ostream& operator<<(std::ostream& os, const Dish& d) {
        os << d.name << "  " << d.price << " lv, " << d.quantity << "g, " << d.calories << " kcal ";
        return os;
    }
};
class Menu{
private:
    Dish* dishes;
    int count;

    void copyFrom(const Menu& other){
        count = other.count;
        dishes = new Dish[count];
        for (int i = 0; i < count; i++){
            dishes[i] = other.dishes[i];
        }
    } 
    void free(){
        delete[] dishes;
    }
public: 
    Menu() : dishes(nullptr), count(0){}
    ~Menu() { free();  }
    Menu(const Menu& other){
        copyFrom(other);
    }
    Menu& operator=(const Menu& other){
        if(this != &other){
            free();
            copyFrom(other);
        }
        return *this;
    }
    void addDish(const Dish& d){
        for (int i = 0; i < count; i++){
            if(dishes[i].getName() == d.getName()) return;
        }
        Dish *newArr = new Dish[count + 1];
        for (int i = 0; i < count; i++){
            newArr[i] = dishes[i];
        }
        newArr[count] = d;

        delete[] dishes;
        dishes = newArr;
        count++;
    }


};