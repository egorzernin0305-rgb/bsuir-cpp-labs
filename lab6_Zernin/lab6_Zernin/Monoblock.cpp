#include "Monoblock.h"
#include "TableUtils.h"
#include "Input.h"

namespace
{
    const double MIN_DIAGONAL = 5.0;
    const double MAX_DIAGONAL = 100.0;
}

Monoblock::Monoblock() : StationaryVM(), diagonal_(24.0)
{
    std::cout << "Monoblock() created: diagonal = " << diagonal_ << std::endl;
}

Monoblock::Monoblock(const String& brand, int year, int power, double diagonal)
    : StationaryVM(brand, year, power), diagonal_(24.0)
{
    setDiagonal(diagonal);
    std::cout << "Monoblock(brand, year, power, diagonal) created: diagonal = " << diagonal_ << std::endl;
}

Monoblock::~Monoblock()
{
    std::cout << "~Monoblock() destroyed" << std::endl;
}

double Monoblock::getDiagonal() const
{
    return diagonal_;
}

void Monoblock::setDiagonal(double diagonal)
{
    Input::validateDouble(diagonal, MIN_DIAGONAL, MAX_DIAGONAL, "diagonal");
    diagonal_ = diagonal;
}

const char* Monoblock::typeName() const
{
    return "Monoblock";
}

void Monoblock::read()
{
    StationaryVM::read();
    setDiagonal(Input::readDouble("diagonal, in [5..100]: ", MIN_DIAGONAL, MAX_DIAGONAL, "diagonal"));
}

void Monoblock::save(std::ostream& out) const
{
    StationaryVM::save(out);
    out << diagonal_ << '\n';
}

void Monoblock::load(std::istream& in)
{
    StationaryVM::load(in);
    setDiagonal(Input::parseDouble(Input::readFileLine(in, "diagonal"), MIN_DIAGONAL, MAX_DIAGONAL, "diagonal"));
}

void Monoblock::printSpecificCells() const
{
    cell(getPower());
    cell(diagonal_);
    dashes(3);
}

std::ostream& operator<<(std::ostream& out, const Monoblock& m)
{
    out << static_cast<const StationaryVM&>(m);
    out << ", diagonal = " << m.diagonal_ << " in";
    return out;
}

std::istream& operator>>(std::istream& in, Monoblock& m)
{
    if (&in == &std::cin)
    {
        m.read();
        return in;
    }

    in >> static_cast<StationaryVM&>(m);
    m.setDiagonal(Input::parseDouble(Input::readFileLine(in, "diagonal"), MIN_DIAGONAL, MAX_DIAGONAL, "diagonal"));
    return in;
}

void Monoblock::writeBinary(std::ostream& out) const
{
    StationaryVM::writeBinary(out);
    out.write(reinterpret_cast<const char*>(&diagonal_), sizeof(diagonal_));
    if (!out)
        throw ExceptionFile(ERR_FILE_WRITE, "cannot write diagonal", "", "write");
}

void Monoblock::readBinary(std::istream& in)
{
    StationaryVM::readBinary(in);

    double diagonal = 0.0;
    in.read(reinterpret_cast<char*>(&diagonal), sizeof(diagonal));
    if (!in)
        throw ExceptionFile(ERR_FILE_READ, "cannot read diagonal", "", "read");
    setDiagonal(diagonal);
}

std::ofstream& operator<<(std::ofstream& out, const Monoblock& m)
{
    m.save(out);
    return out;
}

std::ifstream& operator>>(std::ifstream& in, Monoblock& m)
{
    m.load(in);
    return in;
}
