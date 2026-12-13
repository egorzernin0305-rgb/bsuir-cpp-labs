#pragma once
#include <iostream>
#include <fstream>
#include "String.h"

// Иерархия (3 уровня):
//
//   VM
//   +-- StationaryVM
//   |     +-- Monoblock
//   +-- PortableVM
//         +-- Laptop
//         +-- Tablet

// ======================= Уровень 1: вычислительная машина =======================
class VM {
private:
    String brand_;                                  // бренд
    int year_;                                      // год выпуска
    String releaseDate_;                            // дата выпуска, формат DD.MM.YYYY

    static int created_;                            // сколько объектов создано
    static int destroyed_;                          // сколько удалено

public:
    VM();                                           // без параметров
    VM(const String& brand, int year);              // с параметрами
    virtual ~VM();                                  // виртуальный, чтобы delete через VM* вызывал все деструкторы

    VM(const VM&) = delete;                         // копировать объекты иерархии не нужно
    VM& operator=(const VM&) = delete;

    const String& getBrand() const;
    void setBrand(const String& brand);
    int getYear() const;
    void setYear(int year);
    const String& getReleaseDate() const;
    void setReleaseDate(const String& date);

    virtual const char* typeName() const;           // название класса для таблицы и вывода

    virtual void read();                            // ввод с консоли через библиотеку Input
    virtual void save(std::ostream& out) const;     // сохранение объекта в текстовый файл
    virtual void load(std::istream& in);            // загрузка объекта из текстового файла
    virtual void writeBinary(std::ostream& out) const;  // сохранение в бинарный файл
    virtual void readBinary(std::istream& in);          // загрузка из бинарного файла

    void printRow() const;                          // одна строка таблицы
    static void printHeader();                      // шапка таблицы (отдельный метод)
    static void printTable(VM* const* items, int count);   // вся таблица: шапка + строки

    static int getCreated();
    static int getDestroyed();
    static int getAlive();

    friend std::ostream& operator<<(std::ostream& out, const VM& vm);
    friend std::istream& operator>>(std::istream& in, VM& vm);

protected:
    virtual void printSpecificCells() const;        // ячейки с характеристиками конкретного класса
};

// Текстовый файл: перегруженные операторы для файловых потоков
// (для std::cin / std::cout остаются обычные версии с подсказками).
std::ofstream& operator<<(std::ofstream& out, const VM& vm);
std::ifstream& operator>>(std::ifstream& in, VM& vm);
