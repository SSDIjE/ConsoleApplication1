#include "menu.h"
#include "chfilm.h"
#include "seance.h"
#include "zal.h"
#include "reg.h"
#include "tick.h"

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <conio.h>
#include <Windows.h>
#include <cstdio>



using namespace std;


int main() {
    system("cls");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);


    string filmfile = "data\\film.txt";
    string orederfile = "data\\order.txt";
    string polzavateli = "data\\polzavateli.txt";
    string seancefile = "data\\seance.txt";

    int choice = 0;

    choice = Basa(choice);

    int key = _getch();

    if (choice == 1) {
        if (key == 13) choice = choseMovice(filmfile, orederfile);
        if (choice == -1) return 0;

        key = _getch();
        if (key == 13) choice = seanceFunc(orederfile, seancefile, choice);

        key = _getch();
        if (key == 13)  if (zal(choice, seancefile, orederfile) == 0) return 0;

        key = _getch();
        if (key == 13) registerUser(polzavateli, orederfile);
    }
    else if (choice == 2) {

        showBoughtTickets(polzavateli);

    }

    else if (choice == 3) {
        exit(0);
    }

    else {
        cout << "Вы ввели недопустимое значение";
        main();
    }
}