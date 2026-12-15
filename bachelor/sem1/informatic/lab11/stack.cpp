#include <iostream>

using namespace std;

struct Node
{
    int value;
    Node* next;
};

Node* top = nullptr;
int n = 0;

// Выводит элементы стека.
void printElements()
{
    Node* p = top;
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

// Добавляет число на вершину стека.
void push(int x)
{
    Node* p = new Node;
    p->value = x;
    p->next = top;
    top = p;
    n++;
}

// Добавляет число в конец стека.
void addBack(int x)
{
    if(n == 0)
    {
        push(x);
        return;
    }

    Node* last = top;
    while(last->next != nullptr)
    {
        last = last->next;
    }

    Node* p = new Node;
    p->value = x;
    p->next = nullptr;
    last->next = p;
    n++;
}

// Удаляет верхний элемент стека.
void pop()
{
    if(top == nullptr)
    {
        return;
    }

    Node* old = top;
    top = top->next;
    delete old;
    n--;
}

// Возвращает узел перед указанным индексом.
Node* previousNode(int index)
{
    Node* p = top;
    for(int i = 0; i < index - 1; i++)
    {
        p = p->next;
    }
    return p;
}

// Вставляет число по указанному индексу.
void insertAt(int index, int x)
{
    if(index < 0 || index > n)
    {
        return;
    }

    if(index == 0)
    {
        push(x);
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
        left->next = p;
        n++;
    }
}

// Возвращает индекс первого совпадения или -1.
int findIndex(int x)
{
    Node* p = top;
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

// Вставляет число перед первым найденным целевым числом.
void insertBefore(int target, int x)
{
    int i = findIndex(target);
    if(i != -1)
    {
        insertAt(i, x);
    }
}

// Вставляет число после первого найденного целевого числа.
void insertAfter(int target, int x)
{
    int i = findIndex(target);
    if(i != -1)
    {
        insertAt(i + 1, x);
    }
}

// Вставляет k чисел из массива начиная с указанного индекса.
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

// Удаляет k элементов начиная с указанного индекса.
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
            pop();
        }
        else
        {
            Node* left = previousNode(index);
            Node* old = left->next;
            left->next = old->next;
            delete old;
            n--;
        }
    }
}

// Удаляет все элементы стека.
void clearAll()
{
    while(top != nullptr)
    {
        pop();
    }
}

// Сортирует элементы стека сортировкой вставками.
void insertionSort()
{
    if(n < 2)
    {
        return;
    }

    Node* current = top->next;
    while(current != nullptr)
    {
        int x = current->value;
        Node* p = top;

        while(p != current && p->value <= x)
        {
            p = p->next;
        }

        while(p != current)
        {
            int temp = p->value;
            p->value = x;
            x = temp;
            p = p->next;
        }
        current->value = x;
        current = current->next;
    }
}


int main()
{
    cout << "Стек (от вершины)" << endl;
    cout << "После создания:";
    printElements();

    int arr[] = {7, 2, 5};
    int size = sizeof(arr) / sizeof(arr[0]);

    for(int i = size - 1; i >= 0; i--)
    {
        push(arr[i]);
    }

    cout << "Исходные элементы:";
    printElements();

    push(9);
    cout << "Добавили 9 в начало:";
    printElements();

    addBack(1);
    cout << "Добавили 1 в конец:";
    printElements();

    insertAt(2, 6);
    cout << "Вставили 6 по индексу 2:";
    printElements();

    insertBefore(5, 3);
    cout << "Вставили 3 перед 5:";
    printElements();

    insertAfter(7, 8);
    cout << "Вставили 8 после 7:";
    printElements();

    int k = 3;
    int index = 2;
    removeK(index, k);
    cout << "Удалили " << k << " элемента с индекса " << index << ":";
    printElements();

    int newArr[] = {4, 0, 6};
    insertK(index, newArr, k);
    cout << "Добавили элементы массива с индекса " << index << ":";
    printElements();

    insertionSort();
    cout << "После сортировки вставками:";
    printElements();

    clearAll();
    cout << "После очистки:";
    printElements();

    return 0;
}
