#include "reg.h"
#include <iostream>
#include <fstream>
#include <string>
#include <Windows.h>

using namespace std;

void registerUser(string filename, string OrderFile) {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    system("cls");
    string lastName, firstName, middleName, phone, time, type, film, row, sit;

    cout << "Регистрация пользователя\n" << "Введите фамилию: ";
    getline(cin >> ws, lastName);

    cout << "Введите имя: ";
    getline(cin, firstName);

    cout << "Введите отчество: ";
    getline(cin, middleName);

    cout << "Введите номер телефона: ";
    getline(cin, phone);

    ifstream fin(OrderFile);

    string line, str = " ";
    int schet = 0;
    while (getline(fin, line)) {

        for (int i = 0; i < 5; i++) {
            str = line.substr(schet, line.find(";", schet) - schet);
            switch (i) {
            case 0:
                film = str;
                break;

            case 1:
                time = str;
                break;

            case 2:
                type = str;
                break;

            case 3:
                row = str;
                break;

            case 4:
                sit = str;
                break;
            }
            schet = line.find(';', schet) + 1;
        }
    }


    fin.close();

    ofstream outFile(filename, ios::app);
    if (!outFile) {
        cerr << "Ошибка: не удалось открыть файл для записи.\n";
        return;
    }

    outFile << lastName << ";" << firstName << ";" << middleName << ";" << phone << ";" << film << ";" << time << ";" << type << ";" << row << ";" << sit << "\n";
    cout << "Данные успешно сохранены!\n";
    outFile.close();
}
