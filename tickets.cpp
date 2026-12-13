#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

void showBoughtTickets(const string& fileName, const string& login) {
    ifstream fin(fileName);

    if (!fin) {
        cout << "Не удалось открыть файл " << fileName << endl;
        return;
    }

    string line;
    int count = 0;

    while (getline(fin, line)) {
        stringstream ss(line);
        string user, film, time, hall, row, seat;

        if (!getline(ss, user, ';') || !getline(ss, film, ';') ||
            !getline(ss, time, ';') || !getline(ss, hall, ';') ||
            !getline(ss, row, ';') || !getline(ss, seat)) {
            continue;
        }

        if (user == login) {
            count++;
            cout << "\nБилет № " << count << endl;
            cout << "Фильм: " << film << endl;
            cout << "Сеанс: " << time << endl;
            cout << "Зал: " << hall << endl;
            cout << "Ряд: " << row << endl;
            cout << "Место: " << seat << endl;
        }
    }

    if (count == 0) {
        cout << "У вас нет купленных билетов." << endl;
    } else {
        cout << "\nВсего билетов: " << count << endl;
    }
}
