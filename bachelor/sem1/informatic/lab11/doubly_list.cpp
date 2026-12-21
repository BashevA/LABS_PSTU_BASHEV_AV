// Лабораторная работа № 11. Двунаправленный список.
// Индексы начинаются с нуля. Разрешена вставка сразу за последним элементом.
#include <iostream>
#include <climits>

using namespace std;

// Один узел хранит число и адрес следующего узла.
struct Node
{
    int value;
    Node* next;
    Node* prev;  // Адрес предыдущего узла.
};

// В начале узлов ещё нет.
Node* head = nullptr;  // Начало.
Node* tail = nullptr;  // Конец.
int n = 0;  // Сколько чисел сейчас хранится.

// Проходим по узлам от первого до последнего.
void printElements()
{
    Node* p = head;
    if(p == nullptr)
    {
        cout << " (пусто)";
    }

    while(p != nullptr)
    {
        cout << " " << p->value;
        p = p->next;  // Переходим к следующему узлу.
    }
    cout << endl;
}

// Добавляем число в начало.
void addFront(int x)
{
    Node* p = new Node;  // Выделяем память для нового узла.
    p->value = x;
    p->next = head;  // За новым узлом идёт прежний первый узел.
    p->prev = nullptr;
    if(head != nullptr)
    {
        head->prev = p;
    }
    if(n == 0)
    {
        tail = p;  // Пока узел один, он же последний.
    }
    head = p;
    n++;
}

// Добавляем число в конец.
void addBack(int x)
{
    if(n == 0)
    {
        addFront(x);
        return;
    }

    Node* p = new Node;
    p->value = x;
    p->next = nullptr;
    p->prev = tail;
    tail->next = p;
    tail = p;
    n++;
}

// Удаляем первый узел.
void removeFront()
{
    if(head == nullptr)
    {
        return;
    }

    Node* old = head;
    head = head->next;  // Второй узел становится первым.
    if(head != nullptr)
    {
        head->prev = nullptr;
    }
    if(head == nullptr)
    {
        tail = nullptr;
    }
    delete old;  // Освобождаем память старого узла.
    n--;
}

// Находим узел, который стоит перед указанным индексом (index > 0).
Node* previousNode(int index)
{
    Node* p = head;
    for(int i = 0; i < index - 1; i++)
    {
        p = p->next;
    }
    return p;
}

// Добавление по индексу
void insertAt(int index, int x)
{
    if(index < 0 || index > n)
    {
        return;
    }

    if(index == 0)
    {
        addFront(x);
    }
    else if(index == n)
    {
        addBack(x);
    }
    else
    {
        Node* left = previousNode(index);
        Node* p = new Node;
        p->value = x;
        p->next = left->next;  // Запоминаем правого соседа.
        p->prev = left;
        p->next->prev = p;  // Обновляем обратную связь.
        left->next = p;  // Связываем левого соседа с новым узлом.
        n++;
    }
}

// Ищем первое совпадение.
int findIndex(int x)
{
    Node* p = head;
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
    return -1;  // Такого числа нет.
}

// Добавление перед первым найденным числом
void insertBefore(int target, int x)
{
    int i = findIndex(target);
    if(i != -1)
    {
        insertAt(i, x);
    }
}

// Добавление после первого найденного числа
void insertAfter(int target, int x)
{
    int i = findIndex(target);
    if(i != -1)
    {
        insertAt(i + 1, x);
    }
}

// Вставляем k чисел из массива по порядку.
void insertK(int index, int newArr[], int k)
{
    if(index < 0 || index > n)
    {
        return;
    }
    for(int i = 0; i < k; i++)
    {
        insertAt(index + i, newArr[i]);
    }
}

// Удаление k элементов с заданного индекса
void removeK(int index, int k)
{
    if(index < 0 || index > n || k < 0 || k > n - index)
    {
        return;
    }

    // После удаления следующий элемент занимает тот же индекс.
    for(int i = 0; i < k; i++)
    {
        if(index == 0)
        {
            removeFront();
        }
        else
        {
            Node* left = previousNode(index);
            Node* old = left->next;
            left->next = old->next;  // Пропускаем удаляемый узел.
            if(old->next != nullptr)
            {
                old->next->prev = left;
            }
            if(old == tail)
            {
                tail = left;
            }
            delete old;
            n--;
        }
    }
}

