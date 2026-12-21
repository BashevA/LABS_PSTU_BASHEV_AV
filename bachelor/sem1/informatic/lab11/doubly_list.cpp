#include <iostream>
#include <climits>

using namespace std;

struct Node
{
    int value;
    Node* next;
    Node* prev;
};

Node* head = nullptr;
Node* tail = nullptr;
int n = 0;

// Выводит элементы списка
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
        p = p->next;
    }
    cout << endl;
}

// Добавляет число в начало списка
void addFront(int x)
{
    Node* p = new Node;
    p->value = x;
    p->next = head;
    p->prev = nullptr;
    if(head != nullptr)
    {
        head->prev = p;
    }
    if(n == 0)
    {
        tail = p;
    }
    head = p;
    n++;
}

// Добавляет число в конец списка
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

// Удаляет первый узел списка
void removeFront()
{
    if(head == nullptr)
    {
        return;
    }

    Node* old = head;
    head = head->next;
    if(head != nullptr)
    {
        head->prev = nullptr;
    }
    if(head == nullptr)
    {
        tail = nullptr;
    }
    delete old;
    n--;
}

// Возвращает узел перед заданным индексом
Node* previousNode(int index)
{
    Node* p = head;
    for(int i = 0; i < index - 1; i++)
    {
        p = p->next;
    }
    return p;
}

// Вставляет число по заданному индексу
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
        p->next = left->next;
        p->prev = left;
        p->next->prev = p;
        left->next = p;
        n++;
    }
}

// Возвращает индекс первого совпадения или -1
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
    return -1;
}

// Вставляет число перед первым совпадением
void insertBefore(int target, int x)
{
    int i = findIndex(target);
    if(i != -1)
    {
        insertAt(i, x);
    }
}

// Вставляет число после первого совпадения
void insertAfter(int target, int x)
{
    int i = findIndex(target);
    if(i != -1)
    {
        insertAt(i + 1, x);
    }
}

// Вставляет k чисел из массива по заданному индексу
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

// Удаляет k элементов начиная с заданного индекса
void removeK(int index, int k)
{
    if(index < 0 || index > n || k < 0 || k > n - index)
    {
        return;
    }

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
            left->next = old->next;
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

// Очищает список и освобождает память
void clearAll()
{
    while(head != nullptr)
    {
        removeFront();
    }
}

// Выводит список и выделяет отсортированную часть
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

// Сортирует числа по возрастанию методом вставок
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
    for(Node* p = head->next; p != nullptr; p = p->next)
    {
        int value = p->value;
        Node* place = p;
        while(place->prev != nullptr && place->prev->value > value)
        {
            place->value = place->prev->value;
            place = place->prev;
        }
        place->value = value;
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

// Освобождает память при ошибке ввода
int inputError()
{
    cout << "Ввод прерван или введено нецелое число" << endl;
    clearAll();
    return 1;
}

int main()
{
    int count, x, target, number, k;

    cout << "Двунаправленный список" << endl;
    cout << "Количество исходных элементов: ";
    if(!readNumber(count, 1, INT_MAX - 6)) return inputError();

    cout << "Введите исходные числа: ";
    for(int i = 0; i < count; i++)
    {
        if(!(cin >> x)) return inputError();
        addBack(x);
    }
    cout << "Исходные элементы:";
    printElements();

    cout << "Число для добавления в начало: ";
    if(!(cin >> x)) return inputError();
    addFront(x);
    cout << "После добавления в начало:";
    printElements();

    cout << "Число для добавления в конец: ";
    if(!(cin >> x)) return inputError();
    addBack(x);
    cout << "После добавления в конец:";
    printElements();

    cout << "Индекс вставки (от 0 до " << n << "): ";
    if(!readNumber(number, 0, n)) return inputError();
    cout << "Новое число: ";
    if(!(cin >> x)) return inputError();
    insertAt(number, x);
    cout << "После вставки по индексу:";
    printElements();

    cout << "Перед каким числом вставить элемент? ";
    if(!readTarget(target)) return inputError();
    cout << "Новое число: ";
    if(!(cin >> x)) return inputError();
    insertBefore(target, x);
    cout << "После вставки перед числом:";
    printElements();

    cout << "После какого числа вставить элемент? ";
    if(!readTarget(target)) return inputError();
    cout << "Новое число: ";
    if(!(cin >> x)) return inputError();
    insertAfter(target, x);
    cout << "После вставки за числом:";
    printElements();

    cout << "Сколько элементов удалить и затем добавить (K от 1 до " << n << ")? ";
    if(!readNumber(k, 1, n)) return inputError();
    cout << "Номер первого удаляемого элемента (от 1 до " << n - k + 1 << "): ";
    if(!readNumber(number, 1, n - k + 1)) return inputError();
    removeK(number - 1, k);
    cout << "После удаления:";
    printElements();

    cout << "Номер для вставки группы (от 1 до " << n + 1 << "): ";
    if(!readNumber(number, 1, n + 1)) return inputError();
    cout << "Введите новые числа (K = " << k << "): ";
    int* newArr = new int[k];
    for(int i = 0; i < k; i++)
    {
        if(!(cin >> newArr[i]))
        {
            delete[] newArr;
            return inputError();
        }
    }
    insertK(number - 1, newArr, k);
    delete[] newArr;
    cout << "После вставки группы:";
    printElements();

    insertionSort();
    cout << "После сортировки вставками:";
    printElements();

    clearAll();
    cout << "После очистки:";
    printElements();

    return 0;
}
