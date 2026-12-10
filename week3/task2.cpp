#include <iostream>
#include <cstring> 
#include <vector>

class Product{
private:
    char name[100];
    double price;
    double quantity;
public:
Product() : price(0.0), quantity(0.0){
    name[0] = '\0';
}
Product(const char* n, double p, double q){
    strncpy(name, n, 99);
    name[99] = '\0';

    price = p;
    quantity = q;
}
bool isValid() const {
    return (price > 0.0 && quantity > 0.0);
}
const char *getName() const { return name; }
double getPrice() const { return price; }
double getQuantity() const { return quantity; }

double getTotalPrice() const { return price * quantity; }

void print() const{
    std::cout << "Name: " << name
              << "Price: " << price
              << "Quantity: " << quantity
              << "Total: " << getTotalPrice();
            } 
};
class ShoppingCart{
private:
    Product *product;
    int capacity;
    int currentSize;
    
    void resize() {
        capacity *= 2;
        Product* newArray = new Product[capacity];
        for (int i = 0; i < currentSize; ++i) {
            newArray[i] = product[i];
        }
        delete[] product;
        product = newArray;
    }

public: 
ShoppingCart() {
    capacity = 5;
    currentSize = 0;
    product = new Product[capacity];
}
~ShoppingCart() {
    delete[] product;
}
ShoppingCart(const ShoppingCart& other){
    capacity = other.capacity;
    currentSize = other.currentSize;

    product = new Product[capacity];
    for (int i = 0; i < currentSize; i++){
        product[i] = other.product[i];
    }
}
ShoppingCart& operator=(const ShoppingCart& other){
    if(this != &other){
        delete[] product;
        capacity = other.capacity;
        currentSize = other.currentSize;

        product = new Product[capacity];
        for (int i = 0; i < currentSize; i++){
            product[i] = other.product[i];
        }
    }
    return *this;
}
void addProduct(const Product& p){
    if(!p.isValid())
        return;
    if(currentSize == capacity){
        resize();
    }
    product[currentSize++] = p;
}
void print() const{
    for (int i = 0; i < currentSize; i++){
        product[i].print();
        std::cout << std::endl;
    }
}
double getTotal() const{
    double sum = 0;
    for (int i = 0; i < currentSize; i++){
        sum += product[i].getTotalPrice();
    }
    return sum;
}
};
int main(){
    ShoppingCart cart;

    cart.addProduct(Product("apple", 2.2, 3));
    cart.addProduct(Product("milk", 2 , 2));
    cart.addProduct(Product("wine", 5, 1));

    std::cout << "Products :";
    cart.print();

    std::cout << "Total sum: " << cart.getTotal();

    return 0;
}