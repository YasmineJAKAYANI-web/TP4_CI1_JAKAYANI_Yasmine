#include "Equipement.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>

int Equipement::prochainId = 1;
int Equipement::nbEquipementsActifs = 0;
bool Equipement::trace = false;

std::string etatToString(EtatEquipement etat) {
    switch (etat) {
        case EtatEquipement::EN_SERVICE:     return "En service";
        case EtatEquipement::EN_MAINTENANCE: return "En maintenance";
        case EtatEquipement::HORS_SERVICE:   return "Hors service";
    }
    return "Inconnu";
}

// L'ordre de la liste suit l'ordre de declaration des attributs.
Equipement::Equipement(const std::string& numeroSerie, const std::string& marque,
                       const std::string& modele, int anneeAcquisition, double prixAchat)
    : id(0), numeroSerie(numeroSerie), marque(marque), modele(modele),
      anneeAcquisition(anneeAcquisition), prixAchat(prixAchat),
      etat(EtatEquipement::EN_SERVICE) {
    if (numeroSerie.empty())
        throw std::invalid_argument("Numero de serie vide");
    if (anneeAcquisition < 1990)
        throw std::invalid_argument("Annee d'acquisition anterieure a 1990");
    if (!(prixAchat > 0))
        throw std::invalid_argument("Le prix d'achat doit etre strictement positif");
    // Id et compteur mis a jour seulement apres validation.
    id = prochainId++;
    ++nbEquipementsActifs;
}

Equipement::Equipement(const Equipement& autre)
    : id(prochainId++), numeroSerie(autre.numeroSerie), marque(autre.marque),
      modele(autre.modele), anneeAcquisition(autre.anneeAcquisition),
      prixAchat(autre.prixAchat), etat(autre.etat) {
    ++nbEquipementsActifs;
}

Equipement::~Equipement() {
    --nbEquipementsActifs;
    if (trace)
        std::cout << "  [trace] destruction de l'equipement #" << id << '\n';
}

int Equipement::getId() const { return id; }
const std::string& Equipement::getNumeroSerie() const { return numeroSerie; }
const std::string& Equipement::getMarque() const { return marque; }
const std::string& Equipement::getModele() const { return modele; }
int Equipement::getAnneeAcquisition() const { return anneeAcquisition; }
double Equipement::getPrixAchat() const { return prixAchat; }
EtatEquipement Equipement::getEtat() const { return etat; }

void Equipement::setPrixAchat(double prix) {
    if (!(prix > 0))
        throw std::invalid_argument("Le prix d'achat doit etre strictement positif");
    prixAchat = prix;
}

void Equipement::changerEtat(EtatEquipement nouvelEtat) {
    if (etat == EtatEquipement::HORS_SERVICE)
        throw std::logic_error("Equipement reforme : changement d'etat interdit");
    etat = nouvelEtat;
}

void Equipement::afficherInfos() const {
    std::cout << std::fixed << std::setprecision(2)
              << "[ID #" << id << "] " << getCategorie() << " | SN: " << numeroSerie
              << " | " << marque << ' ' << modele << " (" << anneeAcquisition << ")\n"
              << "Etat: " << etatToString(etat) << " | Prix achat: " << prixAchat
              << " DH | Maintenance/an: " << calculerCoutMaintenance() << " DH\n";
}

int Equipement::getNbEquipementsActifs() { return nbEquipementsActifs; }
void Equipement::activerTrace(bool active) { trace = active; }
