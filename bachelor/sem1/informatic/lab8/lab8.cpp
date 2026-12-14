#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <limits>
using namespace std;

const int LEN = 40;
const char* FILE_NAME = "people.dat";
const char* TEMP_NAME = "temp.dat";

struct Person
{
    char surname[LEN];
    char name[LEN];
    char patronymic[LEN];
    int year;
    int height;
    int weight;
};

void inputString(const char* prompt, char* s)
{
    while (true)
    {
        cout << prompt;
        cin >> ws;
        cin.getline(s, LEN);
        if (cin.eof()) exit(0);
        if (!cin.fail()) return;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Слишком длинная строка, повторите.\n";
    }
}

int inputInt(const char* prompt, int low, int high)
{
    int x;
    while (true)
    {
        cout << prompt;
        if (cin >> x && x >= low && x <= high) return x;
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Ошибка: введите целое число от " << low << " до " << high << ".\n";
    }
}

Person makePerson()
{
    Person p = {};
    inputString("Фамилия: ", p.surname);
    inputString("Имя: ", p.name);
    inputString("Отчество: ", p.patronymic);
    p.year = inputInt("Год рождения: ", 1900, 2026);
    p.height = inputInt("Рост (см): ", 30, 260);
    p.weight = inputInt("Вес (кг): ", 1, 400);
    return p;
}

bool writePerson(FILE* f, const Person& p)
{
    if (fwrite(&p, sizeof(Person), 1, f) != 1)
    {
        perror("Ошибка записи в файл");
        return false;
    }
    return true;
}

bool createFile(const char* fileName)
{
    FILE* f = fopen(fileName, "wb");
    if (!f) { perror("Ошибка при открытии файла"); return false; }

    int n = inputInt("Сколько людей ввести (5-100)? ", 5, 100);
    bool ok = true;
    for (int i = 0; i < n && ok; i++)
    {
        cout << "\n--- Человек " << i + 1 << " ---\n";
        ok = writePerson(f, makePerson());
    }
    if (fclose(f) != 0) { perror("Ошибка при закрытии файла"); ok = false; }
    return ok;
}

void printFile(const char* fileName)
{
    FILE* f = fopen(fileName, "rb");
    if (!f) { perror("Ошибка при открытии файла"); return; }

    Person p;
    int i = 0;
    cout << "\nСодержимое файла:\n";
    while (fread(&p, sizeof(Person), 1, f) == 1)
        cout << ++i << ". " << p.surname << ' ' << p.name << ' ' << p.patronymic
             << ", " << p.year << " г.р., рост " << p.height
             << " см, вес " << p.weight << " кг\n";
    if (ferror(f)) perror("Ошибка чтения файла");
    else if (i == 0) cout << "Файл пуст.\n";
    fclose(f);
}

bool matchesSize(const Person& p, int height, int weight)
{
    return p.height == height && p.weight == weight;
}

int findBySurname(const char* fileName, const char* surname)
{
    FILE* f = fopen(fileName, "rb");
    if (!f) { perror("Ошибка при открытии файла"); return -1; }

    Person p;
    int i = 0, result = -1;
    while (result == -1 && fread(&p, sizeof(Person), 1, f) == 1)
    {
        if (strcmp(p.surname, surname) == 0) result = i;
        i++;
    }
    if (ferror(f)) perror("Ошибка чтения файла");
    fclose(f);
    return result;
}

bool replaceFile(const char* fileName)
{
    if (remove(fileName) != 0 || rename(TEMP_NAME, fileName) != 0)
    {
        perror("Ошибка при замене файла");
        return false;
    }
    return true;
}

void deleteBySize(const char* fileName, int height, int weight)
{
    FILE* in = fopen(fileName, "rb");
    if (!in) { perror("Ошибка при открытии файла"); return; }
    FILE* out = fopen(TEMP_NAME, "wb");
    if (!out) { perror("Ошибка при открытии файла"); fclose(in); return; }

    Person p;
    int deleted = 0;
    bool ok = true;
    while (ok && fread(&p, sizeof(Person), 1, in) == 1)
    {
        if (matchesSize(p, height, weight)) deleted++;
        else ok = writePerson(out, p);
    }
    if (ferror(in)) { perror("Ошибка чтения файла"); ok = false; }
    fclose(in);
    if (fclose(out) != 0) { perror("Ошибка при закрытии файла"); ok = false; }

    if (!ok) { remove(TEMP_NAME); return; }
    if (replaceFile(fileName))
        cout << "Удалено записей: " << deleted << '\n';
}

void addAfterSurname(const char* fileName, const char* surname)
{
    int pos = findBySurname(fileName, surname);
    if (pos == -1)
    {
        cout << "Человек с фамилией " << surname << " не найден.\n";
        return;
    }
    cout << "\nВведите данные нового человека:\n";
    Person added = makePerson();

    FILE* in = fopen(fileName, "rb");
    if (!in) { perror("Ошибка при открытии файла"); return; }
    FILE* out = fopen(TEMP_NAME, "wb");
    if (!out) { perror("Ошибка при открытии файла"); fclose(in); return; }

    Person p;
    int i = 0;
    bool ok = true;
    while (ok && fread(&p, sizeof(Person), 1, in) == 1)
    {
        ok = writePerson(out, p);
        if (ok && i == pos) ok = writePerson(out, added);
        i++;
    }
    if (ferror(in)) { perror("Ошибка чтения файла"); ok = false; }
    fclose(in);
    if (fclose(out) != 0) { perror("Ошибка при закрытии файла"); ok = false; }

    if (!ok) { remove(TEMP_NAME); return; }
    if (replaceFile(fileName))
        cout << "Запись добавлена.\n";
}

int main()
{
    if (!createFile(FILE_NAME)) return 1;
    printFile(FILE_NAME);

    cout << "\n=== Удаление по росту и весу ===\n";
    int height = inputInt("Рост (см): ", 30, 260);
    int weight = inputInt("Вес (кг): ", 1, 400);
    deleteBySize(FILE_NAME, height, weight);
    printFile(FILE_NAME);

    cout << "\n=== Добавление после фамилии ===\n";
    char surname[LEN];
    inputString("Фамилия: ", surname);
    addAfterSurname(FILE_NAME, surname);
    printFile(FILE_NAME);
    return 0;
}
