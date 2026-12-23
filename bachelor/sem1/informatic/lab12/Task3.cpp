#include <iostream>

using namespace std;

void printArray(int arr[], int n)
{
    for(int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
}

void printArray(double arr[], int n)
{
    for(int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
}

void bubbleSort(int arr[], int n)
{
    cout << "Исходный: ";
    printArray(arr, n);

    for(int i = 0; i < n - 1; i++)
    {
        for(int j = 0; j < n - i - 1; j++)
        {
            if(arr[j] > arr[j + 1])
            {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
        cout << "Проход " << i + 1 << ": ";
        printArray(arr, n);
    }
}

void bubbleSort(double arr[], int n)
{
    cout << "Исходный: ";
    printArray(arr, n);

    for(int i = 0; i < n - 1; i++)
    {
        for(int j = 0; j < n - i - 1; j++)
        {
            if(arr[j] > arr[j + 1])
            {
                double temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
        cout << "Проход " << i + 1 << ": ";
        printArray(arr, n);
    }
}

int main()
{
    int a[] = {7, -2, 5, 7, 0, 3};
    double b[] = {2.7, -1.5, 0.4, 2.1, 0.0};

    int n = sizeof(a) / sizeof(a[0]);
    int m = sizeof(b) / sizeof(b[0]);

    bubbleSort(a, n);
    cout << "Результат: ";
    printArray(a, n);

    cout << endl;

    bubbleSort(b, m);
    cout << "Результат: ";
    printArray(b, m);

    return 0;
}
