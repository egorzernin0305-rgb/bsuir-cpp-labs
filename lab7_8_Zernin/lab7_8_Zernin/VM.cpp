#include "VM.h"
#include "TableUtils.h"
#include "Input.h"

#include <iomanip>
#include <string>

int VM::created_ = 0;
int VM::destroyed_ = 0;

VM::VM() : brand_("noname"), year_(2000), releaseDate_("01.01.2000")
{
    ++created_;
    std::cout << "VM() created: " << brand_ << std::endl;
}

VM::VM(const String& brand, int year) : brand_(brand), year_(2000), releaseDate_("01.01.2000")
{
    setBrand(brand);                                // проверка через сеттер
    setYear(year);                                  // проверка через сеттер
    ++created_;
    std::cout << "VM(brand, year) created: " << brand_ << ", " << year_ << std::endl;
}

VM::~VM()
{
    ++destroyed_;
    std::cout << "~VM() destroyed: " << brand_ << std::endl;
}

const String& VM::getBrand() const
{
    return brand_;
}

void VM::setBrand(const String& brand)
{
    Input::validateName(std::string(brand.c_str()), "brand");
    brand_ = brand;
}

int VM::getYear() const
{
    return year_;
}

void VM::setYear(int year)
{
    Input::validateInt(year, Input::MIN_YEAR, Input::MAX_YEAR, "year");
    year_ = year;
}

const String& VM::getReleaseDate() const
{
    return releaseDate_;
}

void VM::setReleaseDate(const String& date)
{
    Input::validateDate(std::string(date.c_str()), "release date");
    releaseDate_ = date;
}

const char* VM::typeName() const
{
    return "VM";
}

void VM::read()
{
    const std::string brand = Input::readName("brand: ", "brand");
    setBrand(String(brand.c_str()));

    const int year = Input::readInt("year [1940..2100]: ", Input::MIN_YEAR, Input::MAX_YEAR, "year");
    setYear(year);

    const std::string date = Input::readDate("release date (DD.MM.YYYY): ", "release date");
    setReleaseDate(String(date.c_str()));
}

void VM::save(std::ostream& out) const
{
    out << brand_ << '\n'
        << year_ << '\n'
        << releaseDate_ << '\n';
}

void VM::load(std::istream& in)
{
    const std::string brand = Input::readFileLine(in, "brand");
    setBrand(String(brand.c_str()));

    const int year = Input::parseInt(Input::readFileLine(in, "year"), Input::MIN_YEAR, Input::MAX_YEAR, "year");
    setYear(year);

    const std::string date = Input::readFileLine(in, "release date");
    setReleaseDate(String(date.c_str()));
}

void VM::printSpecificCells() const
{
    dashes(5);                                      // у базового класса характеристик нет
}

void VM::printRow() const
{
    cell(typeName());
    cell(brand_);
    cell(year_);
    cell(releaseDate_);
    printSpecificCells();                           // виртуальный вызов: для каждого класса своя версия
    std::cout << '|' << std::endl;
}

void VM::printHeader()
{
    static const char* titles[COLUMNS] = {
        "Type", "Brand", "Year", "Date", "PSU, W", "Diagonal, in", "Battery, mAh", "RAM, GB", "Stylus"
    };

    print_separator();
    std::cout << "  # ";
    for (int i = 0; i < COLUMNS; i++)
        cell(titles[i]);
    std::cout << '|' << std::endl;
    print_separator();
}

void VM::printTable(VM* const* items, int count)
{
    printHeader();
    for (int i = 0; i < count; i++)
    {
        std::cout << std::right << std::setw(3) << i + 1 << ' ';
        items[i]->printRow();
    }
    print_separator();
}

int VM::getCreated()
{
    return created_;
}

int VM::getDestroyed()
{
    return destroyed_;
}

int VM::getAlive()
{
    return created_ - destroyed_;
}

// ---------- перегрузка вывода и ввода ----------
std::ostream& operator<<(std::ostream& out, const VM& vm)
{
    out << vm.typeName() << ": brand = " << vm.brand_ << ", year = " << vm.year_
        << ", release date = " << vm.releaseDate_;
    return out;
}

std::istream& operator>>(std::istream& in, VM& vm)
{
    // С консоли ввод идёт через собственные методы (с повтором при ошибке).
    if (&in == &std::cin)
    {
        vm.read();
        return in;
    }

    // Из другого потока читаем по строкам и проверяем через библиотеку Input.
    const std::string brand = Input::readFileLine(in, "brand");
    const int year = Input::parseInt(Input::readFileLine(in, "year"), Input::MIN_YEAR, Input::MAX_YEAR, "year");
    const std::string date = Input::readFileLine(in, "release date");

    vm.setBrand(String(brand.c_str()));
    vm.setYear(year);
    vm.setReleaseDate(String(date.c_str()));
    return in;
}

// ---------- перегрузка для текстовых файлов ----------
std::ofstream& operator<<(std::ofstream& out, const VM& vm)
{
    vm.save(out);                                   // виртуальный save запишет все поля
    return out;
}

std::ifstream& operator>>(std::ifstream& in, VM& vm)
{
    vm.load(in);                                    // виртуальный load прочитает все поля
    return in;
}

// ---------- бинарный формат ----------
void VM::writeBinary(std::ostream& out) const
{
    brand_.writeBinary(out);
    out.write(reinterpret_cast<const char*>(&year_), sizeof(year_));
    if (!out)
        throw ExceptionFile(ERR_FILE_WRITE, "cannot write VM fields", "", "write");
    releaseDate_.writeBinary(out);
}

void VM::readBinary(std::istream& in)
{
    String brand;
    brand.readBinary(in);

    int year = 0;
    in.read(reinterpret_cast<char*>(&year), sizeof(year));
    if (!in)
        throw ExceptionFile(ERR_FILE_READ, "cannot read VM fields", "", "read");

    String date;
    date.readBinary(in);

    setBrand(brand);
    setYear(year);
    setReleaseDate(date);
}
