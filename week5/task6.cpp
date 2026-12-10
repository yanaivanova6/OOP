#include <iostream>
class BankAccount{
private:
    double *transaction;
    int size;
    int capacity;

    void resize() {
        capacity *= 2;
        double *newTransaction = new double[capacity];
        for (int i = 0; i < size; i++){
            newTransaction[i] = transaction[i];
        }
        delete[] transaction;
        transaction = newTransaction;
    }

public: 
BankAccount(): transaction(nullptr), capacity(0), size(0) {}
~BankAccount() {
    delete[] transaction;
}
BankAccount(const BankAccount& other) {
    size = other.size;
    capacity = other.capacity;
    if(other.transaction != nullptr){
        transaction = new double[capacity];
        for (int i = 0; i < size; i++){
            transaction[i] = other.transaction[i];
        }
    } else {
        transaction = nullptr;
    }
}
BankAccount& operator=(const BankAccount& other){
    if(this != &other){
        delete[] transaction;
        size = other.size;
        capacity = other.capacity;
        if(other.transaction != nullptr){
        transaction = new double[capacity];
        for (int i = 0; i < size; i++){
            transaction[i] = other.transaction[i];
        }
    } else {
        transaction = nullptr;
    }

    }
    return *this;
}
void deposit(double amount){
    if(size >= capacity) resize();
    transaction[size++] = amount;
}
void withdraw(double amount){
    if(size >= capacity) resize();
    transaction[size++] = -amount;
}
double getBalance() const{
    double balance = 0;
    for (int i = 0; i < size; i++){
        balance += transaction[i];
    }
    return balance;
}
void printHistory() const{
    for (int i = 0; i < size; i++){
        std::cout << transaction[i] << " ";
    }
    std::cout << getBalance();
}

};
int main() {
    BankAccount acc1;
    acc1.deposit(100.0);
    acc1.withdraw(30.0);

    std::cout << "Account 1: ";
    acc1.printHistory();

    BankAccount acc2 = acc1; 
    std::cout << "Account 2 ";
    acc2.printHistory();

    std::cout << "Add to account 2: ";
    acc2.deposit(50.0);

    std::cout << " Account 1 after change: ";
    acc1.printHistory(); 

    std::cout << "Account 2 after change:  ";
    acc2.printHistory(); 

    return 0;
}
