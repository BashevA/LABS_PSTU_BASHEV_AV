#include <iostream>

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

// Выводит элементы списка.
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

// Добавляет число в начало списка.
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

// Добавляет число в конец списка.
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

// Удаляет первый элемент списка.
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

// Удаляет все элементы списка.
void clearAll()
{
    while(head != nullptr)
    {
        removeFront();
    }
}

// Выводит элементы списка в обратном порядке.
void printReverse()
{
    cout << "В обратном порядке:";
    for(Node* p = tail; p != nullptr; p = p->prev)
    {
        cout << " " << p->value;
    }
    cout << endl;
}

// Сортирует элементы списка сортировкой вставками.
void insertionSort()
{
    if(head == nullptr)
    {
        return;
    }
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
    }
}


int main()
{
    cout << "Двунаправленный список" << endl;
    cout << "После создания:";
    printElements();

    int arr[] = {7, 2, 5};
    int size = sizeof(arr) / sizeof(arr[0]);

    for(int i = 0; i < size; i++)
    {
        addBack(arr[i]);
    }

    cout << "Исходные элементы:";
    printElements();

    addFront(9);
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

    printReverse();

    clearAll();
    cout << "После очистки:";
    printElements();

    return 0;
}
