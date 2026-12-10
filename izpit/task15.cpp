#include <iostream>
#include <vector>

class IntSet{
    virtual bool member(int x) const = 0;
    virtual int get(int i) const = 0;
    virtual int size() const = 0;
    bool operator<(IntSet& s) {
        if(this->size() >= s.size()) {
            return false;
        }
        for (int i = 0; i < this->size(); i++){
            if(!s.member(this->get(i))) {
                return false;
            }
        }
        return true;
    }
    bool operator*(const IntSet& s) const {
        for (int i = 0; i < this->size(); ++i) {
            if (s.member(this->get(i))) {
                return true; 
            }
        }
        return false;
    }
};
class IntRange : public IntSet{
    private:
        int start;
        int end;
    public:
    IntRange(int s, int e) : start(s), end(e){}
    bool member(int x) const override{
        return x >= start && x <= end;
    }
    int get(int i)const override{
       return start + i;
    }
    int size() const override{
        return end - start + 1;
    }
};
class ArrayRange : public IntSet{
    private:
        std::vector<int> elements;
        int capacity;
    public:
    ArrayRange(int c) : capacity(c) {}
    bool member(int x) const override{
        for(int num : elements){
            if(num == x){
                return true;
            }
        }
        return false;
    }
    int get(int i) const override{
        return elements[i];
    }
    int size() const override{
        return elements.size();
    }
    bool insert(int x) {
        if(member(x)){
            return true;
        }
        if(elements.size() >= static_cast<int>(capacity)){
            return false;
        }
        elements.push_back(x);
        return false;
    }

};
int main(){
    IntRange r1(2, 5);
    ArrayRange *a1 = new ArrayRange(5);
    a1->insert(2);
    a1->insert(3);
    a1->insert(4);

}