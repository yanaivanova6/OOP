#include <iostream>

template <typename T>
class Maybe {
private:
    T *value;
public:
    Maybe() : value(nullptr) {}
    Maybe(const T& val) : value(new T(val)) {}
    Maybe(const Maybe& other) : value(other.value ? new T(*other.value) : nullptr) {}
    
    Maybe& operator=(const Maybe& other) {
        if (this != &other) {
            delete value;
            value = (other.value ? new T(*other.value) : nullptr);
        }
        return *this;
    }
    
    ~Maybe() { delete value; }

    bool hasValue() const { return value != nullptr; }

    const T& getValue() const {
        if (!value) {
            static T dummy; // Връщаме празен обект при грешка
            return dummy;
        }
        return *value;
    }
};

template<typename U, typename V>
struct Pair {
    U arr1;
    V arr2;
};

template<typename U, typename V>
class Function {
private:
    Pair<U, V>* pairs;
    int capacity;
    int size;

    void resize() {
        int newCap = (capacity == 0) ? 2 : capacity * 2;
        Pair<U, V> *newPairs = new Pair<U, V>[newCap];
        for (int i = 0; i < size; i++) {
            newPairs[i] = pairs[i];
        }
        delete[] pairs;
        pairs = newPairs;
        capacity = newCap;
    }

public:
    Function() : pairs(nullptr), capacity(0), size(0) {}

    // Copy Constructor
    Function(const Function& other) : capacity(other.capacity), size(other.size) {
        if (capacity > 0) {
            pairs = new Pair<U, V>[capacity];
            for (int i = 0; i < size; i++) pairs[i] = other.pairs[i];
        } else pairs = nullptr;
    }

    // Assignment Operator
    Function& operator=(const Function& other) {
        if (this != &other) {
            delete[] pairs;
            size = other.size;
            capacity = other.capacity;
            pairs = (capacity > 0) ? new Pair<U, V>[capacity] : nullptr;
            for (int i = 0; i < size; i++) pairs[i] = other.pairs[i];
        }
        return *this;
    }

    ~Function() { delete[] pairs; }

    void addPair(const U& u, const V& v) {
        for (int i = 0; i < size; i++) {
            if (pairs[i].arr1 == u) { // Внимателно: ползвайте ==
                pairs[i].arr2 = v;
                return;
            }
        }
        if (size >= capacity) resize();
        pairs[size].arr1 = u;
        pairs[size].arr2 = v;
        size++;
    }

    Maybe<V> getValue(const U& u) const {
        for (int i = 0; i < size; i++) {
            if (pairs[i].arr1 == u) return Maybe<V>(pairs[i].arr2);
        }
        return Maybe<V>();
    }

    Maybe<V> operator()(const U& u) const {
        return getValue(u);
    }

    Function& operator+=(const Function& other) {
        for (int i = 0; i < other.size; i++) {
            addPair(other.pairs[i].arr1, other.pairs[i].arr2);
        }
        return *this;
    }

    Function operator+(const Function& other) const {
        Function result(*this);
        result += other;
        return result;
    }

    friend std::ostream &operator<<(std::ostream &os, const Function &f) {
        os << "{";
        for (int i = 0; i < f.size; i++) {
            os << f.pairs[i].arr1 << ": " << f.pairs[i].arr2;
            if (i < f.size - 1) os << ", ";
        }
        os << "}";
        return os;
    }
};

int main() {
    Function<int, const char *> f1;
    f1.addPair(1, "one");
    f1.addPair(2, "two");
    f1.addPair(3, "three");

    std::cout << "F1: " << f1 << std::endl;

    Maybe<const char*> val = f1.getValue(2);
    if (val.hasValue()) {
        std::cout << "Value for key 2 is: " << val.getValue() << std::endl;
    }

    Function<int, const char*> f2;
    f2.addPair(3, "III (Roman)"); 
    f2.addPair(4, "four");

    Function<int, const char*> f3 = f1 + f2;
    std::cout << "F3 (F1 + F2): " << f3 << std::endl;

    return 0;
}