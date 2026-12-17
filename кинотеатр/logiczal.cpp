#include "zal.h"
#include <iostream>
#include <fstream>
#include <string>
#include <cstdio>
#include <Windows.h>

using namespace std;

int zal(int seanceNumber, string seanceFile, string orderFile) {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    system("cls");
    ifstream fin(seanceFile);
    if (!fin.is_open()) {
        cout << "Ошибка: файл seance.txt не найден!" << endl;
        return 0;
    }

    string time, type, seats;
    bool found = false;

    int currentSeance = 0;
    string line;

    while (getline(fin, line)) {

        if (line.empty()) continue;

        if (currentSeance == seanceNumber) {

            if (line.find("М", 11) != string::npos || line.find("M", 11) != string::npos) {
                type = "М";
                time = line.substr(0, 11);
                seats = line.substr(line.length() - 9);
            }
            else {
                type = "Б";
                time = line.substr(0, 11);
                seats = line.substr(line.length() - 16);
            }
            found = true;
            break;
        }
        currentSeance++;
    }
    fin.close();

    if (!found) {
        cout << "Ошибка: сеанс не найден!" << endl;
        return 0;
    }

    char mesto[4][4];
    int rows = 0, cols = 0;

    if (type == "М") {
        rows = 3; cols = 3;
        int k = 0;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                mesto[i][j] = seats[k];
                k++;
            }
        }
    }
    if (type == "Б") {
        rows = 4; cols = 4;
        int k = 0;
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                mesto[i][j] = seats[k];
                k++;
            }
        }
    }

    cout << "   ";
    for (int j = 1; j <= cols; j++) {
        cout << j << " ";
    }
    cout << "\n";

    for (int i = 0; i < rows; i++) {
        cout << i + 1 << "  ";
        for (int j = 0; j < cols; j++) {
            cout << mesto[i][j] << " ";
        }
        cout << "\n";
    }

    int row, col;
    cout << "\nВведите ряд и место (через пробел): ";
    cin >> row >> col;

    if (row < 1 || row > rows || col < 1 || col > cols) {
        cout << "Ошибка: такого места нет!" << endl;
        return 0;
    }

    int r = row - 1;
    int c = col - 1;

    if (mesto[r][c] != '$') {
        cout << "Ошибка: это место уже занято!" << endl;
        return 0;
    }
    mesto[r][c] = '0';

    string newSeats = "";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            newSeats += mesto[i][j];
        }
    }
    ifstream fin2(seanceFile);
    ofstream fout("data\\temp.txt");

    currentSeance = 0;
    while (getline(fin2, line)) {
        if (line.empty()) {
            fout << "\n";
            continue;
        }
        if (currentSeance == seanceNumber) {
            fout << time << ";" << type << ";" << newSeats << "\n";
        }
        else {
            fout << line << "\n";
        }
        currentSeance++;
    }
    fout.close();
    fin2.close();

    remove(seanceFile.c_str());
    rename("data\\temp.txt", seanceFile.c_str());

    ofstream Fout(orderFile, ios::app);
    Fout << type << ";" << row << ";" << col << ";";
    Fout.close();
    cout << "Для продолжения нажмие Enter " << endl;

    return 1;
}