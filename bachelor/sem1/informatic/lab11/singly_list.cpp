#include <iostream>
#include <climits>

using namespace std;

// Структура одного узла
struct Node
{
    int value;
    Node* next = nullptr;
};

// Структура однонаправленного списка
struct List
{
    Node* head = nullptr;
    int size = 0;
};

// Выводит элементы списка
void printElements(List* list)
{
    Node* p = list->head;

    if(p == nullptr)
    {
        cout << " (пусто)";
    }

    while(p != nullptr)
    {
        cout << " " << p->value;
        p = p->next;
    }
    cout << endl;
}

// Добавляет число в начало списка
void addFront(List* list, int x)
{
    Node* p = new Node;
    p->value = x;
    p->next = list->head;
    list->head = p;
    list->size++;
}

// Добавляет число в конец списка
void addBack(List* list, int x)
{
    if(list->size == 0)
    {
        addFront(list, x);
        return;
    }

    Node* last = list->head;

    // Ищем последний узел
    while(last->next != nullptr)
    {
        last = last->next;
    }

    Node* p = new Node;
    p->value = x;
    p->next = nullptr;
    last->next = p;
    list->size++;
}

// Удаляет первый узел списка
void removeFront(List* list)
{
    if(list->head == nullptr)
    {
        return;
    }

    Node* old = list->head;
    list->head = list->head->next;
    delete old;
    list->size--;
}

// Возвращает узел перед заданным индексом
Node* previousNode(List* list, int index)
{
    if(index < 1 || index > list->size)
    {
        return nullptr;
    }

    Node* p = list->head;

    for(int i = 0; i < index - 1; i++)
    {
        p = p->next;
    }

    return p;
}

// Вставляет число по заданному индексу
void insertAt(List* list, int index, int x)
{
    if(index < 0 || index > list->size)
    {
        return;
    }

    if(index == 0)
    {
        addFront(list, x);
    }
    else if(index == list->size)
    {
        addBack(list, x);
    }
    else
    {
        Node* left = previousNode(list, index);

        Node* p = new Node;
        p->value = x;

        // Связываем новый узел с соседями
        p->next = left->next;
        left->next = p;

        list->size++;
    }
}

// Возвращает индекс первого совпадения или -1
int findIndex(List* list, int x)
{
    Node* p = list->head;
    int i = 0;

    while(p != nullptr)
    {
        if(p->value == x)
        {
            return i;
        }

        p = p->next;
        i++;
    }

    return -1;
}

// Вставляет число перед первым совпадением
void insertBefore(List* list, int target, int x)
{
    int i = findIndex(list, target);

    if(i != -1)
    {
        insertAt(list, i, x);
    }
}

// Вставляет число после первого совпадения
void insertAfter(List* list, int target, int x)
{
    int i = findIndex(list, target);

    if(i != -1)
    {
        insertAt(list, i + 1, x);
    }
}

// Вставляет K чисел из массива по заданному индексу
void insertK(List* list, int index, int newArr[], int k)
{
    if(index < 0 || index > list->size || k < 0)
    {
        return;
    }

    for(int i = 0; i < k; i++)
    {
        insertAt(list, index + i, newArr[i]);
    }
}

// Удаляет K элементов начиная с заданного индекса
void removeK(List* list, int index, int k)
{
    if(index < 0 || index > list->size ||
       k < 0 || k > list->size - index)
    {
        return;
    }

    for(int i = 0; i < k; i++)
    {
        if(index == 0)
        {
            removeFront(list);
        }
        else
        {
            Node* left = previousNode(list, index);
            Node* old = left->next;

            left->next = old->next;

            delete old;
            list->size--;
        }
    }
}

// Очищает список и освобождает память
void clearAll(List* list)
{
    while(list->head != nullptr)
    {
        removeFront(list);
    }
}

// Выводит список и выделяет отсортированную часть
void showStep(List* list, int step, Node* last)
{
    cout << "Шаг " << step << ": [";

    for(Node* p = list->head; p != nullptr; p = p->next)
    {
        if(p != list->head)
            cout << " ";

        cout << p->value;

        if(p == last)
            cout << "]";
    }

    cout << endl;
}

// Сортирует числа по возрастанию методом вставок
void insertionSort(List* list)
{
    int step = 1;

    cout << "\nСортировка вставками" << endl;
    cout << "До сортировки:";
    printElements(list);

    if(list->size < 2)
    {
        cout << "Сравнивать нечего" << endl;
        return;
    }

    cout << "[ ] — отсортированная часть" << endl;

    Node* current = list->head->next;

    while(current != nullptr)
    {
        int x = current->value;
        Node* p = list->head;

        // Ищем место для вставки
        while(p != current && p->value <= x)
        {
            p = p->next;
        }

        // Сдвигаем значения вправо
        while(p != current)
        {
            int temp = p->value;
            p->value = x;
            x = temp;
            p = p->next;
        }

        current->value = x;

        showStep(list, step, current);
        step++;

        current = current->next;
    }
}

