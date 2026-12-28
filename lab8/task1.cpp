#include <cstdlib>
#include <fstream>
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

// Проверка: есть ли в слове три соседние буквы в алфавитном порядке (по возрастанию).
bool hasThreeOrderedLetters(const std::string& word) {
    if (word.size() < 3) {
        return false;
    }
    for (std::size_t i = 0; i + 2 < word.size(); i++) {
        char a = toLowerChar(word[i]);
        char b = toLowerChar(word[i + 1]);
        char c = toLowerChar(word[i + 2]);
        if (isLetter(a) && isLetter(b) && isLetter(c)) {
            if (a < b && b < c) {
                return true;
            }
        }
    }
    return false;
}

// Достаём слова из текста (слово - последовательность латинских букв).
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

// Проверка, встречалось ли слово уже (без учёта регистра).
bool alreadySeen(const std::vector<std::string>& words, const std::string& wordLower) {
    for (std::size_t i = 0; i < words.size(); i++) {
        if (words[i] == wordLower) {
            return true;
        }
    }
    return false;
}

// Сравнение для сортировки: сначала по длине, потом по алфавиту.
bool compareByLength(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) {
        return a.size() < b.size();
    }
    return a < b;
}

int main(int argc, char* argv[]) {
    std::string inputName = "input.txt";
    std::string outputName = "output.txt";
    int n = 2000;

    if (argc > 1) inputName = argv[1];
    if (argc > 2) n = std::atoi(argv[2]);
    if (argc > 3) outputName = argv[3];

    if (n < 0) n = 0;
    if (n > 2000) n = 2000;

    std::ifstream inFile(inputName.c_str());
    if (!inFile) {
        std::cout << "Error: cannot open input file." << std::endl;
        return 1;
    }

    // Читаем весь файл в строку.
    std::string text = "";
    std::string line;
    while (std::getline(inFile, line)) {
        text += line;
        text += '\n';
    }
    inFile.close();

    std::vector<std::string> words = getWords(text);
    std::vector<std::string> result;

    // Отбираем подходящие слова, убираем повторы.
    for (std::size_t i = 0; i < words.size(); i++) {
        if (hasThreeOrderedLetters(words[i])) {
            std::string lowerWord = toLowerStr(words[i]);
            if (!alreadySeen(result, lowerWord)) {
                result.push_back(lowerWord);
            }
        }
    }

    // Сортируем по неубыванию длины.
    // Простой обмен (пузырьковая сортировка), чтобы было понятно новичку.
    for (std::size_t i = 0; i < result.size(); i++) {
        for (std::size_t j = i + 1; j < result.size(); j++) {
            if (compareByLength(result[j], result[i])) {
                std::string temp = result[i];
                result[i] = result[j];
                result[j] = temp;
            }
        }
    }

    std::ofstream outFile(outputName.c_str());
    if (!outFile) {
        std::cout << "Error: cannot open output file." << std::endl;
        return 1;
    }

    int count = (int)result.size();
    if (count > n) count = n;

    for (int i = 0; i < count; i++) {
        outFile << result[i];
        if (i + 1 < count) {
            outFile << std::endl;
        }
    }

    outFile.close();
    return 0;
}
