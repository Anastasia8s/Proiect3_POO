#pragma once
#include "ContBancar.h"
#include "StrategieDobanda.h"
#include <memory>

class ContEconomii : public ContBancar {
   private:
    std::shared_ptr<StrategieDobanda> strategie_dobanda; // folosim strategia 

   protected:
    void afisare() const override;

   public:
    // constructorul primeste acum un pointer catre strategie
    ContEconomii(const std::string& nume, const std::string& cont_iban, double sold_initial, std::shared_ptr<StrategieDobanda> strategie);

    void retragere(double suma) override;
    void adaugaDobanda();
    std::shared_ptr<ContBancar> clone() const override;
};