#include <fstream>
#include <iostream>
#include <string>

bool isLetter(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

char toLowerChar(char c) {
    if (c >= 'A' && c <= 'Z') {
        return (char)(c - 'A' + 'a');
    }
    return c;
}

char toUpperChar(char c) {
    if (c >= 'a' && c <= 'z') {
        return (char)(c - 'a' + 'A');
    }
    return c;
}

std::string toUpperStr(const std::string& s) {
    std::string result = s;
    for (std::size_t i = 0; i < result.size(); i++) {
        result[i] = toUpperChar(result[i]);
    }
    return result;
}

// Ищем в слове 4 соседние буквы в алфавитном порядке (по возрастанию).
// Если нашли, возвращаем true и записываем найденные буквы в found.
bool hasFourOrderedLetters(const std::string& word, std::string& found) {
    if (word.size() < 4) {
        return false;
    }

    for (std::size_t i = 0; i + 3 < word.size(); i++) {
        char c1 = word[i];
        char c2 = word[i + 1];
        char c3 = word[i + 2];
        char c4 = word[i + 3];

        if (isLetter(c1) && isLetter(c2) && isLetter(c3) && isLetter(c4)) {
            char a = toLowerChar(c1);
            char b = toLowerChar(c2);
            char c = toLowerChar(c3);
            char d = toLowerChar(c4);

            if (a < b && b < c && c < d) {
                found = "";
                found += c1;
                found += c2;
                found += c3;
                found += c4;
                return true;
            }
        }
    }

    return false;
}

// Обрабатываем одно слово по правилу из задания.
std::string processWord(const std::string& word) {
    std::string found = "";
    if (hasFourOrderedLetters(word, found)) {
        // Слово пишем заглавными буквами и добавляем найденные буквы в скобках.
        return toUpperStr(word) + "(" + toUpperStr(found) + ")";
    }
    return word;
}

int main(int argc, char* argv[]) {
    std::string inputName = "input.txt";
    std::string outputName = "output.txt";

    if (argc > 1) inputName = argv[1];
    if (argc > 2) outputName = argv[2];

    std::ifstream inFile(inputName.c_str());
    if (!inFile) {
        std::cout << "Error: cannot open input file." << std::endl;
        return 1;
    }

    std::ofstream outFile(outputName.c_str());
    if (!outFile) {
        std::cout << "Error: cannot open output file." << std::endl;
        inFile.close();
        return 1;
    }

    std::string word = "";
    char c;

    // Читаем файл посимвольно, чтобы сохранить знаки препинания и пробелы.
    while (inFile.get(c)) {
        if (isLetter(c)) {
            word += c;
        } else {
            if (word != "") {
                outFile << processWord(word);
                word = "";
            }
            outFile << c; // знак препинания/пробел/перенос строки оставляем как есть
        }
    }

    // Если файл закончился словом.
    if (word != "") {
        outFile << processWord(word);
    }

    inFile.close();
    outFile.close();

    return 0;
}
