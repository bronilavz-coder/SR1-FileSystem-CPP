#pragma once
#include <string>
#include <vector>

class FileItem {
private:
    std::string fileName;   // Имя файла
    int permissionsCode;    // Код прав доступа, например 755
    double sizeMB;          // Размер в мегабайтах

public:
    FileItem(std::string name, int perms, double size);

    ~FileItem();

    // Сеттер с проверкой и выбросом исключения std::invalid_argument
    void setSizeMB(double size);

    // Обычные геттеры
    std::string getFileName() const { return fileName; }
    int getPermissionsCode() const { return permissionsCode; }
    double getSizeMB() const { return sizeMB; }

    // Вычисляемый геттер: переводит мегабайты в килобайты
    double getSizeKB() const { return sizeMB * 1024.0; }

    // Метод вывода одного объекта
    void print() const;
};

void printAllFiles(const std::vector<FileItem>& files);
double calculateAverageSize(const std::vector<FileItem>& files);
