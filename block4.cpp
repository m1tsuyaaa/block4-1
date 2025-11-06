#include <iostream>
#include <fstream>
#include <map>
#include <string>
#include <cctype>
#include <iomanip>

using namespace std;

int main() {
    int percentageMultiplier = 100;
    string fileName = "111.txt";
    
    ifstream inputFile(fileName);
    if (!inputFile.is_open()) {
        cerr << "Ошибка: Не удалось открыть файл '" << fileName << "'" << endl;
        cerr << "Убедитесь, что файл находится в той же папке, что и программа" << endl;
        return 1;
    }

    string textContent;
    string currentLine;
    while (getline(inputFile, currentLine)) {
        textContent += currentLine + " ";
    }
    inputFile.close();

    if (!textContent.empty()) {
        textContent.pop_back();
    }

    map<char, int> letterStatistics;
    int totalLetterCount = 0;

    map<string, int> bigramStatistics;
    int totalBigramCount = 0;

    for (size_t currentPosition = 0; currentPosition < textContent.length(); ++currentPosition) {
        char currentChar = tolower(textContent[currentPosition]);
        
        if (isalpha(currentChar)) {
            letterStatistics[currentChar]++;
            ++totalLetterCount;
        }

        if (currentPosition < textContent.length() - 1) {
            char nextChar = tolower(textContent[currentPosition + 1]);
            if (isalpha(currentChar) && isalpha(nextChar)) {
                string currentBigram = string(1, currentChar) + nextChar;
                bigramStatistics[currentBigram]++;
                ++totalBigramCount;
            }
        }
    }

    cout << "ЧАСТОТА ПОВТОРЕНИЯ БУКВ" << endl;
    
    if (letterStatistics.empty()) {
        cout << "В тексте не найдено букв!" << endl;
    } else {
        cout << fixed << setprecision(3);
        cout << setw(8) << "Буква" << setw(12) << "Количество" << setw(12) << "Частота %" << endl;
        
        for (const auto& letterData : letterStatistics) {
            double frequencyPercent = (double)letterData.second / totalLetterCount * percentageMultiplier;
            cout << setw(8) << letterData.first 
                 << setw(12) << letterData.second 
                 << setw(12) << frequencyPercent << endl;
        }
    }

    cout << "ЧАСТОТА ДВУХБУКВЕННЫХ СОЧЕТАНИЙ" << endl;
    
    if (bigramStatistics.empty()) {
        cout << "В тексте не найдено двухбуквенных сочетаний!" << endl;
    } else {
        cout << fixed << setprecision(3);
        cout << setw(10) << "Сочетание" << setw(12) << "Количество" << setw(12) << "Частота %" << endl;
        
        for (const auto& bigramData : bigramStatistics) {
            double frequencyPercent = (double)bigramData.second / totalBigramCount * percentageMultiplier;
            cout << setw(10) << bigramData.first 
                 << setw(12) << bigramData.second 
                 << setw(12) << frequencyPercent << endl;
        }
    }

    return 0;
}