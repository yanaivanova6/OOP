#include <iostream>

template <typename T>
bool is_fixed_point(T(*f)(T), T x){
    return f(x) == x;
}
int main(){
    std::cout << std::boolalpha << is_fixed_point<int>([](int n){ return n * 5;}, 0) << '\n'; // -> true
    std::cout << std::boolalpha << is_fixed_point<int>([](int n){ return n * 5;}, 2) << '\n'; // -> false
    return 0;
}
