#include <iostream>

// Дана последовательность натуральных чисел {aj}j=1...n (n<=10000). 
// Если в последовательности нет ни одного простого числа, упорядочить последовательность по неубыванию.

const int MAXN = 10000;
int a[MAXN];

bool isPrime(int x) {
    if (x < 2) return false;
    for (long long d = 2; d * d <= x; ++d) {
        if (x % d == 0) return false;
    }
    return true;
}

int main() {
    int n;
    std::cin >> n;
    for (int i = 0; i < n; ++i) std::cin >> a[i];

    bool hasPrime = false;
    for (int i = 0; i < n; ++i) {
        if (isPrime(a[i])) {
            hasPrime = true;
            break;
        }
    }

    if (!hasPrime) {
        // Пузырьковая сортировка по неубыванию
        for (int i = 0; i < n - 1; ++i) {
            for (int j = 0; j < n - 1 - i; ++j) {
                if (a[j] > a[j + 1]) {
                    int tmp = a[j];
                    a[j] = a[j + 1];
                    a[j + 1] = tmp;
                }
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        if (i > 0) std::cout << ' ';
        std::cout << a[i];
    }
    
    return 0;
}
