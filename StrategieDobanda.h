#pragma once

// interfata (Strategy Pattern)
class StrategieDobanda {
public:
    virtual ~StrategieDobanda() = default;
    virtual double calculeazaDobanda(double sold) const = 0;
};

// implementare concreta a strategiei
class DobandaFixa : public StrategieDobanda {
private:
    double rata;
public:
    DobandaFixa(double rata_dobanda) : rata(rata_dobanda) {}
    
    double calculeazaDobanda(double sold) const override {
        return sold * rata;
    }
};