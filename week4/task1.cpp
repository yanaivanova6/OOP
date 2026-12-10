#include <iostream>
#include <functional>
#include <cstring>

enum class CardType
{
    Multiplicate,
    Additive
};
enum class HeroType
{
    Aggressive, 
    Passive, 
    Merchant, 
    Player

};

class Card{
private:
    CardType type;
    union{
        int points;
        float multi;
    } value;

    unsigned int dmg;
    unsigned int armor;
public:
Card() : type(CardType::Additive), dmg(0), armor(0) {
        value.points = 0;
    }
Card(int addPoints, unsigned int d, unsigned int a) : 
    type(CardType::Additive), dmg(d), armor(a) {
    value.points = addPoints;
    }
Card(float multiPoints, unsigned int d, unsigned int a) : 
    type(CardType::Multiplicate), dmg(d), armor(a) {
    value.points = multiPoints;
    }
void Play(Hero& attacker, Hero& defender);
};
class Hero{
public:
    HeroType type;
    char* name;
    int health;
    int armor;

    Card cards[16];
    int cardCount;
    
    using Modifier = std::function<int(int)>;
    Modifier modifiers[4];
    int modCount; 

    Hero(HeroType t, const char* n, int h, int a) : 
    type(t), health(h), armor(a), cardCount(0), modCount(0){
        std::strncpy(name, n, sizeof(name) - 1);
        name[sizeof(name) - 1] = '\0';
    }
    void addCard(const Card& card){
        if(cardCount < 16){
            cards[cardCount++] = card;
        }
    }
    void addMod(Modifier& ){}
};
void Card::Play(Hero& attacker, Hero& defender){
    attacker.armor += this->armor;

    int calculateDamage = 0;
    if(this->type  == CardType::Additive){
        calculateDamage = this->dmg + this->value.points;
    } else if(this->type == CardType::Multiplicate){
        calculateDamage = this->dmg * this->value.points;
    }
}