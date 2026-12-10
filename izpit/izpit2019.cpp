#include <iostream>
#include <string>

enum class MeatType
{
    Chicken,
    Beef,
    Duck,
    Pork

};

class Dish{
    protected:
    std::string ingredientsName[100];
    size_t ingredientsCount;
    int cookTime;
    public:
    Dish(std::string* ingredients = nullptr, size_t count = 0, int time = 0) 
    : ingredientsCount(count), cookTime(time){
        if(ingredients != nullptr && count <= 100){
            for (size_t i = 0; i < count; i++){
                ingredientsName[i] = ingredients[i];
            }
        }
    }
    virtual ~Dish() = default;
    virtual void print() const{
       std::cout << "Време за приготвяне: " << cookTime << " минути\n";
        std::cout << "Продукти (" << ingredientsCount << "): ";
        for (size_t i = 0; i < ingredientsCount; ++i) {
            std::cout << ingredientsName[i] << (i == ingredientsCount - 1 ? "" : ", ");
        }
        std::cout << "\n";
    }
};
class MeatDish :  public Dish{
    private:
        MeatType meat;

        std::string getName() const{
            switch(meat) {
                case MeatType::Chicken: return "chicken";
                case MeatType::Beef:return "beef";
                case MeatType::Pork:return "pork";
                case MeatType::Duck:return "duck";
                default: return "unknown";
            }
        }
    public:
        MeatDish(std::string *ingredients = nullptr, size_t count = 0,
        int time = 0, MeatType meatType = MeatType::Chicken) : Dish(ingredients, count, time), meat(meatType){}
        void print() const override{
            std::cout << "Meat Dish: " << std::endl;
            std::cout << "Meat type: " << getName() << std::endl;
            Dish::print();
        }
};
class Seafood : public Dish{
    private:
        std::string seafood;
    public:
        Seafood(std::string *ingredients = nullptr, size_t count = 0, 
        int time = 0, const std::string& seafoodType = "") : Dish(ingredients, count, time), seafood(seafoodType){}
        void print() const override{
            std::cout << "Seafood dish: " << std::endl;
            std::cout << "Seafood type: " << seafood << std::endl;
            Dish::print();
        }
};
class SurfAndTurf : public MeatDish, public Seafood{
    public:
    SurfAndTurf(std::string* meatIngredients, size_t meatCount, int meatTime, MeatType meatType,
    std::string* seafoodIngredients, size_t seaCount, int seaTime, const std::string& seafoodType) : 
    MeatDish(meatIngredients, meatCount, meatTime, meatType), 
    Seafood(seafoodIngredients, seaCount, seaTime, seafoodType){}

    void print() const {
        std::cout << "___ SURF AND TURF ___ " << std::endl;
        std::cout << " MEAT DISH: " << std::endl;
        MeatDish::print();

        std::cout << " SEAFOOD DISH: " << std::endl;
        Seafood::print();
    }

};
int main(){
    std::string Dish1[] = {"beef", "garlic", "oregano"};
    std::string Dish2[] = {"shrimp", "lemon", "wine"};

    SurfAndTurf speacialty(Dish1, 3, 20, MeatType::Beef, Dish2, 3, 15, "Shrimps");

    speacialty.print();
}
