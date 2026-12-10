#include <iostream>
#include <string>
#include <fstream>

class Vehicle{
    protected:
        std::string registrationNumber;
        std::string brand;
        double baseTax;
    public:
    Vehicle(std::string num, std::string b, double t) : registrationNumber(num), brand(b), baseTax(t){}
    virtual double calculateTax() const = 0;
    virtual void print(std::ostream &os) const {
        os << "Reg. Num: " << registrationNumber << "Brand: " << brand << "BaseTax: " << baseTax;
    }
    friend std::ostream& operator<<(std::ostream& os, const Vehicle& v){
        v.print(os);
        return os;
    }
    virtual Vehicle *clone() const = 0;
    virtual ~Vehicle() {}
    std::string getRegNum() const{
        return registrationNumber;
    }
};
class Car : public Vehicle{
    private:
        int horsepower;
    public:
    Car(std::string num, std::string b, double t, int h) : Vehicle(num, b, t), horsepower(h){}
    double calculateTax() const override{
        return baseTax + (horsepower * 0.2);
    }
    void print(std::ostream& os) const override{
        Vehicle::print(os);
        os << "Horsepower: " << horsepower;
    }
    Vehicle* clone() const{
        return new Car(*this);
    }
};
class Truck : public Vehicle{
    private:
        double playload;
    public: 
    Truck(std::string num, std::string b, double t, double p) : Vehicle(num, b, t), playload(p) {}
    double calculateTax() const override{
        return baseTax + (playload * 50);
    }
    void print(std::ostream& os) const override{
        Vehicle::print(os);
        os << "Playload: " << playload;
    }
    Vehicle* clone() const{
        return new Truck(*this);
    }
};
class Bus : public Vehicle{
    private:
        int numberOfSeats;
    public:
    Bus(std::string num, std::string b, double t, int s) : Vehicle(num, b, t), numberOfSeats(s) {}
    double calculateTax() const override{
        if(numberOfSeats < 20) {
            return baseTax * 0.90;
        } else {
            return baseTax;
        }
    }
    void print(std::ostream& os) const override{
        Vehicle::print(os);
        os << "Number of seats: " << numberOfSeats;
    }
    Vehicle* clone() const{
        return new Bus(*this);
    }
};
class Fleet{
    private:
        Vehicle **vehicles;
        int capacity;
        int size;

        void copy(const Fleet& other){
            size = other.size;
            capacity = other.capacity;
            vehicles = new Vehicle *[capacity];
            for (int i = 0; i < size; i++){
                vehicles[i] = other.vehicles[i]->clone();
            }
        }
        void resize(){
            capacity *= 2;
            Vehicle **newData = new Vehicle *[capacity];
            for (int i = 0; i < size; i++){
                newData[i] = vehicles[i];
            }
            delete[] vehicles;
            vehicles = newData;
        }
        void destroy() {
            for (int i = 0; i < size; i++){
                delete vehicles[i];
            }
            delete[] vehicles;
        }
    public:
    Fleet(int cap = 20) : size(0), capacity(20){
        vehicles = new Vehicle *[capacity];
    }
    ~Fleet() {
        destroy();
    }
    Fleet(const Fleet& other){
        copy(other);
    }
    Fleet& operator=(const Fleet& other){
        if(this != &other){
            destroy();
            copy(other);
        }
        return *this;
    }
    void addVehicles(const Vehicle& v) {
        if(size == capacity)
            resize();
        vehicles[size++] = v.clone();
    }
    void removeVehicle(const char* regNum){
        for (int i = 0; i < size; i++) {
            if (vehicles[i]->getRegNum() == regNum) {
                delete vehicles[i]; 
                vehicles[i] = vehicles[size - 1];
                size--;
                std::cout << "Vehicle " << regNum << " removed.\n";
                return;
            }
        }
        std::cout << "Vehicle not found.\n";
    }
    double calculateTotalTaxes() const{
        double total = 0;
        for (int i = 0; i < size; i++){
            total += vehicles[i]->calculateTax();
        }
        return total;
    }
    void saveToFiles(const char* filename){
        std::ofstream outFile(filename);
        if(!outFile){
            std::cout << "Error" << std::endl;
            return;
        }
        for (int i = 0; i < size; i++){
            vehicles[i]->print(outFile);
            outFile << "Total Tax: " << vehicles[i]->calculateTax() << std::endl;
        }
        outFile.close();
        std::cout << "Report saved to " << filename << std::endl;
    }

};
int main(){
    Fleet myFleet;
    myFleet.addVehicles(Car("CB1234AB", "BMW", 150, 184));
    myFleet.addVehicles(Truck("PB5678KH", "Volvo", 500, 10.5));
    myFleet.addVehicles(Bus("CA0001PP", "Mercedes", 300, 25));
    myFleet.addVehicles(Bus("TX8888XX", "Isuzu", 200, 15));

    std::cout << "--- Initial Fleet Info ---\n";
    std::cout << "Total Taxes: " << myFleet.calculateTotalTaxes() << " BGN\n\n";

    std::cout << "--- Testing Deep Copy ---\n";
    Fleet copyFleet = myFleet; 
    copyFleet.removeVehicle("CB1234AB");

    std::cout << "Original Fleet taxes: " << myFleet.calculateTotalTaxes() << "\n";
    std::cout << "Copy Fleet taxes: " << copyFleet.calculateTotalTaxes() << "\n\n";

    myFleet.saveToFiles("fleet_report.txt");

    return 0;

}
