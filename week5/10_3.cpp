#include <iostream>
#include <string> 
struct HistoryEntry{
    int month;
    std::string url;
};
class BrowserHistory{
private:
        HistoryEntry *entries;
        int currSize;
        int capacity;
public:
BrowserHistory(int n) : capacity(n), currSize(0){
    if(capacity <= 0) capacity = 1;
    entries = new HistoryEntry[capacity];
}
~BrowserHistory(){
    delete[] entries;
}
BrowserHistory(const BrowserHistory& other) {
    capacity = other.capacity;
    currSize = other.currSize;
    entries = new HistoryEntry[capacity];
    for (int i = 0; i < currSize; i++){
        entries[i] = other.entries[i];
    }
}
BrowserHistory operator=(const BrowserHistory& other){
    if(this != &other){
        delete[] entries;
        capacity = other.capacity;
        currSize = other.currSize;
        entries = new HistoryEntry[capacity];
        for (int i = 0; i < currSize; i++){
            entries[i] = other.entries[i];
        }
    }
    return *this;
}
BrowserHistory operator+=(const HistoryEntry& entry){
    if(currSize < capacity){
        entries[currSize] = entry;
        currSize++;
    } else {
        std::cout << "You cannot add: " << entry.url;
    }
    return *this;
}
void addFromKeyboard(){
    if(currSize >= capacity){
        std::cout << "Mistake: " << capacity;
        return;
    }
    HistoryEntry newEntry;
    std::cout << "Enter new month: ";
    std::cin >> newEntry.month;
    std::cout << "Enter new url: ";
    std::cin >> newEntry.url;

    *this += newEntry;
}
void print() const{
    std::cout << "Browser history: " << currSize << "/" << capacity;
    if(currSize == 0){ return; }
    for (int i = 0; i < currSize; i++){
        std::cout << i + 1 << "Month: " << entries[i].month << "Url: " << entries[i].url;
    }
}
int countByMonth(int month) const{
    int count = 0;
    for (int i = 0; i < currSize; i++){
        if (entries[i].month = month){
            count++;
        }
    }
    return count;
}
int monthWithMostVisits() const{
    if(currSize == 0) return 0;

    int monthsCount[13] = {0};

    for (int i = 0; i < currSize; i++){
        if(entries[i].month >= 1 && entries[i].month <= 12){
            monthsCount[entries[i].month]++;
        }
    }
    int maxVisits = 0;
    int bestMonth = 0;
    for (int i = 1; i <= 12; i++){
        if(monthsCount[i] > maxVisits){
            maxVisits = monthsCount[i];
            bestMonth = i;
        }
    }
    return bestMonth;
}
void removeLast() {
    if(currSize > 0){
        std::cout << "removes last site: " << entries[currSize - 1].url;
    } else {
        std::cout << "History is empty";
    }
}
BrowserHistory operator+(const BrowserHistory& other) const {
    BrowserHistory result(this->capacity + other.capacity);

    for (int i = 0; i < this->capacity; i++){
        result += this->entries[i];
    }
    for (int i = 0; i < other.capacity; i++){
        result += other.entries[i];
    }
    return result;
}
};
int main(){
    BrowserHistory h1(3);
    h1 += {5, "www.google.com"};
    h1 += {3, "www.github.com"};
    h1 += {4, "www.youtube.com"};

    h1.print();
    std::cout << "Visits: " << h1.countByMonth(5);
    std::cout << "Most visit per month: " << h1.monthWithMostVisits() << std::endl;

    BrowserHistory h2(5);
    h2 += {5, "www.wikipedia.org"};
    h2 += {12, "www.fmi.uni-sofia.bg"};

    h2.print();

    BrowserHistory h3 = h1 + h2;
    h3.print();

    h3.removeLast();
    h3.print();

    return 0;
}