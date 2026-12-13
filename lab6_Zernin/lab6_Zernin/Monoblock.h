#pragma once
#include "StationaryVM.h"

// ======================= Уровень 3: моноблок =======================
class Monoblock : public StationaryVM {
private:
    double diagonal_;                               // диагональ экрана, дюймы

public:
    Monoblock();
    Monoblock(const String& brand, int year, int power, double diagonal);
    ~Monoblock();

    double getDiagonal() const;
    void setDiagonal(double diagonal);

    const char* typeName() const override;

    void read() override;
    void save(std::ostream& out) const override;
    void load(std::istream& in) override;
    void writeBinary(std::ostream& out) const override;
    void readBinary(std::istream& in) override;

    friend std::ostream& operator<<(std::ostream& out, const Monoblock& m);
    friend std::istream& operator>>(std::istream& in, Monoblock& m);

protected:
    void printSpecificCells() const override;
};

std::ofstream& operator<<(std::ofstream& out, const Monoblock& m);
std::ifstream& operator>>(std::ifstream& in, Monoblock& m);
