#include "seance.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <Windows.h>

using namespace std;

int seanceFunc(string orderFile, string seanceFile, int number) {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    system("cls");

    vector <string> stroki, newstroki;

    ifstream Fin(seanceFile);

    if (!Fin.is_open()) {

        cout << "Не удалось открыть файл с сеансами";

        return 0;
    }

    string stroka;

    while (getline(Fin, stroka)) {
        stroki.push_back(stroka);
    }
    Fin.close();
    cout << "Выберите сеансы:";
    newstroki = { stroki[(number - 1) * 3],stroki[number * 3 - 2], stroki[number * 3 - 1] };
    cout << "\n1." << newstroki[0].substr(0, 13) << "\n2." << newstroki[1].substr(0, 13) << "\n3." << newstroki[2].substr(0, 13) << "\n";

    cin >> number;

    cout << "Вы выбрали:" << newstroki[number - 1].substr(0, 13);
    cout << "\nДля продолжения нажмие Enter\n";

    int count = 0;

    Fin.open(seanceFile);

    while (getline(Fin, stroka)) {

        if (stroka == newstroki[number - 1]) {
            break;
        }
        count++;
    }

    Fin.close();

    ofstream Fout(orderFile, ios::app);
    Fout << newstroki[number - 1].substr(0, 11) << ";";
    Fout.close();

    return count;

}