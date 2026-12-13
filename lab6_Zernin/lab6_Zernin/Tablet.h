#pragma once
#include "PortableVM.h"

// ======================= Уровень 3: планшет =======================
class Tablet : public PortableVM {
private:
    bool stylus_;                                   // есть ли стилус

public:
    Tablet();
    Tablet(const String& brand, int year, int battery, bool stylus);
    ~Tablet();

    bool hasStylus() const;
    void setStylus(bool stylus);

    const char* typeName() const override;

    void read() override;
    void save(std::ostream& out) const override;
    void load(std::istream& in) override;
    void writeBinary(std::ostream& out) const override;
    void readBinary(std::istream& in) override;

    friend std::ostream& operator<<(std::ostream& out, const Tablet& t);
    friend std::istream& operator>>(std::istream& in, Tablet& t);

protected:
    void printSpecificCells() const override;
};

std::ofstream& operator<<(std::ofstream& out, const Tablet& t);
std::ifstream& operator>>(std::ifstream& in, Tablet& t);
