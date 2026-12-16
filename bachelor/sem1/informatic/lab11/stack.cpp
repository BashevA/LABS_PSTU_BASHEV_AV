#include <iostream>
#include <stack>

using namespace std;

// Выводит стек от вершины до дна
void printElements(stack<int> mainStack)
{
    if(mainStack.empty())
    {
        cout << " (пусто)";
    }

    while(!mainStack.empty())
    {
        cout << " " << mainStack.top();
        mainStack.pop();
    }
    cout << endl;
}

// Возвращает индекс первого совпадения или -1
int findIndex(stack<int> mainStack, int target)
{
    int i = 0;
    while(!mainStack.empty())
    {
        if(mainStack.top() == target)
        {
            return i;
        }
        mainStack.pop();
        i++;
    }
    return -1;
}

// Переносит все элементы из одного стека в другой
void transfer(stack<int>& fromStack, stack<int>& toStack)
{
    while(!fromStack.empty())
    {
        toStack.push(fromStack.top());
        fromStack.pop();
    }
}

// Вставляет k чисел из массива по заданному индексу
void insertK(stack<int>& mainStack, int index, const int arr[], int k)
{
    int size = mainStack.size();
    if(index < 0 || index > size || k <= 0)
    {
        return;
    }

    stack<int> tempStack;
    for(int i = 0; i < index; i++)
    {
        tempStack.push(mainStack.top());
        mainStack.pop();
    }

    for(int i = k - 1; i >= 0; i--)
    {
        mainStack.push(arr[i]);
    }
    transfer(tempStack, mainStack);
}

// Удаляет k элементов начиная с заданного индекса
void removeK(stack<int>& mainStack, int index, int k)
{
    int size = mainStack.size();
    if(index < 0 || index > size || k <= 0 || k > size - index)
    {
        return;
    }

    stack<int> tempStack;
    for(int i = 0; i < index; i++)
    {
        tempStack.push(mainStack.top());
        mainStack.pop();
    }

    for(int i = 0; i < k; i++)
    {
        mainStack.pop();
    }
    transfer(tempStack, mainStack);
}

// Вставляет число по заданному индексу
void insertAt(stack<int>& mainStack, int index, int x)
{
    int arr[] = {x};
    insertK(mainStack, index, arr, 1);
}

// Добавляет число на дно стека
void addBack(stack<int>& mainStack, int x)
{
    insertAt(mainStack, mainStack.size(), x);
}

// Вставляет число перед первым совпадением
void insertBefore(stack<int>& mainStack, int target, int x)
{
    int i = findIndex(mainStack, target);
    if(i != -1)
    {
        insertAt(mainStack, i, x);
    }
}

// Вставляет число после первого совпадения
void insertAfter(stack<int>& mainStack, int target, int x)
{
    int i = findIndex(mainStack, target);
    if(i != -1)
    {
        insertAt(mainStack, i + 1, x);
    }
}

// Сортирует числа по возрастанию методом вставок
void insertionSort(stack<int>& mainStack)
{
    stack<int> sortedStack;
    while(!mainStack.empty())
    {
        int x = mainStack.top();
        mainStack.pop();

        while(!sortedStack.empty() && sortedStack.top() > x)
        {
            mainStack.push(sortedStack.top());
            sortedStack.pop();
        }
        sortedStack.push(x);
    }

    transfer(sortedStack, mainStack);
}

// Очищает стек
void clearAll(stack<int>& mainStack)
{
    while(!mainStack.empty())
    {
        mainStack.pop();
    }
}


int main()
{
    stack<int> mainStack;
    cout << "Стек (от вершины)" << endl;
    cout << "После создания:";
    printElements(mainStack);

    mainStack.push(10);
    mainStack.push(20);
    mainStack.push(30);
    cout << "После добавления 10, 20, 30:";
    printElements(mainStack);
    cout << "Удаляем " << mainStack.top() << endl;
    mainStack.pop();
    cout << "Осталось:";
    printElements(mainStack);
    clearAll(mainStack);

    int arr[] = {7, 2, 5};
    int size = sizeof(arr) / sizeof(arr[0]);

    for(int i = size - 1; i >= 0; i--)
    {
        mainStack.push(arr[i]);
    }

    cout << "Исходные элементы:";
    printElements(mainStack);

    mainStack.push(9);
    cout << "Положили 9 на вершину:";
    printElements(mainStack);

    addBack(mainStack, 1);
    cout << "Добавили 1 на дно:";
    printElements(mainStack);

    insertAt(mainStack, 2, 6);
    cout << "Вставили 6 по индексу 2:";
    printElements(mainStack);

    insertBefore(mainStack, 5, 3);
    cout << "Вставили 3 перед 5:";
    printElements(mainStack);

    insertAfter(mainStack, 7, 8);
    cout << "Вставили 8 после 7:";
    printElements(mainStack);

    int k = 3;
    int index = 2;
    removeK(mainStack, index, k);
    cout << "Удалили " << k << " элемента с индекса " << index << ":";
    printElements(mainStack);

    int newArr[] = {4, 0, 6};
    insertK(mainStack, index, newArr, k);
    cout << "Добавили элементы массива с индекса " << index << ":";
    printElements(mainStack);

    insertionSort(mainStack);
    cout << "После сортировки вставками:";
    printElements(mainStack);

    clearAll(mainStack);
    cout << "После очистки:";
    printElements(mainStack);

    return 0;
}