// Очистка памяти
void clearAll()
{
    while(head != nullptr)
    {
        removeFront();  // Удаляем по одному, пока не останется узлов.
    }
}

// Выделяет скобками отсортированную часть списка
void showStep(int step, const Node* last)
{
    cout << "Шаг " << step << ": [";
    for(const Node* p = head; p != nullptr; p = p->next)
    {
        if(p != head) cout << " ";
        cout << p->value;
        if(p == last) cout << "]";
    }
    cout << endl;
}

// Сортировка вставками
void insertionSort()
{
    int step = 1;
    cout << "\nСортировка вставками" << endl;
    cout << "До сортировки:";
    printElements();
    if(n < 2)
    {
        cout << "Сравнивать нечего" << endl;
        return;
    }
    cout << "[ ] — отсортированная часть" << endl;
    // Считаем первый элемент отсортированным.
    for(Node* p = head->next; p != nullptr; p = p->next)
    {
        int value = p->value;
        Node* place = p;
        // Идём назад и сдвигаем большие числа на одну позицию вправо.
        while(place->prev != nullptr && place->prev->value > value)
        {
            place->value = place->prev->value;
            place = place->prev;
        }
        place->value = value;  // Вставляем число на найденное место.
        showStep(step, p);
        step++;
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
        cout << "Введите число от " << minValue << " до " << maxValue << ": ";
    }
    return false;
}

// Запрашивает значение, которое уже есть в списке
bool readTarget(int& target)
{
    while(cin >> target)
    {
        if(findIndex(target) != -1)
        {
            return true;
        }
        cout << "Такого числа нет. Введите другое: ";
    }
    return false;
}

// Выполняет все действия по порядку
void run()
{
    int count, x, target, number, k;

    cout << "Двунаправленный список" << endl;
    cout << "Количество исходных элементов: ";
    if(!readNumber(count, 1, INT_MAX - 6)) return;

    cout << "Введите исходные числа: ";
    for(int i = 0; i < count; i++)
    {
        if(!(cin >> x)) return;
        addBack(x);
    }
    cout << "Исходные элементы:";
    printElements();

    cout << "Число для добавления в начало: ";
    if(!(cin >> x)) return;
    addFront(x);
    cout << "После добавления в начало:";
    printElements();

    cout << "Число для добавления в конец: ";
    if(!(cin >> x)) return;
    addBack(x);
    cout << "После добавления в конец:";
    printElements();

    cout << "Индекс вставки (от 0 до " << n << "): ";
    if(!readNumber(number, 0, n)) return;
    cout << "Новое число: ";
    if(!(cin >> x)) return;
    insertAt(number, x);
    cout << "После вставки по индексу:";
    printElements();

    cout << "Перед каким числом вставить элемент? ";
    if(!readTarget(target)) return;
    cout << "Новое число: ";
    if(!(cin >> x)) return;
    insertBefore(target, x);
    cout << "После вставки перед числом:";
    printElements();

    cout << "После какого числа вставить элемент? ";
    if(!readTarget(target)) return;
    cout << "Новое число: ";
    if(!(cin >> x)) return;
    insertAfter(target, x);
    cout << "После вставки за числом:";
    printElements();

    cout << "Сколько элементов удалить и затем добавить (K от 1 до " << n << ")? ";
    if(!readNumber(k, 1, n)) return;
    cout << "Номер первого удаляемого элемента (от 1 до " << n - k + 1 << "): ";
    if(!readNumber(number, 1, n - k + 1)) return;
    removeK(number - 1, k);
    cout << "После удаления:";
    printElements();

    cout << "Номер для вставки группы (от 1 до " << n + 1 << "): ";
    if(!readNumber(number, 1, n + 1)) return;
    cout << "Введите новые числа (K = " << k << "): ";
    int* newArr = new int[k];
    for(int i = 0; i < k; i++)
    {
        if(!(cin >> newArr[i]))
        {
            delete[] newArr;
            return;
        }
    }
    insertK(number - 1, newArr, k);
    delete[] newArr;
    cout << "После вставки группы:";
    printElements();

    insertionSort();
    cout << "После сортировки вставками:";
    printElements();
}

int main()
{
    run();
    if(!cin)
    {
        cout << "Ввод прерван или введено нецелое число" << endl;
    }
    clearAll();
    cout << "После очистки:";
    printElements();

    return 0;
}
