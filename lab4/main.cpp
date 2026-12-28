#include <iostream>

// Вывести значение i-го бита числа x (0<x<10^9).

int main() {
    
    long long x;
    int i;

    std::cin >> x >> i;
    std::cout << ((x >> i) & 1) << '\n';

    return 0;
}
