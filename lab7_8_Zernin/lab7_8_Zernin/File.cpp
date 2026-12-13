#include "File.h"

File::File(const std::string& path) : path_(path)
{
}

const std::string& File::getPath() const
{
    return path_;
}

void File::setPath(const std::string& path)
{
    path_ = path;
}
