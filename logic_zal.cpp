#include <iostream>
#include <fstream>
#include <string>
#include "zal.h"

using namespace std;

void zal(int seanceNumber) {

    ifstream fin("seance.txt");
    if (!fin.is_open()) {
        cout << "Ошибка: файл seance.txt не найден!" << endl;
    }

    string time, type, seats;
    bool found = false;

    int currentSeance = 1;
    string line;

    while (getline(fin, line)) {
        
        if (line.empty()) continue;

        if (currentSeance == seanceNumber) {
         
            if (line.find("М") != string::npos || line.find("M") != string::npos) {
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
        return;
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
    else {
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
    }

    int r = row - 1;
    int c = col - 1;

    if (mesto[r][c] != '$') {
        cout << "Ошибка: это место уже занято!" << endl;
    }

    mesto[r][c] = '0';
    ofstream mout("trash.txt");
    mout << r * c;
    mout.close;

    string newSeats = "";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            newSeats += mesto[i][j];
        }
    }
    ifstream fin2("seance.txt");
    ofstream fout("temp.txt");

    currentSeance = 1;
    while (getline(fin2, line)) {
        if (line.empty()) {
            fout << "\n";
            continue;
        }
        if (currentSeance == seanceNumber) {
            fout << time << "\t" << type << " " << newSeats << "\n";
        }
        else {
            fout << line << "\n";
        }
        currentSeance++;
    }
    fin2.close();
    fout.close();

    remove("seance.txt");
    rename("temp.txt", "seance.txt");
}