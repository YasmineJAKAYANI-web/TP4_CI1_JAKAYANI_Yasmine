#include "Serveur.h"

#include <iostream>
#include <stdexcept>

Serveur::Serveur(const std::string& numeroSerie, const std::string& marque,
                 const std::string& modele, int annee, double prix,
                 int nbCoeurs, double stockageTo, bool estVirtualise)
    : Equipement(numeroSerie, marque, modele, annee, prix),
      nbCoeurs(nbCoeurs), stockageTo(stockageTo), estVirtualise(estVirtualise) {
    if (nbCoeurs <= 0)
        throw std::invalid_argument("Le nombre de coeurs doit etre strictement positif");
    if (!(stockageTo > 0))
        throw std::invalid_argument("Le stockage doit etre strictement positif");
}

double Serveur::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) return 0.0;
    double cout = 0.10 * getPrixAchat();
    if (nbCoeurs > 16) cout += 15.0 * (nbCoeurs - 16);
    return cout;
}

std::string Serveur::getCategorie() const { return "Serveur"; }

void Serveur::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "Details: CPU=" << nbCoeurs << " coeurs | Stockage=" << stockageTo
              << " To | Virtualise=" << (estVirtualise ? "Oui" : "Non") << '\n';
}
