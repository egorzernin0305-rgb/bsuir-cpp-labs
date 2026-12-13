#include "Laptop.h"
#include "TableUtils.h"
#include "Input.h"

namespace
{
    const int MIN_RAM = 1;
    const int MAX_RAM = 4096;
}

Laptop::Laptop() : PortableVM(), ram_(8)
{
    std::cout << "Laptop() created: RAM = " << ram_ << std::endl;
}

Laptop::Laptop(const String& brand, int year, int battery, int ram)
    : PortableVM(brand, year, battery), ram_(8)
{
    setRam(ram);
    std::cout << "Laptop(brand, year, battery, ram) created: RAM = " << ram_ << std::endl;
}

Laptop::~Laptop()
{
    std::cout << "~Laptop() destroyed" << std::endl;
}

int Laptop::getRam() const
{
    return ram_;
}

void Laptop::setRam(int ram)
{
    Input::validateInt(ram, MIN_RAM, MAX_RAM, "RAM");
    ram_ = ram;
}

const char* Laptop::typeName() const
{
    return "Laptop";
}

void Laptop::read()
{
    PortableVM::read();
    setRam(Input::readInt("RAM, GB [1..4096]: ", MIN_RAM, MAX_RAM, "RAM"));
}

void Laptop::save(std::ostream& out) const
{
    PortableVM::save(out);
    out << ram_ << '\n';
}

void Laptop::load(std::istream& in)
{
    PortableVM::load(in);
    setRam(Input::parseInt(Input::readFileLine(in, "RAM"), MIN_RAM, MAX_RAM, "RAM"));
}

void Laptop::printSpecificCells() const
{
    dashes(2);
    cell(getBattery());
    cell(ram_);
    dashes(1);
}

std::ostream& operator<<(std::ostream& out, const Laptop& l)
{
    out << static_cast<const PortableVM&>(l);
    out << ", RAM = " << l.ram_ << " GB";
    return out;
}

std::istream& operator>>(std::istream& in, Laptop& l)
{
    if (&in == &std::cin)
    {
        l.read();
        return in;
    }

    in >> static_cast<PortableVM&>(l);
    l.setRam(Input::parseInt(Input::readFileLine(in, "RAM"), MIN_RAM, MAX_RAM, "RAM"));
    return in;
}

void Laptop::writeBinary(std::ostream& out) const
{
    PortableVM::writeBinary(out);
    out.write(reinterpret_cast<const char*>(&ram_), sizeof(ram_));
    if (!out)
        throw ExceptionFile(ERR_FILE_WRITE, "cannot write RAM", "", "write");
}

void Laptop::readBinary(std::istream& in)
{
    PortableVM::readBinary(in);

    int ram = 0;
    in.read(reinterpret_cast<char*>(&ram), sizeof(ram));
    if (!in)
        throw ExceptionFile(ERR_FILE_READ, "cannot read RAM", "", "read");
    setRam(ram);
}

std::ofstream& operator<<(std::ofstream& out, const Laptop& l)
{
    l.save(out);
    return out;
}

std::ifstream& operator>>(std::ifstream& in, Laptop& l)
{
    l.load(in);
    return in;
}
