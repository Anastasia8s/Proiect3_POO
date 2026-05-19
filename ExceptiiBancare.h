#pragma once
#include <exception>
#include <string>
#include <iostream>

// clasa de baza pentru toate erorile bancii noastre
class ExceptieBancara : public std::exception {
   protected:
    std::string mesaj;

   public:
    ExceptieBancara(const std::string& m) : mesaj(m) {}

    // functia what() este cea care returneaza textul erorii
    virtual const char* what() const noexcept override {
        return mesaj.c_str();
    }
};

class FonduriInsuficiente : public ExceptieBancara {
   public:
    FonduriInsuficiente(const std::string& iban)
        : ExceptieBancara("eroare: fonduri insuficiente in contul " + iban) {}
};

// TEMPLATE CLASS (clasa trs in template)
template <typename T>
class SumaInvalida : public ExceptieBancara {
   private:
    T suma_introdusa; // atribut de tip T

   public:
    SumaInvalida(T suma) 
        : ExceptieBancara("eroare: suma introdusa trebuie sa fie pozitiva"), suma_introdusa(suma) {}

    // functie membru care depinde de T
    T getSuma() const {
        return suma_introdusa;
    }

    // functie normala template declarata ca friend
    template <typename U>
    friend std::ostream& operator<<(std::ostream& os, const SumaInvalida<U>& ex);
};

// functia libera template
template <typename U>
std::ostream& operator<<(std::ostream& os, const SumaInvalida<U>& ex) {
    os << ex.what() << " [valoare respinsa: " << ex.suma_introdusa << "]";
    return os;
}

class LimitaCreditDepasita : public ExceptieBancara {
   public:
    LimitaCreditDepasita(const std::string& iban)
        : ExceptieBancara("eroare: limita de credit a fost depasita pentru contul " + iban) {}
};