#include <iostream>
#include <climits>

using namespace std;

struct Node
{
    int value;
    Node* next;
};

struct Queue
{
    Node* head = nullptr;
    Node* tail = nullptr;
    int size = 0;
};

// Проверяет, пуста ли очередь
bool empty(const Queue* mainQueue)
{
    return mainQueue->head == nullptr;
}

// Добавляет число в конец очереди
void push(Queue* mainQueue, int x)
{
    Node* p = new Node;
    p->value = x;
    p->next = nullptr;

    if(empty(mainQueue))
    {
        mainQueue->head = p;
    }
    else
    {
        mainQueue->tail->next = p;
    }
    mainQueue->tail = p;
    mainQueue->size++;
}

// Возвращает первое число очереди без удаления
int front(const Queue* mainQueue)
{
    if(empty(mainQueue))
    {
        cout << "Очередь пуста" << endl;
        return 0;
    }
    return mainQueue->head->value;
}

// Удаляет первый узел очереди и освобождает память
void pop(Queue* mainQueue)
{
    if(empty(mainQueue))
    {
        return;
    }

    Node* old = mainQueue->head;
    mainQueue->head = old->next;
    if(empty(mainQueue))
    {
        mainQueue->tail = nullptr;
    }
    delete old;
    mainQueue->size--;
}

// Выводит очередь от начала до конца
void printElements(const Queue* mainQueue, bool newLine = true)
{
    if(empty(mainQueue))
    {
        cout << " (пусто)";
    }

    const Node* p = mainQueue->head;
    while(p != nullptr)
    {
        cout << " " << p->value;
        p = p->next;
    }
    if(newLine) cout << endl;
}

// Возвращает индекс первого совпадения или -1
int findIndex(const Queue* mainQueue, int target)
{
    const Node* p = mainQueue->head;
    int i = 0;
    while(p != nullptr)
    {
        if(p->value == target)
        {
            return i;
        }
        p = p->next;
        i++;
    }
    return -1;
}

// Переносит все элементы из одной очереди в другую
void transfer(Queue* fromQueue, Queue* toQueue)
{
    while(!empty(fromQueue))
    {
        push(toQueue, front(fromQueue));
        pop(fromQueue);
    }
}

// Вставляет k чисел из массива по заданному индексу
void insertK(Queue* mainQueue, int index, const int arr[], int k)
{
    int size = mainQueue->size;
    if(index < 0 || index > size || k <= 0)
    {
        return;
    }

    Queue tempQueue;

    for(int i = 0; i < index; i++)
    {
        push(&tempQueue, front(mainQueue));
        pop(mainQueue);
    }

    for(int i = 0; i < k; i++)
    {
        push(&tempQueue, arr[i]);
    }

    transfer(mainQueue, &tempQueue);
    transfer(&tempQueue, mainQueue);
}

// Удаляет k элементов начиная с заданного индекса
void removeK(Queue* mainQueue, int index, int k)
{
    int size = mainQueue->size;
    if(index < 0 || index > size || k <= 0 || k > size - index)
    {
        return;
    }

    Queue tempQueue;

    for(int i = 0; i < index; i++)
    {
        push(&tempQueue, front(mainQueue));
        pop(mainQueue);
    }

    for(int i = 0; i < k; i++)
    {
        pop(mainQueue);
    }

    transfer(mainQueue, &tempQueue);
    transfer(&tempQueue, mainQueue);
}

// Вставляет число по заданному индексу
void insertAt(Queue* mainQueue, int index, int x)
{
    int arr[] = {x};
    insertK(mainQueue, index, arr, 1);
}

// Добавляет число в начало очереди
void addFront(Queue* mainQueue, int x)
{
    insertAt(mainQueue, 0, x);
}

// Вставляет число перед первым совпадением
void insertBefore(Queue* mainQueue, int target, int x)
{
    int i = findIndex(mainQueue, target);
    if(i != -1)
    {
        insertAt(mainQueue, i, x);
    }
}

// Вставляет число после первого совпадения
void insertAfter(Queue* mainQueue, int target, int x)
{
    int i = findIndex(mainQueue, target);
    if(i != -1)
    {
        insertAt(mainQueue, i + 1, x);
    }
}

