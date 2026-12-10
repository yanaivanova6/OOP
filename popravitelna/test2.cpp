#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

class InvalidSensorDataException : public std::runtime_error {
public:
    explicit InvalidSensorDataException(const std::string& msg) 
        : std::runtime_error("InvalidSensorDataException: " + msg) {}
};

class SensorNotFoundException : public std::runtime_error {
public:
    explicit SensorNotFoundException(const std::string& msg) 
        : std::runtime_error("SensorNotFoundException: " + msg) {}
};

class Sensor{
    protected:
        std::string id;
        std::string location;

    public:
        Sensor(const std::string& i = "", const std::string l = "") : id(i), location(l){
            if(id.empty()){
                throw std::invalid_argument("Empty");
            }
        }
        virtual ~Sensor() = default;

        virtual double readValue() const = 0;
        virtual bool isCritical() const = 0;
        virtual std::string getType() const = 0;

        virtual Sensor *clone() const = 0;

        void print(std::ostream& os) const {
            os << "Id: " << id << "Location: " << location;
        }
        friend std::ostream& operator<<(std::ostream& os, const Sensor& s) {
        s.print(os);
        return os;
    }   
};
class TemperatureSensor : public Sensor {
    private:
        double temperature;
        double maxThreshold;
    public:
    TemperatureSensor(const std::string& i = "", const std::string& l = "", double t, double m) : 
    Sensor(i, l), temperature(t), maxThreshold(m){
        if(temperature < -273.15){
            throw InvalidSensorDataException("Temperature below absolute zero!");
        }
    }
    double readValue() const override {
        return temperature;
    }
    bool isCritical() const override {
        if(temperature > maxThreshold){
            return true;
        }
        return false;
    }
    std::string getType() const override {
        return "TemperatureSensor";
    }
    Sensor* clone() const override {
        return new TemperatureSensor(*this);
    }
};
class PressureSensor : public Sensor {
    private:
        double pressure;
        double maxThreshold;
        double minThreshold;
    public:
    PressureSensor(const std::string& i = "", const std::string& l = "", 
    double p, double max, double min) : Sensor(i, l), pressure(p), maxThreshold(max), minThreshold(min) {
        if(pressure < 0 || minThreshold > maxThreshold){
            throw InvalidSensorDataException("Pressure bellow!");
        }
    }
    double readValue() const override {
        return pressure;
    }
    bool isCritical() const override {
        return pressure < minThreshold || pressure > maxThreshold; 
    }
    std::string getType() const override {
        return "PressureSensor";
    }
    Sensor* clone() const override {
        return new PressureSensor(*this);
    }
};