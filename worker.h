#ifndef WORKER_H
#define WORKER_H

#include <string>
#include <fstream>

class WORKER {
private:
    std::string fio;       // фамилия и инициалы
    std::string position;  // должность
    double salary;         // зарплата
    int year_hired;        // год поступления

public:
    WORKER();                                      // конструктор по умолчанию
    WORKER(const std::string& f, const std::string& p, double s, int y);
    ~WORKER();                                     // деструктор

    void setFio(const std::string& f);
    void setPosition(const std::string& p);
    void setSalary(double s);
    void setYearHired(int y);

    std::string getFio() const;
    std::string getPosition() const;
    double getSalary() const;
    int getYearHired() const;
    int getExperience() const;                     // динамический стаж

    void display() const;
    bool saveToFile(std::ofstream& out) const;
    bool loadFromFile(std::ifstream& in);

    // operator< для сортировки по ФИО
    bool operator<(const WORKER& other) const;
};

#endif