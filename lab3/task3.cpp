#include <iostream>

// Дана целочисленная матрица {Aij}i=1..n,j=1..m (n,m<=100). 
// Найти строку с наибольшим произведением элементов и заменить все элементы этой строки этим произведением.

const int MAXN = 100;
const int MAXM = 100;
int a[MAXN][MAXM];

int main() {
    int n, m;
    std::cin >> n >> m;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            std::cin >> a[i][j];
        }
    }

    int bestRow = 0;
    int bestProduct = 1;
    for (int i = 0; i < n; ++i) {
        int product = 1;
        for (int j = 0; j < m; ++j) product *= a[i][j];
        if (i == 0 || product > bestProduct) {
            bestProduct = product;
            bestRow = i;
        }
    }

    for (int j = 0; j < m; ++j) a[bestRow][j] = bestProduct;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (j > 0) std::cout << ' ';
            std::cout << a[i][j];
        }
    }
    return 0;
}
