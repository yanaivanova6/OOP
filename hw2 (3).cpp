#include <iostream>
#include <fstream>
#include <vector>
#include <string>

template<typename T>
class Set {
public:
    virtual bool contains(const T& elem) const = 0;
    virtual void serialize(std::ostream& out) const = 0;
    virtual void deserialize(std::istream& in) = 0;
    virtual Set<T>* clone() const = 0;
    virtual ~Set() {}
};

template<typename T>
class FiniteSet : public Set<T> {
    std::vector<T> elements;
public:
    FiniteSet(const std::string& filename) {
        std::ifstream file(filename);
        T val;
        while (file >> val) {
            elements.push_back(val);
        }
    }

    bool contains(const T& elem) const override {
        for (size_t i = 0; i < elements.size(); i++)
            if (elements[i] == elem) return true;
        return false;
    }

    void serialize(std::ostream& out) const override {
        out << "FiniteSet { ";
        for (size_t i = 0; i < elements.size(); i++)
            out << elements[i] << " ";
        out << "}\n";
    }

    void deserialize(std::istream& in) override {
        elements.clear();
        std::string tag;
        in >> tag; 
        in >> tag; 
        T val;
        while (in >> val) {
            if (in.peek() == '}') break;
            elements.push_back(val);
        }
        in >> tag; 
    }

    Set<T>* clone() const override {
        return new FiniteSet<T>(*this);
    }
};

template<typename T>
class BiggerSet : public Set<T> {
    std::vector<T> elements;
    T threshold;
public:
    BiggerSet(const std::string& filename, const T& t) : threshold(t) {
        std::ifstream file(filename);
        T val;
        while (file >> val) {
            elements.push_back(val);
        }
    }

    bool contains(const T& elem) const override {
        for (size_t i = 0; i < elements.size(); i++)
            if (elements[i] == elem && elements[i] > threshold) return true;
        return false;
    }

    void serialize(std::ostream& out) const override {
        out << "BiggerSet > " << threshold << " { ";
        for (size_t i = 0; i < elements.size(); i++)
            out << elements[i] << " ";
        out << "}\n";
    }

    void deserialize(std::istream& in) override {
        elements.clear();
        std::string tag;
        in >> tag; 
        in >> tag;
        in >> threshold;
        in >> tag; 
        T val;
        while (in >> val) {
            if (in.peek() == '}') break;
            elements.push_back(val);
        }
        in >> tag; 
    }

    Set<T>* clone() const override {
        return new BiggerSet<T>(*this);
    }
};

template<typename T>
class UnionSet : public Set<T> {
    std::vector<Set<T>*> sets;
public:
    UnionSet(const std::vector<Set<T>*>& input) {
        for (size_t i = 0; i < input.size(); i++)
            sets.push_back(input[i]->clone());
    }

    ~UnionSet() {
        for (size_t i = 0; i < sets.size(); i++)
            delete sets[i];
    }

    bool contains(const T& elem) const override {
        for (size_t i = 0; i < sets.size(); i++)
            if (sets[i]->contains(elem)) return true;
        return false;
    }

    void serialize(std::ostream& out) const override {
        out << "UnionSet {\n";
        for (size_t i = 0; i < sets.size(); i++)
            sets[i]->serialize(out);
        out << "}\n";
    }

    void deserialize(std::istream& in) override {
        std::cerr << "UnionSet::deserialize not implemented.\n";
    }

    Set<T>* clone() const override {
        return new UnionSet<T>(*this);
    }
};

template<typename T>
class IntersectionSet : public Set<T> {
    std::vector<Set<T>*> sets;
public:
    IntersectionSet(const std::vector<Set<T>*>& input) {
        for (size_t i = 0; i < input.size(); i++)
            sets.push_back(input[i]->clone());
    }

    ~IntersectionSet() {
        for (size_t i = 0; i < sets.size(); i++)
            delete sets[i];
    }

    bool contains(const T& elem) const override {
        for (size_t i = 0; i < sets.size(); i++)
            if (!sets[i]->contains(elem)) return false;
        return true;
    }

    void serialize(std::ostream& out) const override {
        out << "IntersectionSet {\n";
        for (size_t i = 0; i < sets.size(); i++)
            sets[i]->serialize(out);
        out << "}\n";
    }

    void deserialize(std::istream& in) override {
        std::cerr << "IntersectionSet::deserialize not implemented.\n";
    }

    Set<T>* clone() const override {
        return new IntersectionSet<T>(*this);
    }
};

template<typename T>
class DifferenceSet : public Set<T> {
    Set<T>* left;
    Set<T>* right;
public:
    DifferenceSet(Set<T>* a, Set<T>* b) {
        left = a->clone();
        right = b->clone();
    }

    ~DifferenceSet() {
        delete left;
        delete right;
    }

    bool contains(const T& elem) const override {
        return left->contains(elem) && !right->contains(elem);
    }

    void serialize(std::ostream& out) const override {
        out << "DifferenceSet {\n";
        left->serialize(out);
        right->serialize(out);
        out << "}\n";
    }

    void deserialize(std::istream& in) override {
        std::cerr << "DifferenceSet::deserialize not implemented.\n";
    }

    Set<T>* clone() const override {
        return new DifferenceSet<T>(*this);
    }
};

template<typename T>
class SymmetricalDifferenceSet : public Set<T> {
    Set<T>* left;
    Set<T>* right;
public:
    SymmetricalDifferenceSet(Set<T>* a, Set<T>* b) {
        left = a->clone();
        right = b->clone();
    }

    ~SymmetricalDifferenceSet() {
        delete left;
        delete right;
    }

    bool contains(const T& elem) const override {
        return left->contains(elem) != right->contains(elem);
    }

    void serialize(std::ostream& out) const override {
        out << "SymmetricalDifferenceSet {\n";
        left->serialize(out);
        right->serialize(out);
        out << "}\n";
    }

    void deserialize(std::istream& in) override {
        std::cerr << "SymmetricalDifferenceSet::deserialize not implemented.\n";
    }

    Set<T>* clone() const override {
        return new SymmetricalDifferenceSet<T>(*this);
    }
};

int main() {
    FiniteSet<int> s1("nums.txt");
    BiggerSet<int> s2("nums.txt", 3);

    std::vector<Set<int>*> sets;
    sets.push_back(&s1);
    sets.push_back(&s2);

    UnionSet<int> us(sets);
    IntersectionSet<int> is(sets);
    DifferenceSet<int> ds(&s1, &s2);
    SymmetricalDifferenceSet<int> sds(&s1, &s2);

    std::cout << "Union contains 2? " << us.contains(2) << "\n";
    std::cout << "Intersection contains 4? " << is.contains(4) << "\n";
    std::cout << "Difference contains 2? " << ds.contains(2) << "\n";
    std::cout << "Symmetrical Difference contains 4? " << sds.contains(4) << "\n";

    us.serialize(std::cout);

    return 0;
}
