#include <iostream>
#include <cstdarg>

using namespace std;

struct Node
{
    int value;
    Node* next = nullptr;
};

struct List
{
    Node* head = nullptr;
    int size = 0;
};

void addBack(List& list, int x)
{
    Node* p = new Node;
    p->value = x;

    if (list.head == nullptr)
    {
        list.head = p;
    }
    else
    {
        Node* last = list.head;
        while (last->next != nullptr)
        {
            last = last->next;
        }
        last->next = p;
    }
    list.size++;
}

void clearList(List& list)
{
    while (list.head != nullptr)
    {
        Node* temp = list.head;
        list.head = list.head->next;
        delete temp;
    }
    list.size = 0;
}

void maxEven(int k, ...)
{
    if (k < 2)
    {
        cout << "Нет элементов на четных местах" << endl;
        return;
    }

    List numbers;

    va_list args;
    va_start(args, k);
    for (int i = 0; i < k; i++)
    {
        addBack(numbers, va_arg(args, int));
    }
    va_end(args);

    Node* p = numbers.head;
    int maximum = numbers.head->next->value;

    for (int i = 1; i <= numbers.size; i++)
    {
        if (i % 2 == 0 && p->value > maximum)
        {
            maximum = p->value;
        }
        p = p->next;
    }

    cout << "Максимум: " << maximum << endl;

    clearList(numbers);
}

int main()
{
    maxEven(4, 10, 5, 90, 8);
    maxEven(2, 10, 20);
    maxEven(6, 4, 2, 9, 6, 1, 15);

    return 0;
}
