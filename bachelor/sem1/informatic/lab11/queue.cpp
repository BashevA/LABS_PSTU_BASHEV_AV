#include <iostream>
#include <queue>

using namespace std;

// Выводит очередь от начала до конца.
void printElements(queue<int> q)
{
    if(q.empty())
    {
        cout << " (пусто)";
    }

    while(!q.empty())
    {
        cout << " " << q.front();
        q.pop();
    }
    cout << endl;
}

// Возвращает индекс первого совпадения или -1.
int findIndex(queue<int> q, int target)
{
    int i = 0;
    while(!q.empty())
    {
        if(q.front() == target)
        {
            return i;
        }
        q.pop();
        i++;
    }
    return -1;
}

// Вставляет k чисел из массива по заданному индексу.
void insertK(queue<int>& q, int index, const int arr[], int k)
{
    int size = q.size();
    if(index < 0 || index > size || k <= 0)
    {
        return;
    }

    queue<int> temp;

    for(int i = 0; i < index; i++)
    {
        temp.push(q.front());
        q.pop();
    }

    for(int i = 0; i < k; i++)
    {
        temp.push(arr[i]);
    }

    while(!q.empty())
    {
        temp.push(q.front());
        q.pop();
    }
    q = temp;
}

// Удаляет k элементов начиная с заданного индекса.
void removeK(queue<int>& q, int index, int k)
{
    int size = q.size();
    if(index < 0 || index > size || k <= 0 || k > size - index)
    {
        return;
    }

    queue<int> temp;

    for(int i = 0; i < index; i++)
    {
        temp.push(q.front());
        q.pop();
    }

    for(int i = 0; i < k; i++)
    {
        q.pop();
    }

    while(!q.empty())
    {
        temp.push(q.front());
        q.pop();
    }
    q = temp;
}

// Вставляет число по заданному индексу.
void insertAt(queue<int>& q, int index, int x)
{
    int arr[] = {x};
    insertK(q, index, arr, 1);
}

// Добавляет число в начало очереди.
void addFront(queue<int>& q, int x)
{
    insertAt(q, 0, x);
}

// Вставляет число перед первым совпадением.
void insertBefore(queue<int>& q, int target, int x)
{
    int i = findIndex(q, target);
    if(i != -1)
    {
        insertAt(q, i, x);
    }
}

// Вставляет число после первого совпадения.
void insertAfter(queue<int>& q, int target, int x)
{
    int i = findIndex(q, target);
    if(i != -1)
    {
        insertAt(q, i + 1, x);
    }
}

// Сортирует числа по возрастанию методом вставок.
void insertionSort(queue<int>& q)
{
    queue<int> sorted;
    while(!q.empty())
    {
        int x = q.front();
        q.pop();
        queue<int> temp;

        while(!sorted.empty() && sorted.front() <= x)
        {
            temp.push(sorted.front());
            sorted.pop();
        }

        temp.push(x);

        while(!sorted.empty())
        {
            temp.push(sorted.front());
            sorted.pop();
        }
        sorted = temp;
    }

    q = sorted;
}

// Очищает очередь.
void clearAll(queue<int>& q)
{
    while(!q.empty())
    {
        q.pop();
    }
}


// Показывает работу очереди и результаты операций.
int main()
{
    queue<int> q;
    cout << "Очередь (от начала)" << endl;
    cout << "После создания:";
    printElements(q);

    q.push(10);
    q.push(20);
    q.push(30);
    cout << "После добавления 10, 20, 30:";
    printElements(q);
    cout << "Удаляем " << q.front() << endl;
    q.pop();
    cout << "Осталось:";
    printElements(q);
    clearAll(q);

    int arr[] = {7, 2, 5};
    int size = sizeof(arr) / sizeof(arr[0]);

    for(int i = 0; i < size; i++)
    {
        q.push(arr[i]);
    }

    cout << "Исходные элементы:";
    printElements(q);

    addFront(q, 9);
    cout << "Добавили 9 в начало:";
    printElements(q);

    q.push(1);
    cout << "Добавили 1 в конец:";
    printElements(q);

    insertAt(q, 2, 6);
    cout << "Вставили 6 по индексу 2:";
    printElements(q);

    insertBefore(q, 5, 3);
    cout << "Вставили 3 перед 5:";
    printElements(q);

    insertAfter(q, 7, 8);
    cout << "Вставили 8 после 7:";
    printElements(q);

    int k = 3;
    int index = 2;
    removeK(q, index, k);
    cout << "Удалили " << k << " элемента с индекса " << index << ":";
    printElements(q);

    int newArr[] = {4, 0, 6};
    insertK(q, index, newArr, k);
    cout << "Добавили элементы массива с индекса " << index << ":";
    printElements(q);

    insertionSort(q);
    cout << "После сортировки вставками:";
    printElements(q);

    clearAll(q);
    cout << "После очистки:";
    printElements(q);

    return 0;
}
