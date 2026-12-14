#include <climits>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <limits>
using namespace std;

const char* FILE_NAME = "list.dat";
const int MAX_COUNT = 1000;

struct point
{
    int key;
    point* next;
};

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

point* makePoint(int key)
{
    point* p = new point;
    p->key = key;
    p->next = NULL;
    return p;
}

int listLength(const point* first)
{
    int n = 0;
    for (const point* p = first; p != NULL; p = p->next) n++;
    return n;
}

point* insertAt(point* first, int number, int key)
{
    point* added = makePoint(key);
    if (number == 1)
    {
        added->next = first;
        return added;
    }
    point* p = first;
    for (int i = 1; i < number - 1; i++) p = p->next;
    added->next = p->next;
    p->next = added;
    return first;
}

point* createList(int n)
{
    point* first = NULL;
    point* last = NULL;
    for (int i = 1; i <= n; i++)
    {
        cout << "Элемент " << i << ". ";
        point* p = makePoint(inputInt("Ключ: ", INT_MIN, INT_MAX));
        if (first == NULL) first = p;
        else last->next = p;
        last = p;
    }
    return first;
}

point* addElements(point* first, int number, int k)
{
    if (number < 1 || number > listLength(first) + 1)
    {
        cout << "Добавление невозможно: неверный номер.\n";
        return first;
    }
    for (int i = 0; i < k; i++)
    {
        cout << "Новый элемент с номером " << number + i << ". ";
        first = insertAt(first, number + i, inputInt("Ключ: ", INT_MIN, INT_MAX));
    }
    return first;
}

point* deleteElements(point* first, int number, int k)
{
    if (number < 1 || number > listLength(first))
    {
        cout << "Удаление невозможно: элемента с таким номером нет.\n";
        return first;
    }
    point* prev = NULL;
    point* p = first;
    for (int i = 1; i < number; i++)
    {
        prev = p;
        p = p->next;
    }
    int deleted = 0;
    while (p != NULL && deleted < k)
    {
        point* next = p->next;
        delete p;
        p = next;
        deleted++;
    }
    if (prev == NULL) first = p;
    else prev->next = p;
    cout << "Удалено элементов: " << deleted << '\n';
    return first;
}

void printList(const point* first)
{
    if (first == NULL)
    {
        cout << "Список пустой\n";
        return;
    }
    cout << "Список: ";
    for (const point* p = first; p != NULL; p = p->next) cout << p->key << ' ';
    cout << '\n';
}

bool saveList(const point* first, const char* fileName)
{
    FILE* f = fopen(fileName, "wb");
    if (f == NULL)
    {
        perror("Ошибка при открытии файла");
        return false;
    }
    bool ok = true;
    for (const point* p = first; p != NULL && ok; p = p->next)
        if (fwrite(&p->key, sizeof(p->key), 1, f) != 1)
        {
            perror("Ошибка записи в файл");
            ok = false;
        }
    if (fclose(f) != 0)
    {
        perror("Ошибка при закрытии файла");
        ok = false;
    }
    return ok;
}

point* destroyList(point* first)
{
    while (first != NULL)
    {
        point* next = first->next;
        delete first;
        first = next;
    }
    return NULL;
}

point* loadList(const char* fileName)
{
    FILE* f = fopen(fileName, "rb");
    if (f == NULL)
    {
        perror("Ошибка при открытии файла");
        return NULL;
    }
    point* first = NULL;
    point* last = NULL;
    int key;
    while (fread(&key, sizeof(key), 1, f) == 1)
    {
        point* p = makePoint(key);
        if (first == NULL) first = p;
        else last->next = p;
        last = p;
    }
    if (ferror(f)) perror("Ошибка чтения файла");
    fclose(f);
    return first;
}

int main()
{
    point* first = createList(inputInt("Количество элементов: ", 1, MAX_COUNT));
    printList(first);

    cout << "\n=== Удаление ===\n";
    int number = inputInt("Начиная с какого номера удалить: ", 1, listLength(first));
    int k = inputInt("Сколько элементов удалить (K): ", 1,
                     listLength(first) - number + 1);
    first = deleteElements(first, number, k);
    printList(first);

    cout << "\n=== Добавление ===\n";
    number = inputInt("Начиная с какого номера добавить: ", 1, listLength(first) + 1);
    k = inputInt("Сколько элементов добавить (K): ", 1, MAX_COUNT);
    first = addElements(first, number, k);
    printList(first);

    cout << "\n=== Запись в файл и уничтожение списка ===\n";
    if (!saveList(first, FILE_NAME))
    {
        first = destroyList(first);
        return 1;
    }
    first = destroyList(first);
    printList(first);

    cout << "\n=== Восстановление из файла ===\n";
    first = loadList(FILE_NAME);
    printList(first);

    first = destroyList(first);
    return 0;
}
