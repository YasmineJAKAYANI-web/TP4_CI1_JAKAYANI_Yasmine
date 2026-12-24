#ifndef POSTETRAVAIL_H
#define POSTETRAVAIL_H

#include "Equipement.h"

class PosteTravail : public Equipement {
public:
    PosteTravail(const std::string& numeroSerie, const std::string& marque,
                 const std::string& modele, int annee, double prix,
                 const std::string& os, int ramGo,
                 const std::string& utilisateur = "Non affecte");

    void affecterUtilisateur(const std::string& nom);
    const std::string& getUtilisateur() const;

    double calculerCoutMaintenance() const override;
    std::string getCategorie() const override;
    void afficherInfos() const override;

private:
    std::string os;
    int ramGo;
    std::string utilisateur;
};

#endif
