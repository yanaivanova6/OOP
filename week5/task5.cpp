#include <iostream>

class Date{
private:
    int day, month, year;

    bool isLeap(int y) const{
        return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    }
    int dayInMonth(int y, int m) const{
        
    }
public: 
Date(int d = 1, int m = 1, int y = 2000 ) : day(d), month(m), year(y) {}

bool operator==(const Date& other) const {
    return day == other.day && month == other.month && year == other.year;
}
bool operator!=(const Date& other) const {
    return !(*this == other);
}
bool operator<(const Date& other) const{
    if(year != other.year) return year < other.year;
    if(month != other.month) return month < other.month;
    return day < other.day;
}
bool operator>(const Date& other) const{
    return other < *this;
}
bool operator<=(const Date& other) const{
    return !(*this > other);
}
bool operator>=(const Date& other) const{
    return !(*this < other);
}


    
};
