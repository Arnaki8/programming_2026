#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

// Узел односвязного списка
struct Node {
    int value;
    Node* next;
};

// Последняя цифра числа
int lastDigit(int x) {
    return x % 10;
}

// Первая цифра числа
int firstDigit(int x) {
    while (x >= 10) {
        x /= 10;
    }
    return x;
}

// Есть ли в числе две одинаковые цифры
bool hasRepeatedDigits(int x) {
    int a = x;
    while (a > 0) {
        int digit = a % 10;
        int b = a / 10;              // сравниваем digit со всеми цифрами младше
        while (b > 0) {
            if (digit == b % 10) {
                return true;
            }
            b /= 10;
        }
        a /= 10;
    }
    return false;
}

// Добавить число в конец списка
void pushBack(Node*& head, int value) {
    Node* node = new Node;
    node->value = value;
    node->next = nullptr;

    if (head == nullptr) {
        head = node;
    } else {
        Node* p = head;
        while (p->next != nullptr) {
            p = p->next;
        }
        p->next = node;
    }
}

// Вывести список
void printList(const Node* head) {
    const Node* p = head;
    while (p != nullptr) {
        std::cout << p->value << ' ';
        p = p->next;
    }
    std::cout << '\n';
}

// Освободить память
void deleteList(Node*& head) {
    while (head != nullptr) {
        Node* next = head->next;
        delete head;
        head = next;
    }
}

// Есть ли в списке число с двумя одинаковыми цифрами
bool anyRepeatedDigits(const Node* head) {
    const Node* p = head;
    while (p != nullptr) {
        if (hasRepeatedDigits(p->value)) {
            return true;
        }
        p = p->next;
    }
    return false;
}

// Упорядочить по невозрастанию последней цифры (сортировка вставками)
void sortByLastDigitDesc(Node*& head) {
    Node* sorted = nullptr;
    Node* cur = head;
    while (cur != nullptr) {
        Node* next = cur->next;      // сохраняем следующий до перецепления

        if (sorted == nullptr || lastDigit(cur->value) > lastDigit(sorted->value)) {
            cur->next = sorted;
            sorted = cur;
        } else {
            Node* p = sorted;
            while (p->next != nullptr &&
                   lastDigit(p->next->value) >= lastDigit(cur->value)) {
                p = p->next;
            }
            cur->next = p->next;
            p->next = cur;
        }
        cur = next;
    }
    head = sorted;
}

// Удалить числа, начинающиеся с четной цифры
void removeEvenFirstDigit(Node*& head) {
    // Сначала удаляем элементы в начале списка
    while (head != nullptr && firstDigit(head->value) % 2 == 0) {
        Node* del = head;
        head = head->next;
        delete del;
    }
    // Затем удаляем остальные
    Node* prev = head;
    while (prev != nullptr && prev->next != nullptr) {
        if (firstDigit(prev->next->value) % 2 == 0) {
            Node* del = prev->next;
            prev->next = del->next;
            delete del;
        } else {
            prev = prev->next;
        }
    }
}

// Продублировать каждый элемент (копия сразу после оригинала)
void duplicateList(Node*& head) {
    Node* p = head;
    while (p != nullptr) {
        Node* copy = new Node;
        copy->value = p->value;
        copy->next = p->next;
        p->next = copy;
        p = copy->next;              // переходим к следующему оригиналу
    }
}

int main() {
#ifdef _WIN32
    // Включаем UTF-8 для вывода (и ввода) в консоли Windows
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    Node* head = nullptr;

    std::cout << "Введите натуральные числа (0 — конец ввода):\n";
    int x;
    while (std::cin >> x && x != 0) {
        if (x > 0) {
            pushBack(head, x);
        }
    }

    std::cout << "Исходная последовательность: ";
    printList(head);

    if (!anyRepeatedDigits(head)) {
        sortByLastDigitDesc(head);
    } else {
        removeEvenFirstDigit(head);
        duplicateList(head);
    }

    std::cout << "Результат: ";
    printList(head);

    deleteList(head);
    return 0;
}
