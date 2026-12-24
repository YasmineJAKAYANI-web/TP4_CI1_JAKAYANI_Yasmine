#ifndef SERVEUR_H
#define SERVEUR_H

#include "Equipement.h"

class Serveur : public Equipement {
public:
    Serveur(const std::string& numeroSerie, const std::string& marque,
            const std::string& modele, int annee, double prix,
            int nbCoeurs, double stockageTo, bool estVirtualise);

    double calculerCoutMaintenance() const override;
    std::string getCategorie() const override;
    void afficherInfos() const override;

private:
    int nbCoeurs;
    double stockageTo;
    bool estVirtualise;
};

#endif
