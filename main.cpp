#include <iostream>
#include "h.h"
#ifdef _WIN64
#include <windows.h>
#endif
int main() {
    using namespace std;
    #ifdef _WIN64
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    #endif
    int choice;
    do {
        cout << "\n=== Выберите Задание ===" << endl;
        cout << "1. BackRec5" << endl;
        cout << "2. HomeDyn3 " << endl;
        cout << "3. HomeDyn15" << endl;
        cout << "0. Выход" << endl;
        cout << "Выберите: ";
        cin >> choice;
        switch (choice) {
        case 1: 
            BackRec();
            break;
        case 2:
            HomeDyn3();
            break;
        case 3:
            HomeDyn15();
            break;
        case 0:
            cout << "Программа завершена\n";
            break;
        default:
            cout << "Введены неверные данные\n";
        }
    } 
    while (choice != 0);
    return 0;
}
