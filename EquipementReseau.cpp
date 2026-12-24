#include "EquipementReseau.h"

#include <iostream>
#include <stdexcept>

EquipementReseau::EquipementReseau(const std::string& numeroSerie, const std::string& marque,
                                   const std::string& modele, int annee, double prix,
                                   int nbPorts, double debitGbps,
                                   const std::string& adresseIP)
    : Equipement(numeroSerie, marque, modele, annee, prix),
      nbPorts(nbPorts), debitGbps(debitGbps), adresseIP(adresseIP) {
    if (nbPorts <= 0)
        throw std::invalid_argument("Le nombre de ports doit etre strictement positif");
    if (!(debitGbps > 0))
        throw std::invalid_argument("Le debit doit etre strictement positif");
}

double EquipementReseau::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0.0;
    double cout = 0.07 * getPrixAchat();
    if (debitGbps >= 10.0) cout += 5.0 * nbPorts;
    return cout;
}

std::string EquipementReseau::getCategorie() const { return "Equipement reseau"; }

void EquipementReseau::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "Details: Ports=" << nbPorts << " | Debit=" << debitGbps
              << " Gbps | IP Admin=" << adresseIP << '\n';
}
