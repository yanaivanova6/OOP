#include <iostream>
#include <vector>
class IntSet{
    public:
    virtual ~IntSet() = default;
    virtual bool member(int x) const = 0;

    virtual IntSet *clone() const = 0;
    virtual int get(int i) const = 0;
    virtual int size() const = 0;

    bool operator<(const IntSet& other) const {
        if(this->size() >= other.size()){
            return false;
        }
        return true;
    }
    bool operator*(const IntSet& s) const {
        for (int i = 0; i < this->size(); i++){
            if(s.member(this->get(i))){
                return true;
            }
        }
        return false;
    }
};
class IntRange : public IntSet {
    
}