#include <iostream>
#include <fstream>
#include <string>
#include <tick.h>
using namespace std;

void showBoughtTickets(string fileName, string login) {

    string film, time, hall, row, seat, name, lastname, middlename,phone;

    cout << "Чтобы посмотреть билеты введите ФИО и номер телефона\n";

    cout << "Введите фамилию"; cin >> lastname; cout << "\n";
    cout << "Введите имя"; cin >> name; cout << "\n";
    cout << "Введите отчество"; cin >> middlename; cout << "\n";
    cout << "Введите фамилию"; cin >> phone; cout << "\n";

    ifstream fin(fileName);

    if (!fin) {
        cout << "Не удалось открыть файл " << fileName << endl;
        return;
    }

    string line,str;
    int count = 0,schet = 0;

    while (getline(fin, line)) {
        
        for (int i = 0; i < 4; i++) {
            str += line.substr(schet, line.find(' '));
            schet = line.find(' ');
        }
        

        if (str == (lastname + " " + name + " " + middlename + " " + phone)) {
            count++;
            cout << "\nБилет № " << count << endl;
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
