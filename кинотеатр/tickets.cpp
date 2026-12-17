#include "tick.h"
#include <iostream>
#include <fstream>
#include <string>
#include <Windows.h>

using namespace std;

void showBoughtTickets(string fileName) {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    system("cls");
    string film, time, hall, row, seat, name, lastname, middlename, phone;

    cout << "\nЧтобы посмотреть билеты введите ФИО и номер телефона\n";

    cout << "Введите фамилию "; cin >> lastname; cout << "\n";
    cout << "Введите имя "; cin >> name; cout << "\n";
    cout << "Введите отчество "; cin >> middlename; cout << "\n";
    cout << "Введите номер телефона "; cin >> phone; cout << "\n";

    ifstream fin(fileName);

    if (!fin) {
        cout << "Не удалось открыть файл " << fileName << endl;
        return;
    }

    string line, str = "";
    int count = 0, schet = 0;

    while (getline(fin, line)) {
        string str = "";
        int schet = 0;

        for (int i = 0; i < 4; i++) {
            str += line.substr(schet, line.find(";", schet) - schet) + ";";
            schet = line.find(";", schet) + 1;
        }

        if (str == (lastname + ";" + name + ";" + middlename + ";" + phone + ";")) {
            count++;
            for (int i = 0; i < 5; i++) {
                string val = line.substr(schet, line.find(";", schet) - schet);
                switch (i) {
                case 0:
                    film = val;
                    break;
                case 1:
                    time = val;
                    break;
                case 2:
                    hall = val;
                    break;
                case 3:
                    row = val;
                    break;
                case 4:
                    seat = val;
                    break;
                }
                schet = line.find(";", schet) + 1;
            }
            cout << "Фильм: " << film << endl;
            cout << "Сеанс: " << time << endl;
            cout << "Зал: " << hall << endl;
            cout << "Ряд: " << row << endl;
            cout << "Место: " << seat << endl;
        }
    }

    fin.close();

    if (count == 0) {
        cout << "У вас нет купленных билетов." << endl;
    }
    else {
        cout << "\nВсего билетов: " << count << endl;
    }
}