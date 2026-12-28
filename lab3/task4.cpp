#include <iostream>

// Сначала введите последовательность. Затем удалите и продублируйте элементы. 
// Затем выведите полученную последовательность (каждый элемент по одному разу). 
// Используйте в программе только один массив. Дана последовательность натуральных 
// чисел {Aj}j=1...n (n<=10000). Удалить из последовательности простые числа, а среди 
// оставшихся продублировать числа, равные кубу целого числа.

const int MAXN = 10000;
int a[2 * MAXN];

bool isPrime(int x) {
    if (x < 2) return false;
    for (long long d = 2; d * d <= x; ++d) {
        if (x % d == 0) return false;
    }
    return true;
}

bool isCube(int x) {
    if (x <= 0) return x == 0;
    int r = 1;
    while (1LL * r * r * r < x) ++r;
    return 1LL * r * r * r == x;
}

int main() {
    int n;
    std::cin >> n;
    for (int i = 0; i < n; ++i) std::cin >> a[i];

    // Единственный массив: результат пишется справа налево,
    // поэтому ещё не прочитанные элементы не затираются.
    int pos = 2 * n;
    for (int i = n - 1; i >= 0; --i) {
        int v = a[i];
        if (isPrime(v)) continue;
        if (isCube(v)) a[--pos] = v;
        a[--pos] = v;
    }

    for (int i = pos; i < 2 * n; ++i) {
        if (i > pos) std::cout << ' ';
        std::cout << a[i];
    }

    return 0;
}
