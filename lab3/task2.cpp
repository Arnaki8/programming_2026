#include <iostream>


// Ввести последовательность натуральных чисел {Aj}j=1...n (n<=1000). 
// Упорядочить последовательность по неубыванию суммы цифр числа, числа с 
// одинаковыми суммами цифр дополнительно упорядочить по неубыванию произведения цифр числа, 
// числа с одинаковыми суммами цифр и одинаковыми произведениями цифр дополнительно 
// упорядочить по неубыванию самого числа.

const int MAXN = 1000;
int a[MAXN];

int digitSum(int x) {
    int sum = 0;
    do {
        sum += x % 10;
        x /= 10;
    } while (x > 0);
    return sum;
}

int digitProduct(int x) {
    int product = 1;
    do {
        product *= x % 10;
        x /= 10;
    } while (x > 0);
    return product;
}

bool lessByDigits(int x, int y) {
    int sx = digitSum(x), sy = digitSum(y);
    if (sx != sy) return sx < sy;
    int px = digitProduct(x), py = digitProduct(y);
    if (px != py) return px < py;
    return x < y;
}

int main() {
    int n;
    std::cin >> n;
    for (int i = 0; i < n; ++i) std::cin >> a[i];

    // Пузырьковая сортировка: сравниваем числа по сумме цифр,
    // произведению цифр и значению
    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - 1 - i; ++j) {
            if (lessByDigits(a[j + 1], a[j])) {
                int tmp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = tmp;
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        if (i > 0) std::cout << ' ';
        std::cout << a[i];
    }

    return 0;
}
