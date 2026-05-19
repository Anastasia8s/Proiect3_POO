#pragma once
#include <memory>
#include <string>
#include "ContBancar.h"
#include "ContCurent.h"
#include "ContEconomii.h"
#include "ContCredit.h"
#include "StrategieDobanda.h"

// Factory Method Pattern
class FabricaConturi {
public:
    static std::shared_ptr<ContBancar> creeazaContCurent(const std::string& nume, const std::string& iban, double sold) {
        return std::make_shared<ContCurent>(nume, iban, sold);
    }

    static std::shared_ptr<ContBancar> creeazaContEconomii(const std::string& nume, const std::string& iban, double sold, double rata) {
        //  strategia de dobanda
        auto strategie = std::make_shared<DobandaFixa>(rata);
        return std::make_shared<ContEconomii>(nume, iban, sold, strategie);
    }

    static std::shared_ptr<ContBancar> creeazaContCredit(const std::string& nume, const std::string& iban, double sold, double limita) {
        return std::make_shared<ContCredit>(nume, iban, sold, limita);
    }
};