#include <iostream>
#include <cstring>

using namespace std;

int main() 
{

    int count = 0;
    char s[256];
    cout << "Введите строку (до 255 символов, в конце точка): ";
    cin.getline(s, 256);

    char* word = strtok(s, " .");

    char firstWord[256];
    strcpy(firstWord, word);

    cout << endl << "Первое слово: " << firstWord << endl;
    cout << "Слова совпадающие с первым: ";

    while (word != NULL) {
        if (strcmp(word, firstWord) == 0) {
            cout << word << " ";
            count++;
        }
        word = strtok(NULL, " .");
    }

    cout << endl << "Всего совпадений: " << count << endl;

    return 0;
}