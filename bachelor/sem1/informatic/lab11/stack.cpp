#include <iostream>
#include <climits>

using namespace std;

struct Node
{
    int value;
    Node* next;
};

struct Stack
{
    Node* head = nullptr;
    int size = 0;
};

// Проверяет, пуст ли стек
bool empty(const Stack* mainStack)
{
    return mainStack->head == nullptr;
}

// Добавляет число на вершину стека
void push(Stack* mainStack, int x)
{
    Node* p = new Node;
    p->value = x;
    p->next = mainStack->head;
    mainStack->head = p;
    mainStack->size++;
}

// Возвращает верхнее число стека без удаления
int top(const Stack* mainStack)
{
    if(empty(mainStack))
    {
        cout << "Стек пуст" << endl;
        return 0;
    }
    return mainStack->head->value;
}

// Удаляет верхний узел стека и освобождает память
void pop(Stack* mainStack)
{
    if(empty(mainStack))
    {
        return;
    }

    Node* old = mainStack->head;
    mainStack->head = old->next;
    delete old;
    mainStack->size--;
}

// Выводит стек от вершины до конца
void printElements(const Stack* mainStack, bool newLine = true)
{
    if(empty(mainStack))
    {
        cout << " (пусто)";
    }

    const Node* p = mainStack->head;
    while(p != nullptr)
    {
        cout << " " << p->value;
        p = p->next;
    }
    if(newLine) cout << endl;
}

