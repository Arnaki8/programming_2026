#include <iostream>
#include "functions.hpp"

int main() {
    int number;
    std::cin >> number;

    std::cout << numberUtils::reverseNumber(number) << '\n';

    return 0;
}
