#include <iostream>
#include <stdexcept> // Для std::invalid_argument
#include "FileItem.h"

using namespace std;

// Конструктор с параметрами (использует сеттер для проверки размера)
FileItem::FileItem(string name, int perms, double size)
    : fileName(name), permissionsCode(perms), sizeMB(0.0) {
    setSizeMB(size);
}

// Деструктор с диагностическим сообщением
FileItem::~FileItem() {
    // Вывод при удалении объекта из памяти
    cout << "  [Деструктор] Файл \"" << fileName << "\" удален из памяти.\n";
}

// Сеттер с проверкой корректности данных
void FileItem::setSizeMB(double size) {
    if (size < 0.0) {
        throw invalid_argument("Ошибка: размер файла не может быть отрицательным!");
    }
    sizeMB = size;
}

// Вывод информации об одном файле
void FileItem::print() const {
    cout << fileName;
    if (fileName.length() < 22) {
        for (size_t i = 0; i < 22 - fileName.length(); i++) {
            cout << " ";
        }
    }
    cout << "Права: " << permissionsCode << "   | "
        << fixed;
    cout.precision(2);
    cout << sizeMB << " МБ (" << getSizeKB() << " КБ)\n";
}

// Вывод всего массива объектов на экран
void printAllFiles(const vector<FileItem>& files) {
    if (files.empty()) {
        cout << "\n>>> Список файлов пуст.\n";
        return;
    }
    cout << "\n===================================================================\n";
    cout << "  №    ИМЯ ФАЙЛА             ДОСТУП     РАЗМЕР (МБ / КБ)\n";
    cout << "===================================================================\n";
    for (size_t i = 0; i < files.size(); i++) {
        cout << "  [" << i + 1 << "] ";
        files[i].print();
    }
    cout << "===================================================================\n";
}

// Подсчет среднего размера файла по всему вектору
double calculateAverageSize(const vector<FileItem>& files) {
    if (files.empty()) return 0.0;

    double totalSize = 0.0;
    for (size_t i = 0; i < files.size(); i++) {
        totalSize += files[i].getSizeMB();
    }
    return totalSize / files.size();
}
