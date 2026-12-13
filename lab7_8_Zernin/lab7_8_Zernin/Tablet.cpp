#include "Tablet.h"
#include "TableUtils.h"
#include "Input.h"

Tablet::Tablet() : PortableVM(), stylus_(false)
{
    std::cout << "Tablet() created: stylus = " << (stylus_ ? "yes" : "no") << std::endl;
}

Tablet::Tablet(const String& brand, int year, int battery, bool stylus)
    : PortableVM(brand, year, battery), stylus_(false)
{
    setStylus(stylus);
    std::cout << "Tablet(brand, year, battery, stylus) created: stylus = " << (stylus_ ? "yes" : "no") << std::endl;
}

Tablet::~Tablet()
{
    std::cout << "~Tablet() destroyed" << std::endl;
}

bool Tablet::hasStylus() const
{
    return stylus_;
}

void Tablet::setStylus(bool stylus)
{
    stylus_ = stylus;
}

const char* Tablet::typeName() const
{
    return "Tablet";
}

void Tablet::read()
{
    PortableVM::read();
    setStylus(Input::readBool("stylus (1 - yes, 0 - no): ", "stylus"));
}

void Tablet::save(std::ostream& out) const
{
    PortableVM::save(out);
    out << (stylus_ ? 1 : 0) << '\n';
}

void Tablet::load(std::istream& in)
{
    PortableVM::load(in);
    const int stylus = Input::parseInt(Input::readFileLine(in, "stylus"), 0, 1, "stylus");
    setStylus(stylus == 1);
}

void Tablet::printSpecificCells() const
{
    dashes(2);
    cell(getBattery());
    dashes(1);
    cell(stylus_ ? "yes" : "no");
}

std::ostream& operator<<(std::ostream& out, const Tablet& t)
{
    out << static_cast<const PortableVM&>(t);
    out << ", stylus = " << (t.stylus_ ? "yes" : "no");
    return out;
}

std::istream& operator>>(std::istream& in, Tablet& t)
{
    if (&in == &std::cin)
    {
        t.read();
        return in;
    }

    in >> static_cast<PortableVM&>(t);
    const int stylus = Input::parseInt(Input::readFileLine(in, "stylus"), 0, 1, "stylus");
    t.setStylus(stylus == 1);
    return in;
}

void Tablet::writeBinary(std::ostream& out) const
{
    PortableVM::writeBinary(out);
    const int stylus = stylus_ ? 1 : 0;
    out.write(reinterpret_cast<const char*>(&stylus), sizeof(stylus));
    if (!out)
        throw ExceptionFile(ERR_FILE_WRITE, "cannot write stylus", "", "write");
}

void Tablet::readBinary(std::istream& in)
{
    PortableVM::readBinary(in);

    int stylus = 0;
    in.read(reinterpret_cast<char*>(&stylus), sizeof(stylus));
    if (!in)
        throw ExceptionFile(ERR_FILE_READ, "cannot read stylus", "", "read");
    Input::validateInt(stylus, 0, 1, "stylus");
    setStylus(stylus == 1);
}

std::ofstream& operator<<(std::ofstream& out, const Tablet& t)
{
    t.save(out);
    return out;
}

std::ifstream& operator>>(std::ifstream& in, Tablet& t)
{
    t.load(in);
    return in;
}
