#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>

#include "EquipementReseau.h"
#include "ParcInformatique.h"
#include "PosteTravail.h"
#include "Serveur.h"

namespace {

void titre(const std::string& texte) {
    std::cout << "\n=== " << texte << " ===\n";
}

void tenterEtat(Equipement& e, EtatEquipement etat) {
    try {
        e.changerEtat(etat);
        std::cout << "#" << e.getId() << " -> " << etatToString(etat) << '\n';
    } catch (const std::logic_error& ex) {
        std::cout << "Refuse (#" << e.getId() << ") : " << ex.what() << '\n';
    }
}

void testsUnitaires() {
    titre("PARTIE 2 : ETATS ET ENCAPSULATION");
    PosteTravail p("T-001", "HP", "ProBook", 2024, 8000, "Windows 11", 16);
    Serveur s8("T-002", "Dell", "R250", 2024, 20000, 8, 2.0, false);
    p.afficherInfos();
    s8.afficherInfos();
    tenterEtat(p, EtatEquipement::EN_MAINTENANCE);
    tenterEtat(p, EtatEquipement::HORS_SERVICE);
    tenterEtat(p, EtatEquipement::EN_SERVICE);

    titre("PARTIE 4 : CALCULS DE MAINTENANCE");
    Serveur s32("T-003", "Dell", "R750", 2024, 20000, 32, 8.0, true);
    EquipementReseau r1("T-004", "TP-Link", "SG1024", 2023, 2000, 24, 1.0, "10.0.0.2");
    std::cout << "Poste hors service   : " << p.calculerCoutMaintenance() << " DH (attendu 0.00)\n"
              << "Serveur 8 coeurs     : " << s8.calculerCoutMaintenance() << " DH (attendu 2000.00)\n"
              << "Serveur 32 coeurs    : " << s32.calculerCoutMaintenance() << " DH (attendu 2240.00)\n"
              << "Reseau 1 Gbps        : " << r1.calculerCoutMaintenance() << " DH (attendu 140.00)\n";

    titre("CAS LIMITES : DONNEES INVALIDES");
    try {
        PosteTravail x("T-005", "HP", "X", 2024, -5, "Linux", 8);
    } catch (const std::invalid_argument& ex) {
        std::cout << "Rejete : " << ex.what() << '\n';
    }
    try {
        Serveur x("", "HP", "X", 2024, 100, 8, 1.0, false);
    } catch (const std::invalid_argument& ex) {
        std::cout << "Rejete : " << ex.what() << '\n';
    }
    try {
        s8.setPrixAchat(0);
    } catch (const std::invalid_argument& ex) {
        std::cout << "Rejete : " << ex.what() << '\n';
    }
}

void testCycleDeVie() {
    titre("PARTIE 3 : CYCLE DE VIE");
    std::cout << "Avant le bloc : " << Equipement::getNbEquipementsActifs() << '\n';
    {
        Equipement::activerTrace(true);
        PosteTravail pile("V-001", "HP", "EliteBook", 2024, 9000, "Linux", 16);
        PosteTravail copie(pile);
        auto tas = std::make_unique<Serveur>("V-002", "HPE", "DL360", 2023, 30000, 16, 4.0, true);
        std::cout << "Original #" << pile.getId() << ", copie #" << copie.getId() << '\n'
                  << "Dans le bloc  : " << Equipement::getNbEquipementsActifs() << '\n';
    }
    Equipement::activerTrace(false);
    std::cout << "Apres le bloc : " << Equipement::getNbEquipementsActifs() << '\n';
}

void recapitulatif(const ParcInformatique& parc) {
    std::cout << "Nombre total d'equipements actifs en memoire : "
              << Equipement::getNbEquipementsActifs() << '\n'
              << "Cout total d'acquisition du parc : "
              << parc.calculerCoutTotalAcquisition() << " DH\n"
              << "Cout annuel global de maintenance : "
              << parc.calculerCoutTotalMaintenance() << " DH\n";
}

void scenarioComplet() {
    titre("PARTIE 6 : SCENARIO COMPLET");
    ParcInformatique parc;

    auto p1 = std::make_unique<PosteTravail>("DELL-2024-001", "Dell", "Latitude 5540", 2024,
                                             14000, "Ubuntu 24.04 LTS", 64);
    auto p2 = std::make_unique<PosteTravail>("LEN-2025-014", "Lenovo", "ThinkPad T14", 2025,
                                             11000, "Windows 11", 16);
    auto s1 = std::make_unique<Serveur>("HPE-SRV-104", "HPE", "ProLiant DL380", 2023,
                                        65000, 32, 8.0, true);
    auto s2 = std::make_unique<Serveur>("DELL-SRV-207", "Dell", "PowerEdge R450", 2022,
                                        48000, 16, 4.0, false);
    auto r1 = std::make_unique<EquipementReseau>("CSCO-SW-09", "Cisco", "Catalyst 9200", 2022,
                                                 22000, 48, 10.0, "192.168.10.1");
    auto r2 = std::make_unique<EquipementReseau>("UBNT-AP-31", "Ubiquiti", "U6 Pro", 2024,
                                                 1800, 1, 2.5, "192.168.10.20");

    const int idPoste = p1->getId();
    const int idServeur = s1->getId();
    const int idReseau = r1->getId();
    const int idASupprimer = p2->getId();

    parc.ajouterEquipement(std::move(p1));
    parc.ajouterEquipement(std::move(p2));
    parc.ajouterEquipement(std::move(s1));
    parc.ajouterEquipement(std::move(s2));
    parc.ajouterEquipement(std::move(r1));
    parc.ajouterEquipement(std::move(r2));

    const bool ajoute = parc.ajouterEquipement(std::make_unique<PosteTravail>(
        "DELL-2024-001", "Dell", "Doublon", 2024, 5000, "Linux", 8));
    std::cout << "Ajout d'un numero de serie existant : " << (ajoute ? "accepte" : "rejete") << '\n';

    // dynamic_cast : affecterUtilisateur n'existe que pour les postes.
    if (auto* poste = dynamic_cast<PosteTravail*>(parc.rechercherParId(idPoste))) {
        poste->affecterUtilisateur("M. Ben Abdellah");
        std::cout << "Utilisateur affecte au poste #" << idPoste << '\n';
    }
    if (Equipement* e = parc.rechercherParId(idServeur))
        tenterEtat(*e, EtatEquipement::EN_MAINTENANCE);
    if (Equipement* e = parc.rechercherParId(idReseau)) {
        tenterEtat(*e, EtatEquipement::HORS_SERVICE);
        std::cout << "Maintenance apres reforme : " << e->calculerCoutMaintenance() << " DH\n";
        tenterEtat(*e, EtatEquipement::EN_MAINTENANCE);
    }
    std::cout << "Recherche SN HPE-SRV-104 : "
              << (parc.rechercherParNumeroSerie("HPE-SRV-104") ? "trouve" : "introuvable") << '\n';

    titre("INVENTAIRE COMPLET DU PARC INFORMATIQUE");
    parc.afficherInventaire();
    titre("EQUIPEMENTS EN SERVICE");
    parc.afficherParEtat(EtatEquipement::EN_SERVICE);
    titre("RECAPITULATIF FINANCIER");
    recapitulatif(parc);

    titre("SUPPRESSION");
    std::cout << "Suppression #" << idASupprimer << " : "
              << (parc.supprimerEquipement(idASupprimer) ? "OK" : "introuvable") << '\n'
              << "Suppression #999 : "
              << (parc.supprimerEquipement(999) ? "OK" : "introuvable") << '\n';
    recapitulatif(parc);
}

}  // namespace

int main() {
    std::cout << std::fixed << std::setprecision(2);
    testsUnitaires();
    testCycleDeVie();
    scenarioComplet();
    std::cout << "\nEquipements restants en memoire : "
              << Equipement::getNbEquipementsActifs() << '\n';
    return 0;
}
