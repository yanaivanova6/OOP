#include <iostream>
#include <string>
#include <vector>


class Account {
    protected:
        std::string id;
        double balance;
        double percent;
    public:
        Account(const std::string& i = " ", double b = 0.0, double p = 0) : 
        id(i), balance(b), percent(p){}

        double getBalance() const { return balance; }
        std::string getId() const { return id; }
        double getPercent() const { return percent; }

        virtual ~Account() = default;

        virtual Account *clone() const = 0;
        virtual void withdraw(double amount) = 0;

        virtual void deposit(double amount) {
            if(amount > 0){
                balance += amount;
            }
        }
        virtual void add_interest() {
            balance += balance * percent;
        }
        bool operator==(const char* accId) const {
            return id == accId;
        }
        virtual void print(std::ostream &os) const = 0;
        friend std::ostream& operator<<(std::ostream& os, const Account& acc){
            acc.print(os);
            return os;
        }
};
class CheckingAccount : public Account{
    private:
        double tax;
    public:
    CheckingAccount(const std::string& i, double b, double p, double t) : Account(i, b, p), tax(t){}
    Account* clone() const override{
        return new CheckingAccount(*this);
    }
    void withdraw(double amount) override {
        if (amount <= 0) return;

        double totalDeduction = amount + tax; // Изтеглената сума + таксата
        if (balance >= totalDeduction) {
            balance -= totalDeduction;
        } 
    }
    void print(std::ostream& os) const override{
        os << "Checking Account id" << id << "Balance: " << balance << "Tax: " << tax;
    }
};
class SavingAccount : public Account{
    private:
        double limit;
    public:
    SavingAccount(const std::string &i, double b, double p, double l) : Account(i, b, p), limit(l){}
    Account* clone() const override {
        return new SavingAccount(*this);
    }
    void withdraw(double amount) override {
        if(amount < 0) return;
        if(balance >= amount){
            balance -= amount;
        } else {
            std::cout << "Error" << std::endl;
        }   
    }
    void print(std::ostream& os) const override{
        os << "Saving Account ID: " << id << "Balance: " << balance << "Limit: " << limit;
    }
};
class SalaryAccount : public Account {
    private:
        double monthSalary;
    public:
    SalaryAccount(const std::string& i, double b, double p, double m) : Account(i, b, p), monthSalary(m){}
    Account* clone() const override {
        return new SalaryAccount(*this);
    }
    void withdraw(double amount) override {
        if(amount <= 0) return;
        if(amount >= balance ) {
            balance -= amount;
        } else {
            std::cout << "Error";
        }
    }
    void add_interest(double amount) {
        Account::add_interest();
        balance += 0.05 * monthSalary;
    }
    void print(std::ostream& os) const override {
        os << "Salary Account: " << id << "Balance: " << balance << "Month Salary: " << monthSalary;
    } 
};
class Bank{
    private:
        std::vector<Account*> accounts;
    public:
        Bank() = default;
        ~Bank() {
            for(Account* acc : accounts){
                delete acc;
            }
            accounts.clear();
        }
        Bank(const Bank& other){
            for(Account* acc : other.accounts){
                accounts.push_back(acc->clone());
            }
        }
        Bank& operator=(const Bank& other){
            if(this != &other){
                for(Account* acc : accounts){
                    delete acc;
                }
                accounts.clear();
                for(Account* acc : other.accounts){
                    accounts.push_back(acc->clone());
                }
            }
            return *this;
        }
        void add(const Account& account){
            accounts.push_back(account.clone());
        }
        bool remove(const char* id){
            for (auto it = accounts.begin(); it != accounts.end(); it++){
                if(**it == id){
                    delete *it;
                    accounts.erase(it);
                    return true;
                }
            }
            return false;
        }
        void deposit_to(const char* id, double amount){
            for(Account* acc : accounts){
                if(*acc == id){
                    acc->deposit(amount);
                    return;
                }
            }
        }
        void withdraw_from(const char* id, double amount){
            for(Account* acc : accounts){
                if(*acc == id){
                    acc->withdraw(amount);
                    return;
                }
            }
        }
        void add_interest() {
            for(Account* acc : accounts){
                acc->add_interest();
            }
        }
        friend std::ostream& operator<<(std::ostream& os, const Bank& bank){
            os << "Bank info:    ";
            for (const Account* acc : bank.accounts) {
                os << *acc << "\n";
            }
            return os;
        }
};
int main(){
    Bank myBank;

    CheckingAccount chAcc("BG01", 1000.0, 2.0, 1.50); 
    SavingAccount sAcc("BG02", 2000.0, 4.0, 300.0);  
    SalaryAccount salAcc("BG03", 500.0, 3.0, 1200.0);  

    // Добавяме ги в банката
    myBank.add(chAcc);
    myBank.add(sAcc);
    myBank.add(salAcc);

    std::cout << myBank << "\n";

    // Операции
    std::cout << "Transaction: \n";
    myBank.deposit_to("BG01", 200.0);
    myBank.withdraw_from("BG02", 500.0); 
    myBank.withdraw_from("BG02", 200.0); 

    std::cout << "\n Taxes:  \n";
    myBank.add_interest(); 

    std::cout << "\n" << myBank << "\n";

    std::cout << "Remove account: \n";
    myBank.remove("BG01");

    std::cout << "\n" << myBank;

    return 0;
}