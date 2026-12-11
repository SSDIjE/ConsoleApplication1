#include <iostream>
#include <fstream>
#include <string>

// Функция регистрации пользователя
void registerUser(const std::string& filename) {
    std::string lastName, firstName, middleName, phone;

    std::cout << "--- Регистрация пользователя ---\n";

    std::cout << "Введите фамилию: ";
    std::getline(std::cin >> std::ws, lastName);

    std::cout << "Введите имя: ";
    std::getline(std::cin >> std::ws, firstName);

    std::cout << "Введите отчество: ";
    std::getline(std::cin >> std::ws, middleName);

    std::cout << "Введите номер телефона: ";
    std::getline(std::cin >> std::ws, phone);

    // Открываем файл в режиме добавления (std::ios::app), чтобы не перезаписывать старые данные
    std::ofstream outFile(filename, std::ios::app);

    if (outFile.is_open()) {
        outFile << lastName << " " << firstName << " " << middleName << " | Тел: " << phone << "\n";
        outFile.close();
        std::cout << "Данные успешно сохранены!\n";
    }
    else {
        std::cerr << "Ошибка: не удалось открыть файл для записи.\n";
    }
}

int main() {
    // Для корректного отображения кириллицы в Windows может потребоваться настройка кодировки консоли
    setlocale(LC_ALL, "Russian");

    std::string file = "users.txt";
    registerUser(file);

    return 0;
}














