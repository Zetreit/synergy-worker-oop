#include "worker.h"
#include <vector>
#include <iostream>
#include <fstream>
#include <chrono>
#include <algorithm>
#include <windows.h>   // для русского языка

void printMenu() {
    std::cout << "\n══════════════════════════════════════════════\n";
    std::cout << "          СИСТЕМА УЧЕТА СОТРУДНИКОВ СИНЕРГИЯ\n";
    std::cout << "══════════════════════════════════════════════\n";
    std::cout << "1. Добавить нового работника\n";
    std::cout << "2. Показать всех работников\n";
    std::cout << "3. Отсортировать и показать по ФИО\n";
    std::cout << "4. Отсортировать и показать по стажу\n";
    std::cout << "5. Показать работников со стажем > N лет\n";
    std::cout << "6. Сохранить в файл workers.txt\n";
    std::cout << "0. Выход (с автосохранением)\n";
    std::cout << "══════════════════════════════════════════════\n";
    std::cout << "Выберите команду (0-6): ";
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::vector<WORKER> workers;

    // Автозагрузка при запуске
    std::ifstream inFile("workers.txt");
    if (inFile) {
        WORKER w;
        while (w.loadFromFile(inFile)) {
            workers.push_back(w);
        }
        std::cout << "✅ Загружено " << workers.size() << " работников из файла.\n";
    }

    while (true) {
        printMenu();

        int choice;
        std::cin >> choice;
        std::cin.ignore(10000, '\n');  // очистка буфера

        if (choice == 0) {
            // Автосохранение перед выходом
            std::ofstream outFile("workers.txt");
            for (const auto& w : workers) {
                w.saveToFile(outFile);
            }
            std::cout << "💾 Данные сохранены. До свидания!\n";
            break;
        }

        switch (choice) {case 1: { // ДОБАВИТЬ РАБОТНИКА
                std::string fio, pos;
                double sal;
                int year;

                std::cout << "ФИО: ";
                std::getline(std::cin, fio);

                std::cout << "Должность: ";
                std::getline(std::cin, pos);

                do {
                    std::cout << "Зарплата (>0): ";
                    std::cin >> sal;
                    if (std::cin.fail() || sal <= 0) {
                        std::cin.clear(); std::cin.ignore(10000, '\n');
                        std::cout << "Ошибка! Введите положительное число.\n";
                    }
                } while (sal <= 0);

                do {
                    std::cout << "Год поступления (1900-2026): ";
                    std::cin >> year;
                    if (std::cin.fail() || year < 1900 || year > 2026) {
                        std::cin.clear(); std::cin.ignore(10000, '\n');
                        std::cout << "Ошибка! Введите корректный год.\n";
                    }
                } while (year < 1900 || year > 2026);
                std::cin.ignore();

                workers.emplace_back(fio, pos, sal, year);
                std::cout << "✅ Работник успешно добавлен!\n";
                break;
            }

            case 2: { // ПОКАЗАТЬ ВСЕХ
                std::cout << "\n=== Все работники ===\n";
                if (workers.empty()) {
                    std::cout << "Список пуст.\n";
                } else {
                    for (const auto& w : workers) w.display();
                }
                break;
            }

            case 3: { // СОРТИРОВКА ПО ФИО
                std::sort(workers.begin(), workers.end());
                std::cout << "\n=== Отсортировано по ФИО ===\n";
                for (const auto& w : workers) w.display();
                break;
            }

            case 4: { // СОРТИРОВКА ПО СТАЖУ
                std::sort(workers.begin(), workers.end(), [](const WORKER& a, const WORKER& b) {
                    return a.getExperience() < b.getExperience();
                });
                std::cout << "\n=== Отсортировано по стажу (от меньшего) ===\n";
                for (const auto& w : workers) w.display();
                break;
            }

            case 5: { // ВЫВОД ПО СТАЖУ
                int thresh;
                std::cout << "Введите минимальный стаж (лет): ";
                std::cin >> thresh;
                std::cin.ignore();

                std::cout << "\n=== Работники со стажем > " << thresh << " лет ===\n";
                bool found = false;
                for (const auto& w : workers) {
                    if (w.getExperience() > thresh) {
                        w.display();
                        found = true;
                    }
                }
                if (!found) std::cout << "Таких работников нет.\n";
                break;
            }

            case 6: { // СОХРАНИТЬ В ФАЙЛ
                std::ofstream outFile("workers.txt");
                if (!outFile) {
                    std::cout << "❌ Ошибка открытия файла для записи!\n";
                    break;
                }
                for (const auto& w : workers) {
                    w.saveToFile(outFile);
                }
                std::cout << "💾 Сохранено " << workers.size() << " записей в workers.txt\n";
                break;
            }

            default:
                std::cout << "❌ Неправильная команда! Попробуйте снова.\n";
                break;}
    }

    return 0;
}