// Возвращает индекс первого совпадения или -1
int findIndex(const Stack* mainStack, int target)
{
    const Node* p = mainStack->head;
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

// Переносит все элементы из одного стека в другой
void transfer(Stack* fromStack, Stack* toStack)
{
    while(!empty(fromStack))
    {
        push(toStack, top(fromStack));
        pop(fromStack);
    }
}

// Вставляет k чисел из массива по заданному индексу
void insertK(Stack* mainStack, int index, const int arr[], int k)
{
    int size = mainStack->size;
    if(index < 0 || index > size || k <= 0)
    {
        return;
    }

    Stack tempStack;
    for(int i = 0; i < index; i++)
    {
        push(&tempStack, top(mainStack));
        pop(mainStack);
    }

    for(int i = k - 1; i >= 0; i--)
    {
        push(mainStack, arr[i]);
    }
    transfer(&tempStack, mainStack);
}

// Удаляет k элементов начиная с заданного индекса
void removeK(Stack* mainStack, int index, int k)
{
    int size = mainStack->size;
    if(index < 0 || index > size || k <= 0 || k > size - index)
    {
        return;
    }

    Stack tempStack;
    for(int i = 0; i < index; i++)
    {
        push(&tempStack, top(mainStack));
        pop(mainStack);
    }

    for(int i = 0; i < k; i++)
    {
        pop(mainStack);
    }
    transfer(&tempStack, mainStack);
}

// Вставляет число по заданному индексу
void insertAt(Stack* mainStack, int index, int x)
{
    int arr[] = {x};
    insertK(mainStack, index, arr, 1);
}

// Добавляет число на дно стека
void addBack(Stack* mainStack, int x)
{
    insertAt(mainStack, mainStack->size, x);
}

// Вставляет число перед первым совпадением
void insertBefore(Stack* mainStack, int target, int x)
{
    int i = findIndex(mainStack, target);
    if(i != -1)
    {
        insertAt(mainStack, i, x);
    }
}

// Вставляет число после первого совпадения
void insertAfter(Stack* mainStack, int target, int x)
{
    int i = findIndex(mainStack, target);
    if(i != -1)
    {
        insertAt(mainStack, i + 1, x);
    }
}

// Сортирует числа по возрастанию методом вставок
void insertionSort(Stack* mainStack)
{
    int step = 1;
    Stack sortedStack;
    cout << "\nСортировка вставками" << endl;
    cout << "До сортировки:";
    printElements(mainStack);
    cout << "Основной стек | Вспомогательный стек" << endl;

    while(!empty(mainStack))
    {
        int x = top(mainStack);
        pop(mainStack);

        while(!empty(&sortedStack) && top(&sortedStack) > x)
        {
            push(mainStack, top(&sortedStack));
            pop(&sortedStack);
        }
        push(&sortedStack, x);
        cout << "Шаг " << step << ":";
        printElements(mainStack, false);
        cout << " |";
        printElements(&sortedStack);
        step++;
    }

    transfer(&sortedStack, mainStack);
}

// Очищает стек
void clearAll(Stack* mainStack)
{
    while(!empty(mainStack))
    {
        pop(mainStack);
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

// Запрашивает значение, которое уже есть в стеке
bool readTarget(Stack& mainStack, int& target)
{
    while(cin >> target)
    {
        if(findIndex(&mainStack, target) != -1)
        {
            return true;
        }
        cout << "Такого числа нет. Введите другое: ";
    }
    return false;
}

// Освобождает память при ошибке ввода
int inputError(Stack* mainStack)
{
    cout << "Ввод прерван или введено нецелое число" << endl;
    clearAll(mainStack);
    return 1;
}

int main()
{
    Stack mainStack;
    int count, x, target, number, k;

    cout << "Стек (от вершины)" << endl;
    cout << "Количество исходных элементов: ";
    if(!readNumber(count, 1, INT_MAX - 6)) return inputError(&mainStack);

    cout << "Введите исходные числа в порядке добавления (последнее будет на вершине): ";
    for(int i = 0; i < count; i++)
    {
        if(!(cin >> x)) return inputError(&mainStack);
        push(&mainStack, x);
    }
    cout << "Исходные элементы:";
    printElements(&mainStack);

    cout << "Число для добавления на вершину: ";
    if(!(cin >> x)) return inputError(&mainStack);
    push(&mainStack, x);
    cout << "После добавления в начало:";
    printElements(&mainStack);

    cout << "Число для добавления на дно: ";
    if(!(cin >> x)) return inputError(&mainStack);
    addBack(&mainStack, x);
    cout << "После добавления в конец:";
    printElements(&mainStack);

    cout << "Индекс вставки (от 0 до " << mainStack.size << "): ";
    if(!readNumber(number, 0, mainStack.size)) return inputError(&mainStack);
    cout << "Новое число: ";
    if(!(cin >> x)) return inputError(&mainStack);
    insertAt(&mainStack, number, x);
    cout << "После вставки по индексу:";
    printElements(&mainStack);

    cout << "Перед каким числом вставить элемент? ";
    if(!readTarget(mainStack, target)) return inputError(&mainStack);
    cout << "Новое число: ";
    if(!(cin >> x)) return inputError(&mainStack);
    insertBefore(&mainStack, target, x);
    cout << "После вставки перед числом:";
    printElements(&mainStack);

    cout << "После какого числа вставить элемент? ";
    if(!readTarget(mainStack, target)) return inputError(&mainStack);
    cout << "Новое число: ";
    if(!(cin >> x)) return inputError(&mainStack);
    insertAfter(&mainStack, target, x);
    cout << "После вставки за числом:";
    printElements(&mainStack);

    cout << "Сколько элементов удалить и затем добавить (K от 1 до " << mainStack.size << ")? ";
    if(!readNumber(k, 1, mainStack.size)) return inputError(&mainStack);
    cout << "Номер первого удаляемого элемента (от 1 до " << mainStack.size - k + 1 << "): ";
    if(!readNumber(number, 1, mainStack.size - k + 1)) return inputError(&mainStack);
    removeK(&mainStack, number - 1, k);
    cout << "После удаления:";
    printElements(&mainStack);

    cout << "Номер для вставки группы (от 1 до " << mainStack.size + 1 << "): ";
    if(!readNumber(number, 1, mainStack.size + 1)) return inputError(&mainStack);
    cout << "Введите новые числа (K = " << k << "): ";
    int* newArr = new int[k];
    for(int i = 0; i < k; i++)
    {
        if(!(cin >> newArr[i]))
        {
            delete[] newArr;
            return inputError(&mainStack);
        }
    }
    insertK(&mainStack, number - 1, newArr, k);
    delete[] newArr;
    cout << "После вставки группы:";
    printElements(&mainStack);

    insertionSort(&mainStack);
    cout << "После сортировки вставками:";
    printElements(&mainStack);

    clearAll(&mainStack);
    cout << "После очистки:";
    printElements(&mainStack);

    return 0;
}
