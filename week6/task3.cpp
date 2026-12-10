#include <iostream>
#include <cstring>
#include <vector>


class Character{
protected:
    char *name;
    double hp;
    double dmg;

public:
    Character(const char* n, double h, double d) : hp(h), dmg(d){
        this->name = new char[strlen(n) + 1];
        strcpy(this->name, n);
    }
    virtual ~Character(){
        delete[] name;
    }
    virtual double get_attack_points() const{
        return dmg;
    }
    void deal_damage_to(Character& other) const {
        std::cout << name << "attacks" << other.name << std::endl;
        other.take_damage(this->get_attack_points());
    }
    virtual void take_damage(double points){
        hp -= points;
    }
    virtual void heal(double points){
        hp += points;
    }
    bool compare_name(const char* n) const{
        return strcmp(name, n) == 0;
    }
    double get_Hp() const {
        return hp;
    }
    const char* getName() const{
        return name;
    }
    virtual void print() const{
        std::cout << "Name: " << name << "Type: Ordinary Character" 
        << " HP: " << hp << " Damage: " << dmg << std::endl;
    }
};
class Knight : public Character{
    public:
    Knight(const char* n, double h, double d) : Character(n, h, d) {}
    void take_damage(double points) override {
        Character::take_damage(points * 0.75);
    }
    void heal(double points) override{
        Character::heal(points * 1.05);
    }
    void print() const override{
        std::cout << "Name: " << name << "Type: Knight" 
        << " HP: " << hp << " Damage: " << dmg << std::endl;
    }
};
class Archer : public Character{
    public: 
    Archer(const char* n, double h, double d) : Character(n,h,d) {}
    void take_damage(double points) override{
        Character::take_damage(points * 1.15);
    }
    double get_attack_points() const override{
        return dmg * 1.33;
    }
    void print() const override{
        std::cout << "Name: " << name << "Type: Archer" 
        << " HP: " << hp << " Damage: " << dmg << std::endl;
    }
};
class Game{
private:
    std::vector<Character*> characters;

public:
   void add(Character* c){
       characters.push_back(c);
   }
   void battle(const char* attackerName, const char* targetName){
        Character* attacker = nullptr, *target = nullptr;
        size_t targetIdx = 0;
        bool foundtarget = false;

        for (int i = 0; i < characters.size(); i++){
            if(characters[i]->compare_name(attackerName)){
                attacker = characters[i];
            }
            if(characters[i]->compare_name(targetName)){
                target = characters[i];
                targetIdx = i;
                foundtarget = true;
            }
        }
        if(!attacker || !foundtarget){
            std::cout << "One of the heroes is missing! " << std::endl;
            return;
        }
        attacker->deal_damage_to(*target);
        if(target->get_Hp() <= 0){
            std::cout << target->getName() << "was defeated ";
            delete characters[targetIdx];
            characters.erase(characters.begin() + targetIdx);
        }
    }
    void heal_all(double amount){
        for (auto c : characters) {
            c->heal(amount);
        }
    }
    void print() const{
        for(const auto c : characters){
            c->print();
        }
    }
    ~Game(){
        for(auto c : characters){
            delete c;
        }
    }

};
int main() {
    Game myGame;

    myGame.add(new Knight("Angel", 100, 20));
    myGame.add(new Archer("Misho", 80, 18));
    myGame.add(new Character("Miro", 40, 10));

    std::cout << "--- INITIAL HEROES --- " << std::endl;
    myGame.print();

    myGame.battle("Misho", "Miro");
    myGame.battle("Angel", "Miro");

    myGame.print();

    myGame.battle("Misho", "Angel");
    myGame.heal_all(15);
    myGame.print();

    return 0;
}