// Сортирует числа по возрастанию методом вставок
void insertionSort(Queue* mainQueue)
{
    int step = 1;
    Queue sortedQueue;
    cout << "\nСортировка вставками" << endl;
    cout << "До сортировки:";
    printElements(mainQueue);
    cout << "Основная очередь | Упорядоченная очередь" << endl;

    while(!empty(mainQueue))
    {
        int x = front(mainQueue);
        pop(mainQueue);
        Queue tempQueue;

        while(!empty(&sortedQueue) && front(&sortedQueue) <= x)
        {
            push(&tempQueue, front(&sortedQueue));
            pop(&sortedQueue);
        }

        push(&tempQueue, x);
        transfer(&sortedQueue, &tempQueue);
        transfer(&tempQueue, &sortedQueue);
        cout << "Шаг " << step << ":";
        printElements(mainQueue, false);
        cout << " |";
        printElements(&sortedQueue);
        step++;
    }

    transfer(&sortedQueue, mainQueue);
}

// Очищает очередь
void clearAll(Queue* mainQueue)
{
    while(!empty(mainQueue))
    {
        pop(mainQueue);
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

// Запрашивает значение, которое уже есть в очереди
bool readTarget(Queue& mainQueue, int& target)
{
    while(cin >> target)
    {
        if(findIndex(&mainQueue, target) != -1)
        {
            return true;
        }
        cout << "Такого числа нет. Введите другое: ";
    }
    return false;
}

// Освобождает память при ошибке ввода
int inputError(Queue* mainQueue)
{
    cout << "Ввод прерван или введено нецелое число" << endl;
    clearAll(mainQueue);
    return 1;
}

int main()
{
    Queue mainQueue;
    int count, x, target, number, k;

    cout << "Очередь (от начала)" << endl;
    cout << "Количество исходных элементов: ";
    if(!readNumber(count, 1, INT_MAX - 6)) return inputError(&mainQueue);

    cout << "Введите исходные числа: ";
    for(int i = 0; i < count; i++)
    {
        if(!(cin >> x)) return inputError(&mainQueue);
        push(&mainQueue, x);
    }
    cout << "Исходные элементы:";
    printElements(&mainQueue);

    cout << "Число для добавления в начало: ";
    if(!(cin >> x)) return inputError(&mainQueue);
    addFront(&mainQueue, x);
    cout << "После добавления в начало:";
    printElements(&mainQueue);

    cout << "Число для добавления в конец: ";
    if(!(cin >> x)) return inputError(&mainQueue);
    push(&mainQueue, x);
    cout << "После добавления в конец:";
    printElements(&mainQueue);

    cout << "Индекс вставки (от 0 до " << mainQueue.size << "): ";
    if(!readNumber(number, 0, mainQueue.size)) return inputError(&mainQueue);
    cout << "Новое число: ";
    if(!(cin >> x)) return inputError(&mainQueue);
    insertAt(&mainQueue, number, x);
    cout << "После вставки по индексу:";
    printElements(&mainQueue);

    cout << "Перед каким числом вставить элемент? ";
    if(!readTarget(mainQueue, target)) return inputError(&mainQueue);
    cout << "Новое число: ";
    if(!(cin >> x)) return inputError(&mainQueue);
    insertBefore(&mainQueue, target, x);
    cout << "После вставки перед числом:";
    printElements(&mainQueue);

    cout << "После какого числа вставить элемент? ";
    if(!readTarget(mainQueue, target)) return inputError(&mainQueue);
    cout << "Новое число: ";
    if(!(cin >> x)) return inputError(&mainQueue);
    insertAfter(&mainQueue, target, x);
    cout << "После вставки за числом:";
    printElements(&mainQueue);

    cout << "Сколько элементов удалить и затем добавить (K от 1 до " << mainQueue.size << ")? ";
    if(!readNumber(k, 1, mainQueue.size)) return inputError(&mainQueue);
    cout << "Номер первого удаляемого элемента (от 1 до " << mainQueue.size - k + 1 << "): ";
    if(!readNumber(number, 1, mainQueue.size - k + 1)) return inputError(&mainQueue);
    removeK(&mainQueue, number - 1, k);
    cout << "После удаления:";
    printElements(&mainQueue);

    cout << "Номер для вставки группы (от 1 до " << mainQueue.size + 1 << "): ";
    if(!readNumber(number, 1, mainQueue.size + 1)) return inputError(&mainQueue);
    cout << "Введите новые числа (K = " << k << "): ";
    int* newArr = new int[k];
    for(int i = 0; i < k; i++)
    {
        if(!(cin >> newArr[i]))
        {
            delete[] newArr;
            return inputError(&mainQueue);
        }
    }
    insertK(&mainQueue, number - 1, newArr, k);
    delete[] newArr;
    cout << "После вставки группы:";
    printElements(&mainQueue);

    insertionSort(&mainQueue);
    cout << "После сортировки вставками:";
    printElements(&mainQueue);

    clearAll(&mainQueue);
    cout << "После очистки:";
    printElements(&mainQueue);

    return 0;
}
