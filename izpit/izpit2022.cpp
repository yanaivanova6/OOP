#include <iostream>
#include <string>
#include <cstring>

class AirTravel{
    protected:
    char *flightNum;
    int duration;
    public: 
    AirTravel(const char* fNum = "", int dur = 0) : duration(dur){
        flightNum = new char[strlen(fNum) + 1];
        strcpy(flightNum, fNum);
    }
    AirTravel(const AirTravel& other){
        flightNum = new char[strlen(other.flightNum) + 1];
        strcpy(flightNum, other.flightNum);
        duration = other.duration;
    }
    ~AirTravel(){
        delete[] flightNum;
    }
    AirTravel& operator=(const AirTravel& other){
        if(this != &other){
            delete[] flightNum;
            flightNum = new char[strlen(other.flightNum) + 1];
            strcpy(flightNum, other.flightNum);
            duration = other.duration;
        }
        return *this;
    }
    int getAirDuration() const {
        return duration;
    }

};
class CarTravel {
    protected:
        int regNum[4];
        int distance;
        int duration;
    public: 
    CarTravel(const int rNum[4] = nullptr, int dist = 0, int dur = 0) : distance(dist), duration(dur){
        if(rNum != nullptr){
            for (int i = 0; i < 4; i++){
                regNum[i] = rNum[i];
            }
        } else {
            for (int i = 0; i < 4; i++){
                regNum[i] = 0;
            }
        }
    }
    virtual ~CarTravel() = default;
    int getCarDuration() const{
        return duration;
    }
};
class CombinedTrip : public AirTravel, public CarTravel{
    private:
    char** destinations;
    size_t destCount;
    int freeTime;
    public:
        CombinedTrip(const char *fNum, int airDur, const int cReg[4], int cDist, 
            int carDur, const char **dest, size_t dCount, int fTime)
            : AirTravel(fNum, airDur), CarTravel(cReg, cDist, carDur), destCount(dCount), freeTime(fTime){
            destinations = new char *[destCount];
            for (size_t i = 0; i < destCount; i++) {
                destinations[i] = new char[strlen(dest[i]) + 1];
                strcpy(destinations[i], dest[i]);
            }
        }
        CombinedTrip(const CombinedTrip& other) : AirTravel(other), CarTravel(other){
            destCount = other.destCount;
            freeTime = other.freeTime;

            destinations = new char *[destCount];
            for (size_t i = 0; i < destCount; i++){
                destinations[i] = new char[strlen(other.destinations[i]) + 1];
                strcpy(destinations[i], other.destinations[i]);
            }
        }
        ~CombinedTrip() {
            for (size_t i = 0; i < destCount; i++){
                delete[] destinations[i];
            }
            delete[] destinations;
        }
        CombinedTrip& operator=(const CombinedTrip& other){
            if(this != &other){
                for (size_t i = 0; i < destCount; i++){
                    delete[] destinations[i];
                }
                delete[] destinations;

                destCount = other.destCount;
                freeTime = other.freeTime;

                destinations = new char *[destCount];
                for (size_t i = 0; i < destCount; i++){
                destinations[i] = new char[strlen(other.destinations[i]) + 1];
                strcpy(destinations[i], other.destinations[i]);
                 }
            }
            return *this;
    }
    int getDuration() const {
        return getAirDuration() + getCarDuration() + freeTime;
    }
    void print() const{
        std::cout << "Plane info: " << "\n";
        std::cout << "FlightNumber: " << flightNum << "\n";
        std::cout << "Flight Duration: " << getAirDuration() << "\n";

        std::cout << "Car info: " << "\n";
        std::cout << "Reg number: ";
        for (int i = 0; i < 4; ++i) std::cout << regNum[i];
        std::cout << "Distance: " << distance << "\n";
        std::cout << "Duration: " << getCarDuration() << "\n";
        std::cout << "Visited destinations:\n";
        for (size_t i = 0; i < destCount; ++i) {
            std::cout << "  " << i + 1 << ". " << destinations[i] << "\n";
        }
        std::cout << "---------------------------------------------------\n";
        std::cout << "Duration of the combined trip: " << getDuration() << " minutes (" 
                  << getDuration() / 60.0 << " hours)\n";
    }
};
int main() {
    
    int carRegistration[4] = { 1, 2, 3, 4}; 
    
    
    const char* sampleDestinations[] = {
        "Eiffel Tower", 
        "The louvre", 
        "Versaillie"
    };
    size_t destinationsCount = 3;

    CombinedTrip trip("FB431", 150, carRegistration, 240, 180, sampleDestinations, destinationsCount, 90);

    trip.print();

    return 0;
}


