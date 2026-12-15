#include <iostream>

using namespace std;

struct Node
{
    int value;
    Node* next;
};

Node* head = nullptr;
Node* tail = nullptr;
int n = 0;

// Выводит элементы очереди.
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

// Добавляет число в начало очереди.
void addFront(int x)
{
    Node* p = new Node;
    p->value = x;
    p->next = head;
    if(n == 0)
    {
        tail = p;
    }
    head = p;
    n++;
}

// Добавляет число в конец очереди.
void enqueue(int x)
{
    if(n == 0)
    {
        addFront(x);
        return;
    }

    Node* p = new Node;
    p->value = x;
    p->next = nullptr;
    tail->next = p;
    tail = p;
    n++;
}

// Удаляет первый элемент очереди.
void dequeue()
{
    if(head == nullptr)
    {
        return;
    }

    Node* old = head;
    head = head->next;
    if(head == nullptr)
    {
        tail = nullptr;
    }
    delete old;
    n--;
}

// Возвращает узел перед указанным индексом.
Node* previousNode(int index)
{
    Node* p = head;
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
        addFront(x);
    }
    else if(index == n)
    {
        enqueue(x);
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
            dequeue();
        }
        else
        {
            Node* left = previousNode(index);
            Node* old = left->next;
            left->next = old->next;
            if(old == tail)
            {
                tail = left;
            }
            delete old;
            n--;
        }
    }
}

// Удаляет все элементы очереди.
void clearAll()
{
    while(head != nullptr)
    {
        dequeue();
    }
}

// Сортирует элементы очереди сортировкой вставками.
void insertionSort()
{
    if(n < 2)
    {
        return;
    }

    Node* current = head->next;
    while(current != nullptr)
    {
        int x = current->value;
        Node* p = head;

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
    cout << "Очередь (от начала)" << endl;
    cout << "После создания:";
    printElements();

    int arr[] = {7, 2, 5};
    int size = sizeof(arr) / sizeof(arr[0]);

    for(int i = 0; i < size; i++)
    {
        enqueue(arr[i]);
    }

    cout << "Исходные элементы:";
    printElements();

    addFront(9);
    cout << "Добавили 9 в начало:";
    printElements();

    enqueue(1);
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
