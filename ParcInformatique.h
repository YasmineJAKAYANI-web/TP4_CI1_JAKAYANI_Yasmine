#ifndef PARCINFORMATIQUE_H
#define PARCINFORMATIQUE_H

#include <memory>
#include <vector>

#include "Equipement.h"

// Possede les equipements (unique_ptr) : non copiable, liberation automatique.
class ParcInformatique {
public:
    // Retourne false si le pointeur est nul ou le numero de serie deja present.
    bool ajouterEquipement(std::unique_ptr<Equipement> equipement);
    // Pointeurs non proprietaires : ne jamais faire delete dessus.
    Equipement* rechercherParId(int id) const;
    Equipement* rechercherParNumeroSerie(const std::string& sn) const;
    bool supprimerEquipement(int id);

    void afficherInventaire() const;
    void afficherParEtat(EtatEquipement etat) const;
    double calculerCoutTotalAcquisition() const;
    double calculerCoutTotalMaintenance() const;

private:
    std::vector<std::unique_ptr<Equipement>> equipements;
};

#endif
