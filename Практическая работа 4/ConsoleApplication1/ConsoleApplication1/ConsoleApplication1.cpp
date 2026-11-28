#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <cctype>
#include <windows.h>

using namespace std;

const string FOOD_FILE = "food.txt";        
const string COLOR_FILE = "background.txt"; 

string trim(const string& s) {
    size_t first = s.find_first_not_of(" \t");
    if (first == string::npos) return "";
    size_t last = s.find_last_not_of(" \t");
    return s.substr(first, last - first + 1);
}

string toLower(string s) {
    for (size_t i = 0; i < s.size(); i++)
        s[i] = (char)tolower((unsigned char)s[i]);
    return s;
}

bool applyBackground(const string& color) {
    if (color == "black")       system("color 0F"); // чёрный фон
    else if (color == "blue")   system("color 1F"); // синий фон
    else if (color == "green")  system("color 2F"); // зелёный фон
    else if (color == "red")    system("color 4F"); // красный фон
    else if (color == "yellow") system("color 6F"); // жёлтый фон
    else if (color == "white")  system("color F0"); // белый фон
    else return false;
    return true;
}

void favoriteFood() {
    string food;
    ifstream fin(FOOD_FILE);
    bool needInput = true;

    if (fin.is_open()) {
        getline(fin, food);
        fin.close();
        food = trim(food);
        if (!food.empty()) {
            cout << "Любимая еда: " << food << endl;
            string choice;
            while (true) {
                cout << "Хотите изменить? (y/n): ";
                getline(cin, choice);
                choice = toLower(trim(choice));
                if (choice == "y" || choice == "n") break;
                cout << "Ошибка: введите y или n." << endl;
            }
            needInput = (choice == "y");
        }
    }

    if (needInput) {
        while (true) {
            cout << "Введите любимую еду: ";
            getline(cin, food);
            food = trim(food);
            if (food.empty())
                cout << "Ошибка: строка не должна быть пустой." << endl;
            else if (food.size() > 50)
                cout << "Ошибка: не более 50 символов." << endl;
            else break;
        }
        ofstream fout(FOOD_FILE);
        if (!fout.is_open()) {
            cout << "Ошибка: не удалось сохранить данные в файл." << endl;
            return;
        }
        fout << food;
        fout.close();
        cout << "Любимая еда сохранена!" << endl;
    }
}

void backgroundColor() {
    string color;
    ifstream fin(COLOR_FILE);
    bool needInput = true;

    if (fin.is_open()) {
        fin >> color;
        fin.close();
        if (applyBackground(color)) {   // восстановление при запуске
            cout << "Восстановлен цвет фона: " << color << endl;
            string choice;
            while (true) {
                cout << "Хотите изменить цвет фона? (y/n): ";
                getline(cin, choice);
                choice = toLower(trim(choice));
                if (choice == "y" || choice == "n") break;
                cout << "Ошибка: введите y или n." << endl;
            }
            needInput = (choice == "y");
        }
    }

    if (needInput) {
        while (true) {
            cout << "Введите цвет фона (black, blue, green, red, yellow, white): ";
            getline(cin, color);
            color = toLower(trim(color));
            if (applyBackground(color)) break;
            cout << "Ошибка: такого цвета нет в списке." << endl;
        }
        ofstream fout(COLOR_FILE);
        if (!fout.is_open()) {
            cout << "Ошибка: не удалось сохранить данные в файл." << endl;
            return;
        }
        fout << color;
        fout.close();
        cout << "Цвет фона сохранён!" << endl;
    }
}

int main() {
    SetConsoleCP(1251);          // Установка кодировки ввода (чтение с клавиатуры)
    SetConsoleOutputCP(1251);    // Установка кодировки вывода (отображение на экране)
    setlocale(LC_ALL, "Russian"); // Корректная локализация встроенных библиотек C++

    backgroundColor(); // сначала восстанавливаем фон при запуске
    favoriteFood();
    return 0;
}