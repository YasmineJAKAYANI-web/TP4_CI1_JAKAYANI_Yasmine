#include "ParcInformatique.h"

#include <algorithm>
#include <iostream>

namespace {
const char* const SEPARATEUR =
    "--------------------------------------------------------------------------------\n";
}

bool ParcInformatique::ajouterEquipement(std::unique_ptr<Equipement> equipement) {
    if (!equipement || rechercherParNumeroSerie(equipement->getNumeroSerie()))
        return false;
    equipements.push_back(std::move(equipement));
    return true;
}

Equipement* ParcInformatique::rechercherParId(int id) const {
    for (const auto& e : equipements)
        if (e->getId() == id) return e.get();
    return nullptr;
}

Equipement* ParcInformatique::rechercherParNumeroSerie(const std::string& sn) const {
    for (const auto& e : equipements)
        if (e->getNumeroSerie() == sn) return e.get();
    return nullptr;
}

bool ParcInformatique::supprimerEquipement(int id) {
    auto it = std::find_if(equipements.begin(), equipements.end(),
                           [id](const std::unique_ptr<Equipement>& e) { return e->getId() == id; });
    if (it == equipements.end()) return false;
    equipements.erase(it);
    return true;
}

void ParcInformatique::afficherInventaire() const {
    if (equipements.empty()) std::cout << "(parc vide)\n";
    for (const auto& e : equipements) {
        e->afficherInfos();
        std::cout << SEPARATEUR;
    }
}

void ParcInformatique::afficherParEtat(EtatEquipement etat) const {
    bool trouve = false;
    for (const auto& e : equipements) {
        if (e->getEtat() != etat) continue;
        e->afficherInfos();
        std::cout << SEPARATEUR;
        trouve = true;
    }
    if (!trouve) std::cout << "(aucun equipement dans cet etat)\n";
}

double ParcInformatique::calculerCoutTotalAcquisition() const {
    double total = 0.0;
    for (const auto& e : equipements) total += e->getPrixAchat();
    return total;
}

double ParcInformatique::calculerCoutTotalMaintenance() const {
    double total = 0.0;
    for (const auto& e : equipements) total += e->calculerCoutMaintenance();
    return total;
}
