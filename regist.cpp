#include <iostream>
#include <fstream>
#include <string>

using namespace std;

void registerUser(const string& filename) {
    string lastName, firstName, middleName, phone;

    cout << "--- Регистрация пользователя ---\n"
        << "Введите фамилию: ";
    getline(cin >> ws, lastName);

    cout << "Введите имя: ";
    getline(cin, firstName);

    cout << "Введите отчество: ";
    getline(cin, middleName);

    cout << "Введите номер телефона: ";
    getline(cin, phone);

    ofstream outFile(filename, ios::app);
    if (!outFile) {
        cerr << "Ошибка: не удалось открыть файл для записи.\n";
        return;
    }

    outFile << lastName << " " << firstName << " " << middleName << " | Тел: " << phone << "\n";
    cout << "Данные успешно сохранены!\n";
}
int main() {
    setlocale(LC_ALL, "Russian");
    registerUser("users.txt");
    return 0;
}