// Запрашивает число в допустимых границах
bool readNumber(int& number, int minValue, int maxValue)
{
    while(cin >> number)
    {
        if(number >= minValue && number <= maxValue)
        {
            return true;
        }

        cout << "Введите число от " << minValue
             << " до " << maxValue << ": ";
    }

    return false;
}

// Запрашивает значение, которое уже есть в списке
bool readTarget(List* list, int& target)
{
    while(cin >> target)
    {
        if(findIndex(list, target) != -1)
        {
            return true;
        }

        cout << "Такого числа нет. Введите другое: ";
    }

    return false;
}

// Освобождает память при ошибке ввода
int inputError(List* list)
{
    cout << "Ввод прерван или введено нецелое число" << endl;
    clearAll(list);
    return 1;
}

int main()
{
    List mainList;

    int count, x, target, number, k;

    cout << "Однонаправленный список" << endl;

    // Создание списка
    cout << "Количество исходных элементов: ";

    if(!readNumber(count, 1, INT_MAX - 6))
        return inputError(&mainList);

    cout << "Введите исходные числа: ";

    for(int i = 0; i < count; i++)
    {
        if(!(cin >> x))
            return inputError(&mainList);

        addBack(&mainList, x);
    }

    cout << "Исходные элементы:";
    printElements(&mainList);

    // Добавление в начало
    cout << "Число для добавления в начало: ";

    if(!(cin >> x))
        return inputError(&mainList);

    addFront(&mainList, x);

    cout << "После добавления в начало:";
    printElements(&mainList);

    // Добавление в конец
    cout << "Число для добавления в конец: ";

    if(!(cin >> x))
        return inputError(&mainList);

    addBack(&mainList, x);

    cout << "После добавления в конец:";
    printElements(&mainList);

    // Добавление по индексу
    cout << "Индекс вставки (от 0 до "
         << mainList.size << "): ";

    if(!readNumber(number, 0, mainList.size))
        return inputError(&mainList);

    cout << "Новое число: ";

    if(!(cin >> x))
        return inputError(&mainList);

    insertAt(&mainList, number, x);

    cout << "После вставки по индексу:";
    printElements(&mainList);

    // Добавление перед заданным числом
    cout << "Перед каким числом вставить элемент? ";

    if(!readTarget(&mainList, target))
        return inputError(&mainList);

    cout << "Новое число: ";

    if(!(cin >> x))
        return inputError(&mainList);

    insertBefore(&mainList, target, x);

    cout << "После вставки перед числом:";
    printElements(&mainList);

    // Добавление после заданного числа
    cout << "После какого числа вставить элемент? ";

    if(!readTarget(&mainList, target))
        return inputError(&mainList);

    cout << "Новое число: ";

    if(!(cin >> x))
        return inputError(&mainList);

    insertAfter(&mainList, target, x);

    cout << "После вставки за числом:";
    printElements(&mainList);

    // Удаление K элементов
    cout << "Сколько элементов удалить и затем добавить (K от 1 до "
         << mainList.size << ")? ";

    if(!readNumber(k, 1, mainList.size))
        return inputError(&mainList);

    cout << "Номер первого удаляемого элемента (от 1 до "
         << mainList.size - k + 1 << "): ";

    if(!readNumber(number, 1, mainList.size - k + 1))
        return inputError(&mainList);

    removeK(&mainList, number - 1, k);

    cout << "После удаления:";
    printElements(&mainList);

    // Добавление K элементов
    cout << "Номер для вставки группы (от 1 до "
         << mainList.size + 1 << "): ";

    if(!readNumber(number, 1, mainList.size + 1))
        return inputError(&mainList);

    cout << "Введите новые числа (K = " << k << "): ";

    int* newArr = new int[k];

    for(int i = 0; i < k; i++)
    {
        if(!(cin >> newArr[i]))
        {
            delete[] newArr;
            return inputError(&mainList);
        }
    }

    insertK(&mainList, number - 1, newArr, k);
    delete[] newArr;

    cout << "После вставки группы:";
    printElements(&mainList);

    // Сортировка вставками
    insertionSort(&mainList);

    cout << "После сортировки вставками:";
    printElements(&mainList);

    // Очистка списка
    clearAll(&mainList);

    cout << "После очистки:";
    printElements(&mainList);

    return 0;
}