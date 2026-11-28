#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Класс «ПоискЭлементов» (ElementFinder)
class ElementFinder {
private:
    // Данные (поля)
    vector<int> data;   
    int size;           
public:
    // Конструкторы
    ElementFinder() : size(0) {}                  
    ElementFinder(const int* arr, int n) : size(0) {  
        setArray(arr, n);
    }

    // Установить массив
    void setArray(const int* arr, int n) {
        data.clear();
        size = 0;
        if (arr == nullptr || n <= 0) {
            cout << "Массив пуст или передан неверно!" << endl;
            return;
        }
        for (int i = 0; i < n; i++) {
            data.push_back(arr[i]);
        }
        size = n;
    }

    // Найти элемент 
    int findElement(int target) const {
        for (int i = 0; i < size; i++) {
            if (data[i] == target) {
                return i;
            }
        }
        return -1;
    }

    // Посчитать количество вхождений элемента
    int countOccurrences(int target) const {
        int count = 0;
        for (int i = 0; i < size; i++) {
            if (data[i] == target) {
                count++;
            }
        }
        return count;
    }

    // Проверить наличие элемента
    bool contains(int target) const {
        return findElement(target) != -1;
    }

    // Вывести массив на экран
    void showArray() const {
        cout << "Массив (" << size << " эл.): ";
        for (int i = 0; i < size; i++) {
            cout << data[i] << " ";
        }
        cout << endl;
    }

    // Геттер
    int getSize() const { return size; }
};

// Вспомогательная функция: полный отчёт по одному искомому числу
void search(const ElementFinder& finder, int target) {
    cout << "\nПоиск числа " << target << ":" << endl;
    int index = finder.findElement(target);
    if (index != -1) {
        cout << "  Индекс первого вхождения: " << index << endl;
    }
    else {
        cout << "  Индекс первого вхождения: -1 (элемент не найден)" << endl;
    }
    cout << "  Количество вхождений: "
         << finder.countOccurrences(target) << endl;
    cout << "  Элемент присутствует в массиве: "
         << (finder.contains(target) ? "да" : "нет") << endl;
}

int main() {
    setlocale(0, "");

    cout << "Класс ElementFinder (ПоискЭлементов)" << endl;

    // Исходный массив
    int numbers[] = { 5, 3, 8, 3, 1, 3, 9, 7 };
    int n = sizeof(numbers) / sizeof(numbers[0]);

    // Создание объекта и установка массива
    ElementFinder finder;
    finder.setArray(numbers, n);
    finder.showArray();

    // Использование методов
    search(finder, 3);   
    search(finder, 8);   
    search(finder, 4);   

    // Объект, созданный конструктором с параметрами
    int other[] = { 10, 20, 30, 20 };
    ElementFinder finder2(other, 4);
    cout << "\nВторой объект:" << endl;
    finder2.showArray();
    search(finder2, 20);

    cout << "\nНажмите Enter для выхода...";
    cin.get();
    return 0;
}
