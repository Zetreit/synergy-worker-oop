#include "worker.h"
#include <iostream>
#include <chrono>
#include <ctime>


WORKER::WORKER() : salary(0.0), year_hired(0) {}

WORKER::WORKER(const std::string& f, const std::string& p, double s, int y)
    : fio(f), position(p), salary(s), year_hired(y) {}

WORKER::~WORKER() {
    // можно добавить логирование при необходимости
}

void WORKER::setFio(const std::string& f) { fio = f; }
void WORKER::setPosition(const std::string& p) { position = p; }
void WORKER::setSalary(double s) { if (s > 0) salary = s; }
void WORKER::setYearHired(int y) { if (y > 1900 && y <= 2026) year_hired = y; }

std::string WORKER::getFio() const { return fio; }
std::string WORKER::getPosition() const { return position; }
double WORKER::getSalary() const { return salary; }
int WORKER::getYearHired() const { return year_hired; }

int WORKER::getExperience() const {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm* tm = std::localtime(&t);
    return (tm->tm_year + 1900) - year_hired;
}

void WORKER::display() const {
    std::cout << "ФИО: " << fio << " | Должность: " << position
              << " | З/п: " << salary << " руб. | Год: " << year_hired
              << " | Стаж: " << getExperience() << " лет\n";
}

bool WORKER::saveToFile(std::ofstream& out) const {
    if (!out) return false;
    out << fio << '\n' << position << '\n' << salary << '\n' << year_hired << '\n';
    return true;
}

bool WORKER::loadFromFile(std::ifstream& in) {
    if (!std::getline(in, fio)) return false;
    std::getline(in, position);
    in >> salary >> year_hired;
    in.ignore(); // \n
    return true;
}

bool WORKER::operator<(const WORKER& other) const {
    return fio < other.fio; // сортировка по ФИО
}