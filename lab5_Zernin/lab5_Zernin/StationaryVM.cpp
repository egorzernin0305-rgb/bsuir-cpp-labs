#include "StationaryVM.h"
#include "TableUtils.h"
#include "Input.h"

namespace
{
    const int MIN_POWER = 1;
    const int MAX_POWER = 5000;
}

StationaryVM::StationaryVM() : VM(), power_(300)
{
    std::cout << "StationaryVM() created: power = " << power_ << std::endl;
}

StationaryVM::StationaryVM(const String& brand, int year, int power) : VM(brand, year), power_(300)
{
    setPower(power);
    std::cout << "StationaryVM(brand, year, power) created: power = " << power_ << std::endl;
}

StationaryVM::~StationaryVM()
{
    std::cout << "~StationaryVM() destroyed" << std::endl;
}

int StationaryVM::getPower() const
{
    return power_;
}

void StationaryVM::setPower(int power)
{
    Input::validateInt(power, MIN_POWER, MAX_POWER, "power");
    power_ = power;
}

const char* StationaryVM::typeName() const
{
    return "StationaryVM";
}

void StationaryVM::read()
{
    VM::read();
    setPower(Input::readInt("power supply, W [1..5000]: ", MIN_POWER, MAX_POWER, "power"));
}

void StationaryVM::save(std::ostream& out) const
{
    VM::save(out);
    out << power_ << '\n';
}

void StationaryVM::load(std::istream& in)
{
    VM::load(in);
    setPower(Input::parseInt(Input::readFileLine(in, "power"), MIN_POWER, MAX_POWER, "power"));
}

void StationaryVM::printSpecificCells() const
{
    cell(power_);
    dashes(4);
}

std::ostream& operator<<(std::ostream& out, const StationaryVM& s)
{
    out << static_cast<const VM&>(s);               // сначала часть родителя
    out << ", PSU = " << s.power_ << " W";
    return out;
}

std::istream& operator>>(std::istream& in, StationaryVM& s)
{
    if (&in == &std::cin)
    {
        s.read();                                   // собственные методы ввода
        return in;
    }

    in >> static_cast<VM&>(s);                      // сначала строки родителя
    s.setPower(Input::parseInt(Input::readFileLine(in, "power"), MIN_POWER, MAX_POWER, "power"));
    return in;
}
