#include <iostream>
#include <string>

using namespace std;

struct Node
{
    string surname;
    int course;
    double rating;
    Node* next = nullptr;
};

struct List
{
    int size = 0;
    Node* head = nullptr;

    ~List()
    {
        while(head != nullptr)
        {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

void push(List* list, string surname = "Иванов", int course = 1, double rating = 4.5)
{
    Node* p = new Node;
    p->surname = surname;
    p->course = course;
    p->rating = rating;

    if(list->head == nullptr)
    {
        list->head = p;
    }
    else
    {
        Node* last = list->head;
        while(last->next != nullptr)
        {
            last = last->next;
        }
        last->next = p;
    }
    list->size++;
}

void printList(List* list)
{
    Node* p = list->head;
    while(p != nullptr)
    {
        cout << p->surname << " " << p->course << " " << p->rating << endl;
        p = p->next;
    }
}

int main()
{
    List students;

    push(&students, "Петров", 3, 4.8);
    push(&students, "Смирнов", 2);
    push(&students, "Орлов");
    push(&students);

    printList(&students);

    return 0;
}
