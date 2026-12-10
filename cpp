#include <iostream>
#include <iomanip>
#include <algorithm>

using namespace std;

using WORD = unsigned short;
using HANDLE = int;
using SHORT = short;
struct COORD {
    SHORT X;
    SHORT Y;
};

#define STD_OUTPUT_HANDLE 1

HANDLE GetStdHandle(int) {
    return 0;
}

void SetConsoleTextAttribute(HANDLE, WORD) {
}

void SetConsoleCursorPosition(HANDLE, COORD) {
}

void SetConsoleCP(unsigned int) {
}

void SetConsoleOutputCP(unsigned int) {
}

void setStyleAndCenter(WORD color, int row, int col) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
    COORD pos;
    pos.X = static_cast<SHORT>(col);
    pos.Y = static_cast<SHORT>(row);
    SetConsoleCursorPosition(hConsole, pos);
}

void resetConsole() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, 7);
}

bool isLuckyTicket(int number) {
    int d1 = (number / 100000) % 10;
    int d2 = (number / 10000) % 10;
    int d3 = (number / 1000) % 10;
    int d4 = (number / 100) % 10;
    int d5 = (number / 10) % 10;
    int d6 = number % 10;
    return (d1 + d2 + d3) == (d4 + d5 + d6);
}

void solveTaskOne() {
    int startNum, endNum;
    cout << "Введіть початковий номер (000000 - 999999): ";
    cin >> startNum;
    cout << "Введіть кінцевий номер   (000000 - 999999): ";
    cin >> endNum;

    if (startNum < 0 || endNum > 999999 || startNum > endNum) {
        setStyleAndCenter(0x4F, 12, 22);
        cout << "Помилка: некоректний діапазон номерів.";
        resetConsole();
        return;
    }

    int count = 0;
    for (int ticket = startNum; ticket <= endNum; ++ticket) {
        if (isLuckyTicket(ticket)) {
            ++count;
        }
    }

    system("cls");
    setStyleAndCenter(0x1E, 10, 20);
    cout << "РЕЗУЛЬТАТ ЗАДАЧІ 1 (ЩАСЛИВІ КВИТКИ)";
    setStyleAndCenter(0x1F, 12, 20);
    cout << "Діапазон: " << setw(6) << setfill('0') << startNum
         << " - " << setw(6) << setfill('0') << endNum;
    setStyleAndCenter(0x1A, 14, 20);
    cout << "Кількість щасливих квитків: " << count;
    resetConsole();
}

void solveTaskTwo() {
    long long a, b, c, d;
    cout << "Введіть чотири натуральних числа: ";
    cin >> a >> b >> c >> d;

    if (a <= 0 || b <= 0 || c <= 0 || d <= 0) {
        setStyleAndCenter(0x4F, 12, 22);
        cout << "Помилка: усі числа повинні бути натуральними.";
        resetConsole();
        return;
    }

    long long evenProduct = 1;
    bool hasEven = false;
    long long nums[4] = { a, b, c, d };

    for (int i = 0; i < 4; ++i) {
        if (nums[i] % 2 == 0) {
            evenProduct *= nums[i];
            hasEven = true;
        }
    }

    long long maxVal = max({ a, b, c, d });
    double ratio = static_cast<double>(a) / static_cast<double>(maxVal);

    system("cls");
    setStyleAndCenter(0x2E, 10, 20);
    cout << "РЕЗУЛЬТАТ ЗАДАЧІ 2 (ЧОТИРИ НАТУРАЛЬНІ ЧИСЛА)";
    setStyleAndCenter(0x2F, 12, 20);
    if (hasEven) {
        cout << "Добуток парних чисел: " << evenProduct;
    } else {
        cout << "Добуток парних чисел: парних чисел немає";
    }
    setStyleAndCenter(0x2F, 14, 20);
    cout << "Відношення першого числа до найбільшого: "
         << fixed << setprecision(4) << ratio;
    resetConsole();
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int choice;
    do {
        system("cls");
        cout << "========================================" << endl;
        cout << "              ГОЛОВНЕ МЕНЮ              " << endl;
        cout << "========================================" << endl;
        cout << "1 - Розв'язування першої задачі" << endl;
        cout << "2 - Розв'язування другої задачі" << endl;
        cout << "0 - Вихід" << endl;
        cout << "----------------------------------------" << endl;
        cout << "Ваш вибір: ";
        cin >> choice;

        system("cls");
        switch (choice) {
            case 1:
                solveTaskOne();
                setStyleAndCenter(0x07, 18, 20);
                system("pause");
                break;
            case 2:
                solveTaskTwo();
                setStyleAndCenter(0x07, 18, 20);
                system("pause");
                break;
            case 0:
                setStyleAndCenter(0x0B, 12, 30);
                cout << "Роботу завершено.";
                resetConsole();
                break;
            default:
                setStyleAndCenter(0x4F, 12, 24);
                cout << "Невірний вибір пункту меню.";
                resetConsole();
                setStyleAndCenter(0x07, 15, 24);
                system("pause");
                break;
        }
    } while (choice != 0);

    return 0;
}
