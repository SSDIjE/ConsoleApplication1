

#include <iostream>
#include <fstream>
#include <string>
#include <reg.h>

using namespace std;

void registerUser(string filename) {
    string lastName, firstName, middleName, phone, time, type,film,row,sit;

    cout << "--- Регистрация пользователя ---\n"
        << "Введите фамилию: ";
    getline(cin >> ws, lastName);

    cout << "Введите имя: ";
    getline(cin, firstName);

    cout << "Введите отчество: ";
    getline(cin, middleName);

    cout << "Введите номер телефона: ";
    getline(cin, phone);

    ifstream fin("order.txt");

    string line,str = " ";
    int schet = 0;
    while (getline(fin, line)) {

        for (int i = 0; i <= 5; i++) {
            str = line.substr(schet, line.find(' '));
            switch (i){
                case 1:
                    film = str;
                break;

                case 2:
                    time = str;
                break;

                case 3:
                    type = str;
                break;

                case 4:
                    row = str;
                break;

                case 5:
                    sit = str;
                break;
            }
            schet = line.find(' ');
        }
    }

    fin.close();

    ofstream outFile(filename, ios::app);
    if (!outFile) {
        cerr << "Ошибка: не удалось открыть файл для записи.\n";
        return;
    }

    outFile << lastName << " " << firstName << " " << middleName << " " << phone << film << time << " " << type << " " << row << " " << sit << "\n";
    cout << "Данные успешно сохранены!\n";
    outFile.close();
}

