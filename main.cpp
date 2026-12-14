// Самостоятельная работа: Создание класса и объектов класса (Вариант 18: Файловая система)

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <clocale>
#include <windows.h>
#include "FileItem.h"

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    // Пункт 6 ТЗ: начальный вектор из 5 готовых объектов в коде
    vector<FileItem> files;
    files.reserve(20);

    files.push_back(FileItem("kernel.sys", 755, 14.5));
    files.push_back(FileItem("config.ini", 644, 0.25));
    files.push_back(FileItem("database.dbf", 600, 128.4));
    files.push_back(FileItem("readme.txt", 644, 0.05));
    files.push_back(FileItem("backup_2026.tar", 700, 512.0));

    system("cls");

    int command = 0;
    while (command != 5) {
        cout << "\n===================================================================\n";
        cout << "                    МЕНЕДЖЕР ФАЙЛОВОЙ СИСТЕМЫ                     \n";
        cout << "===================================================================\n";
        cout << "  1. Показать список файлов\n";
        cout << "  2. Добавить новый файл\n";
        cout << "  3. Удалить файл из списка\n";
        cout << "  4. Статистика (средний размер и общий объем в КБ)\n";
        cout << "  5. Выход из программы\n";
        cout << "===================================================================\n";
        cout << "  Выберите действие (1-5): ";
        cin >> command;
        cin.ignore();

        // 1. Вывод массива объектов
        if (command == 1) {
            printAllFiles(files);
        }

        // 2. Добавление нового объекта с проверкой исключения
        else if (command == 2) {
            string name;
            int perms;
            double size;

            cout << "\n--- ДОБАВЛЕНИЕ НОВОГО ФАЙЛА ---\n";
            cout << "  Имя файла:         ";
            getline(cin, name);
            cout << "  Код прав доступа:  ";
            cin >> perms;
            cout << "  Размер файла (МБ): ";
            cin >> size;
            cin.ignore();

            try {
                FileItem newFile(name, perms, size);
                files.push_back(newFile);
                cout << "\n>>> Файл успешно добавлен в список.\n";
                cout << fixed;
                cout.precision(2);
                cout << ">>> Актуальный средний размер файла: " << calculateAverageSize(files) << " МБ.\n";
            }
            catch (const invalid_argument& e) {
                cout << "\n>>> " << e.what() << "\n";
                cout << ">>> Файл не был добавлен.\n";
            }
        }

        // 3. Удаление выбранного файла (наглядная демонстрация работы деструктора)
        else if (command == 3) {
            if (files.empty()) {
                cout << "\n>>> Список файлов пуст, удалять нечего.\n";
            }
            else {
                printAllFiles(files);
                int delIndex;
                cout << "  Введите номер файла для удаления (1-" << files.size() << "): ";
                cin >> delIndex;
                cin.ignore();

                if (delIndex >= 1 && delIndex <= (int)files.size()) {
                    cout << "\n";
                    files.erase(files.begin() + (delIndex - 1));
                    cout << ">>> Файл успешно удален из списка.\n";
                }
                else {
                    cout << "\n>>> Неверный номер файла!\n";
                }
            }
        }

        // 4. Расчет среднего значения и вызов вычисляемого геттера getSizeKB() в main
        else if (command == 4) {
            if (files.empty()) {
                cout << "\n>>> Список файлов пуст.\n";
            }
            else {
                double totalKB = 0.0;
                for (size_t i = 0; i < files.size(); i++) {
                    // Вызов вычисляемого геттера у объектов в main (пункт 4 ТЗ)
                    totalKB += files[i].getSizeKB();
                }

                cout << fixed;
                cout.precision(2);
                cout << "\n--- СТАТИСТИКА ПО ФАЙЛАМ ---\n";
                cout << "  Всего файлов в списке: " << files.size() << "\n";
                cout << "  Средний размер файла:  " << calculateAverageSize(files) << " МБ\n";
                cout << "  Общий объем в КБ:      " << totalKB << " КБ\n";
            }
        }

        // 5. Выход из программы
        else if (command == 5) {
            cout << "\n>>> Завершение работы программы...\n";
        }
    }

    return 0;
}
