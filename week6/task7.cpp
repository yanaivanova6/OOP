#include <iostream>
#include <string>
#include <vector>
#include <fstream>

class Device{
    protected:
        std::string model;
        std::string num;
        double basePrice;
    public:
    Device(std::string m, std::string n, double p) : model(m), num(n), basePrice(p){}
    virtual double getFinalPrice() const = 0;
    virtual void print(std::ostream& os) const {

    }
    virtual Device* clone() const {}
    virtual std::string getType() const = 0;
    virtual ~Device() {}
};