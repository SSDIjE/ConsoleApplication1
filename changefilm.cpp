﻿#include <chfilm.h>
int choseMovice(string filmFile, string orderFile) {
    const int A = 100;
    string film[A];
    int count = 0;

    try {
        ifstream Fin;
        Fin.open(filmFile);

        if (!Fin) {
            throw "Не удалось открыть файл с фильмами";
        }
        while (count < A && getline(Fin, film[count])) {
            if (film[count] != "") {
                count++;
            }
        }
        Fin.close();

        if (count == 0) {
            throw "Файл пустой - фильмов нет";
        }
        cout << "Выберите фильм: " << endl;
        for (int i = 0; i < count; i++) {
            cout << i + 1 << ". " << film[i] << "\n";
        }
        int choice;
        cout << "Введите номер фильма: " << endl;
        cin >> choice;

        if (choice < 1 || choice > count) {
            cout << "Неверный номер фильма!";
            return -1;
        } 

        ofstream Fout;
        Fout.open(orderFile, ios::out);

        if (!Fout) {
            throw "Не удалось открыть файл для записи вашего выбора!";
        }

        Fout << film[choice - 1] << endl;
        Fout.close();

        cout << "Вы выбрали: " << film[choice - 1] << endl;
        return choice;
    }
    catch (const char* err) {
        cout << "Ошибка: " << err << endl;
        return -1;
    }
}


