#include <iostream>
#include <queue>

using namespace std;

// Выводит очередь от начала до конца
void printElements(queue<int> mainQueue)
{
    if(mainQueue.empty())
    {
        cout << " (пусто)";
    }

    while(!mainQueue.empty())
    {
        cout << " " << mainQueue.front();
        mainQueue.pop();
    }
    cout << endl;
}

// Возвращает индекс первого совпадения или -1
int findIndex(queue<int> mainQueue, int target)
{
    int i = 0;
    while(!mainQueue.empty())
    {
        if(mainQueue.front() == target)
        {
            return i;
        }
        mainQueue.pop();
        i++;
    }
    return -1;
}

// Вставляет k чисел из массива по заданному индексу
void insertK(queue<int>& mainQueue, int index, const int arr[], int k)
{
    int size = mainQueue.size();
    if(index < 0 || index > size || k <= 0)
    {
        return;
    }

    queue<int> tempQueue;

    for(int i = 0; i < index; i++)
    {
        tempQueue.push(mainQueue.front());
        mainQueue.pop();
    }

    for(int i = 0; i < k; i++)
    {
        tempQueue.push(arr[i]);
    }

    while(!mainQueue.empty())
    {
        tempQueue.push(mainQueue.front());
        mainQueue.pop();
    }
    mainQueue = tempQueue;
}

// Удаляет k элементов начиная с заданного индекса
void removeK(queue<int>& mainQueue, int index, int k)
{
    int size = mainQueue.size();
    if(index < 0 || index > size || k <= 0 || k > size - index)
    {
        return;
    }

    queue<int> tempQueue;

    for(int i = 0; i < index; i++)
    {
        tempQueue.push(mainQueue.front());
        mainQueue.pop();
    }

    for(int i = 0; i < k; i++)
    {
        mainQueue.pop();
    }

    while(!mainQueue.empty())
    {
        tempQueue.push(mainQueue.front());
        mainQueue.pop();
    }
    mainQueue = tempQueue;
}

// Вставляет число по заданному индексу
void insertAt(queue<int>& mainQueue, int index, int x)
{
    int arr[] = {x};
    insertK(mainQueue, index, arr, 1);
}

// Добавляет число в начало очереди
void addFront(queue<int>& mainQueue, int x)
{
    insertAt(mainQueue, 0, x);
}

// Вставляет число перед первым совпадением
void insertBefore(queue<int>& mainQueue, int target, int x)
{
    int i = findIndex(mainQueue, target);
    if(i != -1)
    {
        insertAt(mainQueue, i, x);
    }
}

// Вставляет число после первого совпадения
void insertAfter(queue<int>& mainQueue, int target, int x)
{
    int i = findIndex(mainQueue, target);
    if(i != -1)
    {
        insertAt(mainQueue, i + 1, x);
    }
}

// Сортирует числа по возрастанию методом вставок
void insertionSort(queue<int>& mainQueue)
{
    queue<int> sortedQueue;
    while(!mainQueue.empty())
    {
        int x = mainQueue.front();
        mainQueue.pop();
        queue<int> tempQueue;

        while(!sortedQueue.empty() && sortedQueue.front() <= x)
        {
            tempQueue.push(sortedQueue.front());
            sortedQueue.pop();
        }

        tempQueue.push(x);

        while(!sortedQueue.empty())
        {
            tempQueue.push(sortedQueue.front());
            sortedQueue.pop();
        }
        sortedQueue = tempQueue;
    }

    mainQueue = sortedQueue;
}

// Очищает очередь
void clearAll(queue<int>& mainQueue)
{
    while(!mainQueue.empty())
    {
        mainQueue.pop();
    }
}


int main()
{
    queue<int> mainQueue;
    cout << "Очередь (от начала)" << endl;
    cout << "После создания:";
    printElements(mainQueue);

    mainQueue.push(10);
    mainQueue.push(20);
    mainQueue.push(30);
    cout << "После добавления 10, 20, 30:";
    printElements(mainQueue);
    cout << "Удаляем " << mainQueue.front() << endl;
    mainQueue.pop();
    cout << "Осталось:";
    printElements(mainQueue);
    clearAll(mainQueue);

    int arr[] = {7, 2, 5};
    int size = sizeof(arr) / sizeof(arr[0]);

    for(int i = 0; i < size; i++)
    {
        mainQueue.push(arr[i]);
    }

    cout << "Исходные элементы:";
    printElements(mainQueue);

    addFront(mainQueue, 9);
    cout << "Добавили 9 в начало:";
    printElements(mainQueue);

    mainQueue.push(1);
    cout << "Добавили 1 в конец:";
    printElements(mainQueue);

    insertAt(mainQueue, 2, 6);
    cout << "Вставили 6 по индексу 2:";
    printElements(mainQueue);

    insertBefore(mainQueue, 5, 3);
    cout << "Вставили 3 перед 5:";
    printElements(mainQueue);

    insertAfter(mainQueue, 7, 8);
    cout << "Вставили 8 после 7:";
    printElements(mainQueue);

    int k = 3;
    int index = 2;
    removeK(mainQueue, index, k);
    cout << "Удалили " << k << " элемента с индекса " << index << ":";
    printElements(mainQueue);

    int newArr[] = {4, 0, 6};
    insertK(mainQueue, index, newArr, k);
    cout << "Добавили элементы массива с индекса " << index << ":";
    printElements(mainQueue);

    insertionSort(mainQueue);
    cout << "После сортировки вставками:";
    printElements(mainQueue);

    clearAll(mainQueue);
    cout << "После очистки:";
    printElements(mainQueue);

    return 0;
}
