#include <iostream>
#include <string>
#include <vector>

class Account{
protected:
    std::string id;
    double balance;
    double percent;
public:
Account(std::string i, double b, double p) : id(i), balance(b), percent(p){}
virtual void deposit(double amount){
    if(amount > 0) balance += amount;
}
virtual bool withdraw(double amount){
    if(amount <= balance) {
        balance -= amount;
        return true;
    }
    std::cout << "Not enough balance! " << std::endl;
    return false;
}
virtual void add_interest() {
    balance += (balance * percent);
}
bool operator==(const char* other_id) const{
    return id == other_id;
}
virtual void print(std::ostream& os) const {
    os << "ID: " << id << "Balance: " << balance << "Interest: " << percent << std::endl;
}
friend std::ostream& operator<<(std::ostream& os, const Account& acc){
    acc.print(os);
    return os;
}
virtual Account *clone() const {
    return new Account(*this);
}
virtual ~Account() {}

std::string getId() const { return id; }
};
class CheckingAccount : public Account{
    double fee;
public:
    CheckingAccount(std::string i, double b, double p, double f) : Account(i, b, p), fee(f) {}

    bool withdraw(double amount) override{
        double total = amount + fee;
        if(total <= balance){
            balance -= total;
            return true;
        }
        std::cout << "Not enough balance include fees in checking account!" << std::endl;
        return false;
    }
    void print(std::ostream& os) const override{
        Account::print(os);
        os << "Fees: " << fee;
    }
    Account* clone() const override{
        return new CheckingAccount(*this);
    }
};
class SavingAccount : public Account{
    double limit;
public:
    SavingAccount(std::string i, double b, double p, double l) : Account(i, b, p) , limit(l) {}

    bool withdraw(double amount) override{
        if (amount > limit) {
            std::cout << " Withdrawal limit exceeded for savings account " << id << std::endl;
            return false;
        }
        return Account::withdraw(amount);
    }
    void print(std::ostream& os) const override{
        Account::print(os);
        os << " Limit: " << limit;
    }
    Account* clone() const override{
        return new SavingAccount(*this);
    }
};
class SalaryAccount : public Account{
    double monthSalary;
public: 
    SalaryAccount(std::string i, double b, double p, double m) : Account(i, b, p) , monthSalary(m) {}

    void add_interest() override{
        Account::add_interest();
        balance += (monthSalary * 0.05);
    }
    void print(std::ostream& os) const override{
        Account::print(os);
        os << " Month salary: " << monthSalary;
    }
};
class Bank{
    std::vector<Account *> accounts;

    void clear(){
        for(Account* acc : accounts) {
            delete acc;
        }
        accounts.clear();
    }
public:
    Bank() = default;
    ~Bank() {
        clear();
    }
    Bank(const Bank& other){
        for(Account* acc : other.accounts) {
            accounts.push_back(acc->clone());
        }
    }
    void add(const Account& account){
        accounts.push_back(account.clone());
    }
    void remove(const char* id) {
        for (auto it = accounts.begin(); it != accounts.end(); it++){
            if(**it == id) {
                delete *it;
                accounts.erase(it);
                return;
            }
        }
        std::cout << "Account with ID: " << id << " not found" << std::endl;
    }
    void deposit_to(const char* id, double amount){
        for(Account* acc : accounts){
            if(*acc == id) {
                acc->deposit(amount);
                return;
            }
        }
    }
    void withdraw_from(const char* id, double amount){
        for(Account* acc : accounts){
            if(*acc == id) {
                acc->withdraw(amount);
                return;
            }
        }
    }
    void add_interest() {
        for(Account* acc : accounts) {
            acc->add_interest();
        }
    }
    friend std::ostream& operator<<(std::ostream& os, const Bank& bank){
        for(Account* acc : bank.accounts){
            os << *acc;
        }
        return os;
    }
};
int main() {
    Bank myBank;

    myBank.add(CheckingAccount("CH12DS", 1000, 0.01, 2.40));
    myBank.add(SavingAccount("NH123H", 2340, 0.03, 500));
    myBank.add(SalaryAccount("PL123D", 5000, 0.02, 2000));

    std::cout << myBank << std::endl;

    myBank.deposit_to("CH123", 500);
    myBank.withdraw_from("SV456", 600); 
    myBank.withdraw_from("SV456", 100); 

    myBank.add_interest();

    std::cout << "After interest and transactions:\n";
    std::cout << myBank << std::endl;

    return 0;
}
