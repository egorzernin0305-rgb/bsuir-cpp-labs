#include "PortableVM.h"
#include "TableUtils.h"
#include "Input.h"

namespace
{
    const int MIN_BATTERY = 100;
    const int MAX_BATTERY = 100000;
}

PortableVM::PortableVM() : VM(), battery_(4000)
{
    std::cout << "PortableVM() created: battery = " << battery_ << std::endl;
}

PortableVM::PortableVM(const String& brand, int year, int battery) : VM(brand, year), battery_(4000)
{
    setBattery(battery);
    std::cout << "PortableVM(brand, year, battery) created: battery = " << battery_ << std::endl;
}

PortableVM::~PortableVM()
{
    std::cout << "~PortableVM() destroyed" << std::endl;
}

int PortableVM::getBattery() const
{
    return battery_;
}

void PortableVM::setBattery(int battery)
{
    Input::validateInt(battery, MIN_BATTERY, MAX_BATTERY, "battery");
    battery_ = battery;
}

const char* PortableVM::typeName() const
{
    return "PortableVM";
}

void PortableVM::read()
{
    VM::read();
    setBattery(Input::readInt("battery, mAh [100..100000]: ", MIN_BATTERY, MAX_BATTERY, "battery"));
}

void PortableVM::save(std::ostream& out) const
{
    VM::save(out);
    out << battery_ << '\n';
}

void PortableVM::load(std::istream& in)
{
    VM::load(in);
    setBattery(Input::parseInt(Input::readFileLine(in, "battery"), MIN_BATTERY, MAX_BATTERY, "battery"));
}

void PortableVM::printSpecificCells() const
{
    dashes(2);
    cell(battery_);
    dashes(2);
}

std::ostream& operator<<(std::ostream& out, const PortableVM& p)
{
    out << static_cast<const VM&>(p);
    out << ", battery = " << p.battery_ << " mAh";
    return out;
}

std::istream& operator>>(std::istream& in, PortableVM& p)
{
    if (&in == &std::cin)
    {
        p.read();
        return in;
    }

    in >> static_cast<VM&>(p);
    p.setBattery(Input::parseInt(Input::readFileLine(in, "battery"), MIN_BATTERY, MAX_BATTERY, "battery"));
    return in;
}

void PortableVM::writeBinary(std::ostream& out) const
{
    VM::writeBinary(out);
    out.write(reinterpret_cast<const char*>(&battery_), sizeof(battery_));
    if (!out)
        throw ExceptionFile(ERR_FILE_WRITE, "cannot write battery", "", "write");
}

void PortableVM::readBinary(std::istream& in)
{
    VM::readBinary(in);

    int battery = 0;
    in.read(reinterpret_cast<char*>(&battery), sizeof(battery));
    if (!in)
        throw ExceptionFile(ERR_FILE_READ, "cannot read battery", "", "read");
    setBattery(battery);
}

std::ofstream& operator<<(std::ofstream& out, const PortableVM& p)
{
    p.save(out);
    return out;
}

std::ifstream& operator>>(std::ifstream& in, PortableVM& p)
{
    p.load(in);
    return in;
}
