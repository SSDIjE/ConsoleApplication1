#include "menu.h"
#include <iostream>
#include <string>
#include <Windows.h>

using namespace std;
int Basa(int choice) {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    string str[3] = { "1.Купить билет","2.Проверить купленные билеты","3.Выход" };
    cout << "Здравствйте, что хотите сделать?\n" << str[0] << "\n" << str[1] << "\n" << str[2] << "\n";
    cin >> choice;
    cout << "вы выбрали:" << str[choice - 1];
    cout << "\nДля продолжения нажмие Enter";
    return choice;
}