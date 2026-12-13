#pragma once
#include <string>

// Базовый класс файла: хранит путь и ничего не знает о формате данных.
class File
{
protected:
    std::string path_;                              // путь к файлу

public:
    explicit File(const std::string& path);
    virtual ~File() = default;

    const std::string& getPath() const;
    void setPath(const std::string& path);
};
