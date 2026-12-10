#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <algorithm>

class AudioExecutionException : public std::runtime_error{
    public:
    explicit AudioExecutionException(const std::string& msg) : std::runtime_error(msg){}
};

class AudioEffect{
    protected:
        std::string unique_name;
    public:
        AudioEffect(const std::string &u = "") : unique_name(u){}
        virtual ~AudioEffect() = default;
        virtual AudioEffect *clone() const = 0;
        virtual int getTotalLatency() const = 0;
        virtual std::vector<double> getLatencyProfile() const = 0;
        virtual double getMemoryUsage() const = 0;

        virtual void print(std::ostream& os) const {
        os << "Name: \"" << unique_name 
           << "\" | Latency: " << getTotalLatency() 
           << "ms | Memory: " << getMemoryUsage() << "MB";
    }

    friend std::ostream& operator<<(std::ostream& os, const AudioEffect& effect) {
        effect.print(os);
        return os;
    }

    // Оператор ==
    virtual bool operator==(const AudioEffect& other) const {
        return unique_name == other.unique_name &&
               getTotalLatency() == other.getTotalLatency() &&
               getMemoryUsage() == other.getMemoryUsage();
    }
};
class SimpleEffect : public AudioEffect{
    private:
        double latency;
        double level;
    public:
    SimpleEffect(const std::string& u = " ", double l = 0.0, double lev = 0.0) : AudioEffect(u), latency(l), level(lev){}
    int getTotalLatency() const override {
        return latency;
    }
    double getMemoryUsage() const override{
        return level;
    }
    std::vector<double> getLatencyProfile() const override{
        return std::vector<double>(latency, 1);
    }
    AudioEffect* clone() const override {
        return new SimpleEffect(*this);
    }
};
class CompositeEffect : public AudioEffect{
    protected:
        std::vector<AudioEffect *> effects;
        void clear(){
            for(AudioEffect* e : effects){
                delete e;
            }
            effects.clear();
        }
        void copyFrom(const CompositeEffect& other){
            for(const AudioEffect* e : other.effects){
                effects.push_back(e->clone());
            }
        }
    public:
    CompositeEffect(const std::string& u = "") : AudioEffect(u){}
    void addEffect(const AudioEffect& e) {
        effects.push_back(e.clone());
    }

    CompositeEffect& operator+=(const AudioEffect& e) {
        addEffect(e);
        return *this; 
    }
    ~CompositeEffect() {
        clear();
    }
    CompositeEffect(const CompositeEffect& other){
        copyFrom(other);
    }
    CompositeEffect& operator=(const CompositeEffect& other){
        if(this != &other){
            clear();
            copyFrom(other);
        }
        return *this;
    }
    CompositeEffect(CompositeEffect&& other) noexcept{
        this->effects = other.effects;
        other.effects.clear();
    }
    CompositeEffect& operator=(CompositeEffect&& other) noexcept {
        if(this != &other){
            clear();
            this->effects = other.effects;
            other.effects.clear();
        }
        return *this;
    }
    int getTotalLatency() const override {
        int total = 0;
        for(const AudioEffect* e : effects){
            total += e->getTotalLatency();
        }
        return total;
    }
    double getMemoryUsage() const override {
        int totalUse = 0;
        for(const AudioEffect* e : effects){
            totalUse += e->getMemoryUsage();
        }
        return totalUse;
    }
};
class ParallelEffect : public CompositeEffect{
    public:
    ParallelEffect(const std::string& u) : CompositeEffect(u){}
   
    int getTotalLatency() const override {
        if(effects.empty()) return 0;
        int totalMax = 0;
        for(const AudioEffect* e : effects){
            totalMax = std::max(totalMax, e->getTotalLatency());
        }
        return totalMax;
    }
    double getMemoryUsage() const override {
        double result = 0.0;
        for(const AudioEffect* e : effects){
            result += e->getMemoryUsage();
        }
        return result;
    }
    std::vector<double> getLatencyProfile() const override {
        if(effects.empty()) return {};

        int maxLen = getTotalLatency();
        std::vector<double> result(maxLen, 0.0);

        for(const AudioEffect* e : effects){
            std::vector<double> moments = e->getLatencyProfile();
            for (int i = 0; i < moments.size(); i++){
                result[i] += moments[i];
            }
        }
        return result;
    }
    AudioEffect* clone() const override {
        return new ParallelEffect(*this);
    }
};
class SerialEffect : public CompositeEffect{
    public:
    SerialEffect(const std::string& u) : CompositeEffect(u){}
    AudioEffect* clone() const override {
        return new SerialEffect(*this);
    }
    int getTotalLatency() const override{
        int total = 0;
        for(AudioEffect* e : effects){
            total += e->getTotalLatency();
        }
        return total;
    }
    double getMemoryUsage() const override {
        double total = 0.0;
        for(AudioEffect* e : effects){
            total += e->getMemoryUsage();
        }
        return total;
    }
    std::vector<double> getLatencyProfile() const override {
        std::vector<double> result;
        for(const AudioEffect* e : effects)  {
            std::vector<double> moments = e->getLatencyProfile();
            result.insert(result.end(), moments.begin(), moments.end());
        }
        return result;
    }    
};
class AudioRack {
    public:
    std::vector<AudioEffect*> rack;

    void clear() {
        for (AudioEffect* e : rack) delete e;
        rack.clear();
    }
    AudioRack() = default;
    ~AudioRack() { clear(); }

    AudioRack& operator+=(const AudioEffect& e) {
        rack.push_back(e.clone());
        return *this;
    }

    void printRack() const {
        std::cout << "=== AUDIO RACK CONTENTS ===\n";
        for (const auto* e : rack) {
            std::cout << *e << "\n";
        }
    }
};

int main() {
    try {
        AudioRack myRack;

        SimpleEffect eq("EQ", 5, 2.5);
        SimpleEffect comp("Compressor", 10, 4.0);

        ParallelEffect parallelSpace("Reverb + Delay Space");
        parallelSpace += SimpleEffect("Reverb", 50, 15.0);
        parallelSpace += SimpleEffect("Delay", 30, 8.0);

        SerialEffect mainChain("Main Vocal Chain");
        mainChain += eq;
        mainChain += comp;
        mainChain += parallelSpace;

        myRack += mainChain;
        myRack.printRack();

        std::cout << "\nTotal latency: " << mainChain.getTotalLatency() << " ms\n";
        std::cout << "Total memory: " << mainChain.getMemoryUsage() << " MB\n";

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}