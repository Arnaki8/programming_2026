#include <iostream>
#include <string>
#include <vector>

bool isLetter(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

char toLowerChar(char c) {
    if (c >= 'A' && c <= 'Z') {
        return (char)(c - 'A' + 'a');
    }
    return c;
}

std::string toLowerStr(const std::string& s) {
    std::string result = s;
    for (std::size_t i = 0; i < result.size(); i++) {
        result[i] = toLowerChar(result[i]);
    }
    return result;
}

bool isVowel(char c) {
    char lc = toLowerChar(c);
    // Гласные английские буквы (y считаем гласной).
    return (lc == 'a' || lc == 'e' || lc == 'i' || lc == 'o' || lc == 'u' || lc == 'y');
}

bool isConsonant(char c) {
    return isLetter(c) && !isVowel(c);
}

// Достаём слова из текста.
std::vector<std::string> getWords(const std::string& text) {
    std::vector<std::string> words;
    std::string current = "";

    for (std::size_t i = 0; i < text.size(); i++) {
        if (isLetter(text[i])) {
            current += text[i];
        } else {
            if (current != "") {
                words.push_back(current);
                current = "";
            }
        }
    }

    if (current != "") {
        words.push_back(current);
    }

    return words;
}

// Проверяем, есть ли в списке два одинаковых слова (без учёта регистра).
bool hasSameWords(const std::vector<std::string>& words) {
    for (std::size_t i = 0; i < words.size(); i++) {
        for (std::size_t j = i + 1; j < words.size(); j++) {
            if (toLowerStr(words[i]) == toLowerStr(words[j])) {
                return true;
            }
        }
    }
    return false;
}

int countVowels(const std::string& word) {
    int count = 0;
    for (std::size_t i = 0; i < word.size(); i++) {
        if (isVowel(word[i])) {
            count++;
        }
    }
    return count;
}

std::string removeVowels(const std::string& word) {
    std::string result = "";
    for (std::size_t i = 0; i < word.size(); i++) {
        if (!isVowel(word[i])) {
            result += word[i];
        }
    }
    return result;
}

std::string duplicateConsonants(const std::string& word) {
    std::string result = "";
    for (std::size_t i = 0; i < word.size(); i++) {
        result += word[i];
        if (isConsonant(word[i])) {
            result += word[i]; // дублируем согласную
        }
    }
    return result;
}

// Сравнение строк для алфавитного порядка (без учёта регистра).
bool lessAlphabetic(const std::string& a, const std::string& b) {
    std::string la = toLowerStr(a);
    std::string lb = toLowerStr(b);
    if (la != lb) {
        return la < lb;
    }
    return a < b;
}

int main(int argc, char* argv[]) {
    std::string text = "";

    if (argc > 1) {
        // Текст передан аргументом командной строки.
        text = argv[1];
    } else {
        // Читаем весь ввод из stdin.
        char c;
        while (std::cin.get(c)) {
            text += c;
        }
    }

    std::vector<std::string> words = getWords(text);
    std::vector<std::string> result;
    bool hasDuplicate = hasSameWords(words);

    for (std::size_t i = 0; i < words.size(); i++) {
        if (hasDuplicate) {
            // Если есть два одинаковых слова - удаляем гласные из слов текста.
            result.push_back(removeVowels(words[i]));
        } else {
            // Иначе дублируем согласные в словах, содержащих не более 3 гласных.
            if (countVowels(words[i]) <= 3) {
                result.push_back(duplicateConsonants(words[i]));
            } else {
                result.push_back(words[i]);
            }
        }
    }

    // Сортируем слова в алфавитном порядке (простая сортировка обменом).
    for (std::size_t i = 0; i < result.size(); i++) {
        for (std::size_t j = i + 1; j < result.size(); j++) {
            if (lessAlphabetic(result[j], result[i])) {
                std::string temp = result[i];
                result[i] = result[j];
                result[j] = temp;
            }
        }
    }

    // Выводим полученные слова.
    for (std::size_t i = 0; i < result.size(); i++) {
        std::cout << result[i];
        if (i + 1 < result.size()) {
            std::cout << std::endl;
        }
    }

    return 0;
}
