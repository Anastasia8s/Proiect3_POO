#include "ContCurent.h"
#include "ExceptiiBancare.h"
#include <iostream>

ContCurent::ContCurent(const std::string& nume, const std::string& cont_iban, double sold_initial)
    : ContBancar(nume, cont_iban, sold_initial) {}  

void ContCurent::retragere(double suma) {
    if (suma <= 0)
        throw SumaInvalida<double>(suma); // folosim template ul aici

    if (suma > sold) 
        throw FonduriInsuficiente(iban);

    sold -= suma;
    std::cout << "s-au retras " << suma << "lei din contul " << iban << "\n"
              << "sold curent: " << sold << "\n\n";
}

std::shared_ptr<ContBancar> ContCurent::clone() const {
    return std::make_shared<ContCurent>(*this);
}

void ContCurent::afisare() const {
    std::cout << "cont curent \n";
    ContBancar::afisare();
}