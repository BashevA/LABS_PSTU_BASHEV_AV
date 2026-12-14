#include <iostream>
#include <cstdio>
using namespace std;

// формирование файла F1 (10 строк)
void createFile(const char* name) {
    FILE* f = fopen(name, "w");
    if (f == NULL) {
        cout << "Ошибка при открытии файла " << name << "\n";
        return;
    }
    fputs("Солнце встаёт на востоке\n", f);
    fputs("Птицы поют по утрам\n", f);
    fputs("Кошка спит на диване\n", f);
    fputs("Дети играют в парке\n", f);
    fputs("Река течёт к морю\n", f);
    fputs("Зимой идёт снег\n", f);
    fputs("Весной цветут цветы\n", f);
    fputs("Мы изучаем программирование\n", f);
    fputs("Файлы хранят данные на диске\n", f);
    fputs("Практика делает мастера\n", f);
    fclose(f);
}

// печать файла
void printFile(const char* name) {
    FILE* f = fopen(name, "r");
    if (f == NULL) {
        cout << "Ошибка при открытии файла " << name << "\n";
        return;
    }
    char buf[255];
    while (fgets(buf, 255, f) != NULL)
        cout << buf;
    fclose(f);
}

// копирование строк с номера from по номер to из файла src в файл dst
void copyLines(const char* src, const char* dst, int from, int to) {
    FILE* in = fopen(src, "r");
    FILE* out = fopen(dst, "w");
    if (in == NULL || out == NULL) {
        cout << "Ошибка при открытии файла\n";
        return;
    }
    char buf[255];
    int num = 1;                            // номер текущей строки
    while (fgets(buf, 255, in) != NULL) {
        if (num >= from && num <= to)
            fputs(buf, out);
        num++;
    }
    fclose(in);
    fclose(out);
}

// проверка: русская гласная ли буква, с которой начинается c (буква = 2 байта)
bool isVowel(const char* c) {
    const char* vowels = "аеёиоуыэюяАЕЁИОУЫЭЮЯ";
    for (int k = 0; vowels[k] != '\0'; k += 2)
        if (c[0] == vowels[k] && c[1] == vowels[k + 1])
            return true;
    return false;
}

// подсчёт гласных букв в файле
int countVowels(const char* name) {
    FILE* f = fopen(name, "r");
    if (f == NULL) {
        cout << "Ошибка при открытии файла " << name << "\n";
        return 0;
    }
    char buf[255];
    int count = 0;
    while (fgets(buf, 255, f) != NULL) {
        for (int i = 0; buf[i] != '\0'; i++) {
            if (isVowel(&buf[i])) {
                count++;
                i++;                        // пропускаем второй байт буквы
            }
        }
    }
    fclose(f);
    return count;
}

int main() {
    int K = 3;                              // начальная строка

    createFile("F1.txt");
    cout << "Файл F1:\n";
    printFile("F1.txt");

    copyLines("F1.txt", "F2.txt", K, K + 5);
    cout << "\nФайл F2 (строки с " << K << " по " << K + 5 << "):\n";
    printFile("F2.txt");

    cout << "\nКоличество гласных букв в F2: " << countVowels("F2.txt") << "\n";
    return 0;
}