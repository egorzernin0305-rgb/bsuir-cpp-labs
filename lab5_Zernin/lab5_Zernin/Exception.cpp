#include "Exception.h"
#include <cstring>

namespace
{
    // Безопасное копирование строки в буфер фиксированного размера.
    void copyText(char* dest, std::size_t size, const char* src)
    {
        if (size == 0)
            return;
        if (src == nullptr)
            src = "";
        std::size_t length = std::strlen(src);
        if (length >= size)
            length = size - 1;
        std::memcpy(dest, src, length);
        dest[length] = '\0';
    }
}

Exception::Exception(int code, const char* message) : code_(code)
{
    copyText(message_, MESSAGE_SIZE, message);
}

ExceptionVvod::ExceptionVvod(int code, const char* message, const char* field)
    : Exception(code, message)
{
    copyText(field_, FIELD_SIZE, field);
}

ExceptionFile::ExceptionFile(int code, const char* message, const char* fileName, const char* operation)
    : Exception(code, message)
{
    copyText(fileName_, FILE_NAME_SIZE, fileName);
    copyText(operation_, OPERATION_SIZE, operation);
}

ExceptionContainer::ExceptionContainer(int code, const char* message, unsigned position, unsigned size)
    : Exception(code, message), position_(position), size_(size)
{
}
