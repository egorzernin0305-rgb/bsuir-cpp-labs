#pragma once
#include <exception>

#define MESSAGE_SIZE 80
#define FIELD_SIZE 32
#define FILE_NAME_SIZE 260
#define OPERATION_SIZE 16

// Диапазоны кодов ошибок:
//   1..100   - ошибки ввода (ExceptionVvod)
//   101..200 - ошибки работы с файлами (ExceptionFile)
//   201..300 - ошибки контейнера (ExceptionContainer)

// ---------- коды ExceptionVvod ----------
enum InputErrorCode
{
    ERR_INPUT_EMPTY = 1,            // пустая строка
    ERR_INPUT_NOT_NUMBER = 2,       // введено не число
    ERR_INPUT_NUMBER_RANGE = 3,     // число вне диапазона
    ERR_INPUT_NAME_EMPTY = 4,       // пустое имя
    ERR_INPUT_NAME_SYMBOL = 5,      // в имени цифра или символ
    ERR_INPUT_NAME_MIXED = 6,       // смешаны латиница и кириллица
    ERR_INPUT_DATE_FORMAT = 7,      // дата не в формате DD.MM.YYYY
    ERR_INPUT_DATE_DAY = 8,         // неверный день
    ERR_INPUT_DATE_MONTH = 9,       // неверный месяц
    ERR_INPUT_DATE_YEAR = 10,       // неверный год
    ERR_INPUT_LINE_EMPTY = 11,      // пустая строка (например, имя файла)
    ERR_INPUT_NAME_LONG = 12        // имя длиннее MAX_LENGTH
};

// ---------- коды ExceptionFile ----------
enum FileErrorCode
{
    ERR_FILE_OPEN_READ = 101,       // не удалось открыть файл на чтение
    ERR_FILE_OPEN_WRITE = 102,      // не удалось открыть файл на запись
    ERR_FILE_READ = 103,            // ошибка чтения
    ERR_FILE_WRITE = 104,           // ошибка записи
    ERR_FILE_FORMAT = 105,          // неверный формат файла
    ERR_FILE_EOF = 106              // неожиданный конец файла / потока
};

// ---------- коды ExceptionContainer ----------
enum ContainerErrorCode
{
    ERR_CONTAINER_EMPTY = 201,      // операция над пустым контейнером
    ERR_CONTAINER_POSITION = 202    // неверная позиция в контейнере
};

// ======================= базовый класс =======================
class Exception : public std::exception
{
protected:
    int code_;                      // код ошибки
    char message_[MESSAGE_SIZE];    // текст ошибки

public:
    Exception(int code, const char* message);

    int getCode() const { return code_; }
    const char* what() const noexcept override { return message_; }
};

// ======================= ошибки ввода =======================
class ExceptionVvod : public Exception
{
private:
    char field_[FIELD_SIZE];        // поле, при вводе которого произошла ошибка

public:
    ExceptionVvod(int code, const char* message, const char* field);

    const char* getField() const { return field_; }
};

// ======================= ошибки файлов =======================
class ExceptionFile : public Exception
{
private:
    char fileName_[FILE_NAME_SIZE]; // имя файла
    char operation_[OPERATION_SIZE];// операция: read / write

public:
    ExceptionFile(int code, const char* message, const char* fileName, const char* operation);

    const char* getFileName() const { return fileName_; }
    const char* getOperation() const { return operation_; }
};

// ======================= ошибки контейнера =======================
class ExceptionContainer : public Exception
{
private:
    unsigned position_;             // запрошенная позиция
    unsigned size_;                 // текущий размер контейнера

public:
    ExceptionContainer(int code, const char* message, unsigned position, unsigned size);

    unsigned getPosition() const { return position_; }
    unsigned getSize() const { return size_; }
};
