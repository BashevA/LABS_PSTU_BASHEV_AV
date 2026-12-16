#include <iostream>
#include <stack>

using namespace std;

// Выводит стек от вершины до дна.
void printElements(stack<int> s)
{
    if(s.empty())
    {
        cout << " (пусто)";
    }

    while(!s.empty())
    {
        cout << " " << s.top();
        s.pop();
    }
    cout << endl;
}

// Возвращает индекс первого совпадения или -1.
int findIndex(stack<int> s, int target)
{
    int i = 0;
    while(!s.empty())
    {
        if(s.top() == target)
        {
            return i;
        }
        s.pop();
        i++;
    }
    return -1;
}

// Переносит все элементы из одного стека в другой.
void transfer(stack<int>& from, stack<int>& to)
{
    while(!from.empty())
    {
        to.push(from.top());
        from.pop();
    }
}

// Вставляет k чисел из массива по заданному индексу.
void insertK(stack<int>& s, int index, const int arr[], int k)
{
    int size = s.size();
    if(index < 0 || index > size || k <= 0)
    {
        return;
    }

    stack<int> temp;
    for(int i = 0; i < index; i++)
    {
        temp.push(s.top());
        s.pop();
    }

    for(int i = k - 1; i >= 0; i--)
    {
        s.push(arr[i]);
    }
    transfer(temp, s);
}

// Удаляет k элементов начиная с заданного индекса.
void removeK(stack<int>& s, int index, int k)
{
    int size = s.size();
    if(index < 0 || index > size || k <= 0 || k > size - index)
    {
        return;
    }

    stack<int> temp;
    for(int i = 0; i < index; i++)
    {
        temp.push(s.top());
        s.pop();
    }

    for(int i = 0; i < k; i++)
    {
        s.pop();
    }
    transfer(temp, s);
}

// Вставляет число по заданному индексу.
void insertAt(stack<int>& s, int index, int x)
{
    int arr[] = {x};
    insertK(s, index, arr, 1);
}

// Добавляет число на дно стека.
void addBack(stack<int>& s, int x)
{
    insertAt(s, s.size(), x);
}

// Вставляет число перед первым совпадением.
void insertBefore(stack<int>& s, int target, int x)
{
    int i = findIndex(s, target);
    if(i != -1)
    {
        insertAt(s, i, x);
    }
}

// Вставляет число после первого совпадения.
void insertAfter(stack<int>& s, int target, int x)
{
    int i = findIndex(s, target);
    if(i != -1)
    {
        insertAt(s, i + 1, x);
    }
}

// Сортирует числа по возрастанию методом вставок.
void insertionSort(stack<int>& s)
{
    stack<int> sorted;
    while(!s.empty())
    {
        int x = s.top();
        s.pop();

        while(!sorted.empty() && sorted.top() > x)
        {
            s.push(sorted.top());
            sorted.pop();
        }
        sorted.push(x);
    }

    transfer(sorted, s);
}

// Очищает стек.
void clearAll(stack<int>& s)
{
    while(!s.empty())
    {
        s.pop();
    }
}


// Показывает работу стека и результаты операций.
int main()
{
    stack<int> s;
    cout << "Стек (от вершины)" << endl;
    cout << "После создания:";
    printElements(s);

    s.push(10);
    s.push(20);
    s.push(30);
    cout << "После добавления 10, 20, 30:";
    printElements(s);
    cout << "Удаляем " << s.top() << endl;
    s.pop();
    cout << "Осталось:";
    printElements(s);
    clearAll(s);

    int arr[] = {7, 2, 5};
    int size = sizeof(arr) / sizeof(arr[0]);

    for(int i = size - 1; i >= 0; i--)
    {
        s.push(arr[i]);
    }

    cout << "Исходные элементы:";
    printElements(s);

    s.push(9);
    cout << "Положили 9 на вершину:";
    printElements(s);

    addBack(s, 1);
    cout << "Добавили 1 на дно:";
    printElements(s);

    insertAt(s, 2, 6);
    cout << "Вставили 6 по индексу 2:";
    printElements(s);

    insertBefore(s, 5, 3);
    cout << "Вставили 3 перед 5:";
    printElements(s);

    insertAfter(s, 7, 8);
    cout << "Вставили 8 после 7:";
    printElements(s);

    int k = 3;
    int index = 2;
    removeK(s, index, k);
    cout << "Удалили " << k << " элемента с индекса " << index << ":";
    printElements(s);

    int newArr[] = {4, 0, 6};
    insertK(s, index, newArr, k);
    cout << "Добавили элементы массива с индекса " << index << ":";
    printElements(s);

    insertionSort(s);
    cout << "После сортировки вставками:";
    printElements(s);

    clearAll(s);
    cout << "После очистки:";
    printElements(s);

    return 0;
}
