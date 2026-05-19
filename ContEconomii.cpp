#include "ContEconomii.h"
#include <iostream>
#include "ExceptiiBancare.h"

ContEconomii::ContEconomii(const std::string& nume, const std::string& cont_iban, double sold_initial, std::shared_ptr<StrategieDobanda> strategie)
    : ContBancar(nume, cont_iban, sold_initial), strategie_dobanda(strategie) {}

void ContEconomii::retragere(double suma) {
    if (suma <= 0)
        throw SumaInvalida<double>(suma);

    if (suma > sold)
        throw FonduriInsuficiente(iban);

    sold -= suma;
    std::cout << "s-au retras " << suma << "lei din contul " << iban << "\n"
              << "sold curent: " << sold << "\n\n";
}

std::shared_ptr<ContBancar> ContEconomii::clone() const {
    return std::make_shared<ContEconomii>(*this);
}

void ContEconomii::afisare() const {
    std::cout << "cont de economii:\n";
    ContBancar::afisare();
    std::cout << "tip dobanda: strategie atasata\n\n";
}

void ContEconomii::adaugaDobanda() {
    if (strategie_dobanda) {
        double profit = strategie_dobanda->calculeazaDobanda(sold);
        depunere(profit);  
    }
}