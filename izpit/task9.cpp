#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

class DeliveryItem {
    protected:
        std::string tracking_number;
    public:
        DeliveryItem(const std::string& num) : tracking_number(num){}
        virtual double getWeight() const = 0;
        virtual DeliveryItem *clone() const = 0;
        virtual ~DeliveryItem() = default;
};
class StandartPackage : public DeliveryItem{
    protected:
        double weight;
    public:
    StandartPackage(const std::string& num, double w) : DeliveryItem(num), weight(w){}
    double getWeight() const override {
        return weight;
    }
    DeliveryItem* clone() const override {
        return new StandartPackage(*this);
    }
};
class FragilePackage : public StandartPackage{
    public:
    FragilePackage(const std::string& num, double w) : StandartPackage(num, w){}
    double getWeight() const override {
        return weight + 3.5;
    }
    DeliveryItem *clone() const override {
        return new FragilePackage(*this);
    }
};
class CargoContainer : public DeliveryItem{
    private:
        std::vector<DeliveryItem *> items;
    public:
    CargoContainer(const std::string& num) : DeliveryItem(num){}
    ~CargoContainer() override {
        for(DeliveryItem* i : items){
            delete i;
        }
    }
    CargoContainer(const CargoContainer &other): DeliveryItem(other.tracking_number){
        for(DeliveryItem* i : other.items){
            this->items.push_back(i->clone());
        }
    }
    CargoContainer& operator=(const CargoContainer& other){
        if(this != &other){
            for(DeliveryItem* i : items){
            delete i;
        }
        this->tracking_number = other.tracking_number;
        for(DeliveryItem* i : other.items){
            this->items.push_back(i->clone());
        }

        }
        return *this;
    }
    CargoContainer(CargoContainer&& other) noexcept : DeliveryItem(other.tracking_number){
        this->items = other.items;
        other.items.clear();
        }
    CargoContainer& operator=(CargoContainer&& other) noexcept{
        if(this != &other){
            for(DeliveryItem* i : items){
            delete i;
        }
        items.clear();
        }
        this->tracking_number = other.tracking_number;
        this->items = other.items;

        other.items.clear();
    }

    DeliveryItem* clone() const override {
        return new CargoContainer(*this);
    }
    double getWeight() const override {
        double total = 0.0;
        for(DeliveryItem* i : items){
            total += i->getWeight();
        }
        return total;
    }
    void loadItem(DeliveryItem* item){
        if(item != nullptr){
            items.push_back(item->clone());
        }
    }
    DeliveryItem* getItem(size_t index) const{
        if (index >= items.size()){
            throw std::out_of_range("Invalid");
        }
        return items[index];
    }

};
int main(){
    try{
        CargoContainer truck1("CB_2829_KN");

        StandartPackage *p1 = new StandartPackage("SHEIN", 5.2);
        FragilePackage *p2 = new FragilePackage("CAR", 20.1);

        truck1.loadItem(p1);
        truck1.loadItem(p2);

        CargoContainer* smallBox = new CargoContainer("BOX_LOCAL_99");
        smallBox->loadItem(new StandartPackage("PKG_SHIRT_303", 1.2));
        
    
        truck1.loadItem(smallBox);
        delete p1;
        delete p2;
        delete smallBox;

        std::cout << "Transport container: " << truck1.getWeight();
        truck1.getItem(10);
    }

    catch (const std::out_of_range& e) {
        std::cerr << "\n[ПРИХВАНАТО ИЗКЛЮЧЕНИЕ]: " << e.what() << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Друга системна грешка: " << e.what() << std::endl;
    }
    return 0;
}