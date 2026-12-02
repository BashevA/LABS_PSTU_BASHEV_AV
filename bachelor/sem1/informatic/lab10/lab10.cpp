#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

void printArray(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

int main() {
    srand(time(0));

    int n;
    cout << "Введите размер массива: ";
    cin >> n;

    if (n <= 0) {
        cout << "Ошибка: размер массива должен быть положительным." << endl;
        return 1;
    }

    int* arr = new int[n];
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 50;
    }

    cout << "Исходный массив: ";
    printArray(arr, n);

    int delPos, delK;
    cout << "С какого номера удалить элементы: ";
    cin >> delPos;
    cout << "Сколько элементов (K) удалить: ";
    cin >> delK;

    if (delPos < 1 || delPos > n || delK < 0 || delPos - 1 + delK > n) {
        cout << "Ошибка: некорректные номер или количество элементов для удаления!" << endl;
        delete[] arr;
        return 1;
    }

    int startDel = delPos - 1;
    int afterDelSize = n - delK;
    int* afterDel = new int[afterDelSize];

    int j = 0;
    for (int i = 0; i < n; i++) {
        if (i < startDel || i >= startDel + delK) {
            afterDel[j] = arr[i];
            j++;
        }
    }

    delete[] arr;
    arr = afterDel;
    n = afterDelSize;

    cout << "После удаления: ";
    printArray(arr, n);

    int insPos, insK;
    cout << "С какого номера добавить элементы: ";
    cin >> insPos;
    cout << "Сколько элементов (K) добавить: ";
    cin >> insK;

    if (insPos < 1 || insPos > n + 1 || insK < 0) {
        cout << "Ошибка: некорректные номер или количество элементов для добавления!" << endl;
        delete[] arr;
        return 1;
    }

    int startIns = insPos - 1;
    int finalSize = n + insK;
    int* finalArr = new int[finalSize];

    j = 0;
    for (int i = 0; i < startIns; i++) {
        finalArr[j] = arr[i];
        j++;
    }

    for (int i = 0; i < insK; i++) {
        cout << "Введите новый элемент: ";
        cin >> finalArr[j];
        j++;
    }

    for (int i = startIns; i < n; i++) {
        finalArr[j] = arr[i];
        j++;
    }

    delete[] arr;
    arr = finalArr;
    n = finalSize;

    cout << "Итоговый массив: ";
    printArray(arr, n);

    delete[] arr;
    arr = nullptr;

    return 0;
}