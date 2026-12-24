# Rapport TP4 : Gestion d'un parc informatique (C++17)

Nom : JAKAYANI Yasmine  Groupe : 1

## Partie 1 : Analyse et modélisation

### 1.1 C modulaire vs C++ orienté objet

**a)** En C, on utiliserait une `struct Equipement` avec les champs communs, un champ `type` et une `union` des données propres à chaque catégorie. Rien n'empêche de lire `u.serveur.nbCoeurs` alors que `type` vaut `POSTE` : le résultat est faux, sans erreur de compilation. Les chaînes (`char[]` ou `malloc`) exposent aux débordements et aux fuites. Chaque fonction doit tester `type`, ce qui nuit à la lisibilité. Avec des structures distinctes, on évite l'union mais on duplique les champs communs et les fonctions.

**b)** Le calcul serait une fonction avec un `switch (e->type)`. Ajouter un onduleur oblige à modifier l'énumération, l'union, ce `switch` et tous les autres (affichage, saisie, libération). Un cas oublié n'est pas forcément signalé.

**c)** Dans une `struct` C, n'importe quel code peut écrire `e.etat = EN_SERVICE;`. En C++, `etat` est privé et ne change que par `changerEtat`, qui vérifie la règle. La règle est donc garantie à un seul endroit. (Un type opaque en C le permettrait aussi, mais par convention d'organisation et au prix d'allocations manuelles.)

### 1.2 Classes et responsabilités

| Classe | Rôle | Attributs | Méthodes principales |
|---|---|---|---|
| Equipement (abstraite) | Données et règles communes | id, numeroSerie, marque, modele, anneeAcquisition, prixAchat, etat | changerEtat, afficherInfos, calculerCoutMaintenance, getCategorie |
| PosteTravail | Poste d'un collaborateur | os, ramGo, utilisateur | affecterUtilisateur, maintenance, affichage |
| Serveur | Machine d'hébergement | nbCoeurs, stockageTo, estVirtualise | maintenance, affichage |
| EquipementReseau | Interconnexion | nbPorts, debitGbps, adresseIP | maintenance, affichage |
| ParcInformatique | Gestion de la collection | vecteur d'équipements | ajouter, rechercher, supprimer, afficher, totaux |

### 1.3 Schéma

```
                  +--------------------------------------+
                  |      <<abstraite>> Equipement        |
                  |--------------------------------------|
                  | - id, numeroSerie, marque, modele    |
                  | - anneeAcquisition, prixAchat, etat  |
                  | - prochainId, nbEquipementsActifs    |  (statiques)
                  |--------------------------------------|
                  | + changerEtat()                      |
                  | + calculerCoutMaintenance() = 0      |
                  | + getCategorie() = 0                 |
                  | + afficherInfos() virtual            |
                  +------------------^-------------------+
                                     |  heritage public
          +--------------------------+---------------------------+
          |                          |                           |
 +------------------+      +-------------------+      +----------------------+
 |   PosteTravail   |      |      Serveur      |      |   EquipementReseau   |
 | - os             |      | - nbCoeurs        |      | - nbPorts            |
 | - ramGo          |      | - stockageTo      |      | - debitGbps          |
 | - utilisateur    |      | - estVirtualise   |      | - adresseIP          |
 +------------------+      +-------------------+      +----------------------+

 ParcInformatique  <>------ 0..* Equipement
 (composition : vector<unique_ptr<Equipement>>, le parc possede les objets)
```

## Partie 2 : Encapsulation

**Getters.** Tous sont `const` : ils ne modifient pas l'objet et doivent rester appelables sur un objet ou une référence constante.

**Choix des mutateurs.** `setPrixAchat` valide le montant. Il n'y a volontairement pas de setter public pour `numeroSerie` : c'est l'identité du matériel, et le modifier après l'ajout permettrait de créer un doublon dans le parc. La chaîne vide est refusée par le constructeur.

**Équipement réformé.** `changerEtat` lève `std::logic_error` pour toute demande sur un équipement `HORS_SERVICE`.

**2.3 Pourquoi pas de `setId` ?** L'invariant est : chaque objet a un identifiant unique qui ne change jamais. Un setter public permettrait de créer deux équipements avec le même id, et la recherche ou la suppression deviendraient ambiguës.

## Partie 3 : Cycle de vie

**3.4** La liste d'initialisation construit directement l'attribut. Une affectation dans le corps intervient après que l'attribut a déjà été construit par défaut, ce qui fait deux opérations pour les objets comme `std::string`. La liste est obligatoire, par exemple, pour un attribut `const` et pour un attribut référence (sauf initialiseur par défaut dans la classe), ainsi que pour une classe mère ou un membre sans constructeur par défaut.

**Choix.** La copie reçoit un nouvel id. L'opérateur d'affectation est supprimé pour ne pas écraser l'identité d'un objet. Le compteur n'est incrémenté qu'après validation, car le destructeur d'un objet dont le constructeur a échoué n'est pas appelé.

## Partie 4 : Héritage

**4.4** `protected` rend un membre accessible à la classe et à ses dérivées, mais pas au code extérieur. Des attributs `protected` permettraient à chaque classe dérivée de les modifier sans contrôle (par exemple remettre `etat` à `EN_SERVICE`) et la lieraient à la représentation interne de la mère. Avec des attributs `private` et des accesseurs, les invariants restent protégés.

## Partie 5 : Polymorphisme

**5.2** Détruire un `Serveur` via un `Equipement*` sans destructeur virtuel est un **comportement indéfini**. En pratique, seul `~Equipement` risque d'être exécuté et les membres propres au serveur de ne pas être détruits (fuite possible), mais le standard ne garantit rien.

**5.4** Aucune modification de `ParcInformatique` : il ne manipule que l'interface `Equipement`. Il suffit de créer `ImprimanteReseau.h/.cpp` héritant de `Equipement`, de redéfinir les trois méthodes virtuelles, d'ajouter le fichier à la compilation et de créer les objets (dans `main`). C'est le principe ouvert/fermé.

## Partie 6 : Complexité et synthèse

### 6.2

**a)** Avec `std::vector`, dans le pire cas :

| Opération | Complexité | Raison |
|---|---|---|
| ajouterEquipement | O(n) | recherche du doublon (l'insertion seule est en O(1) amorti, O(n) en cas de réallocation) |
| rechercherParId | O(n) | parcours linéaire |
| supprimerEquipement | O(n) | recherche puis décalage des éléments |
| calculerCoutTotalMaintenance | Θ(n) | tous les éléments sont visités |

La complexité est exprimée en nombre d'équipements, les numéros de série étant supposés de longueur bornée.

**b)** `std::unordered_map<int, std::unique_ptr<Equipement>>` : recherche en O(1) en moyenne (O(n) dans le pire cas). Un `std::unordered_set` des numéros de série accélérerait aussi la détection des doublons. `std::map` offrirait O(log n) garanti, avec un parcours trié. Comme les ids sont croissants et ajoutés en fin de vecteur, une recherche dichotomique en O(log n) serait aussi possible.

**c)** Un appel virtuel ajoute un coût constant (indirection par la vtable, mécanisme courant des compilateurs). La complexité du parcours décrit le nombre d'appels, qui croît avec n. Le total reste O(n) : la virtualité change la constante, pas l'ordre de grandeur.

### 6.3 Synthèse

| Critère | C modulaire | C++ orienté objet |
|---|---|---|
| Sécurité des données | Champs modifiables partout sauf type opaque | Attributs privés, règles vérifiées dans la classe |
| Lisibilité | `switch` sur le type répétés | Chaque classe regroupe ses données et traitements |
| Mémoire | `malloc`/`free` manuels | `unique_ptr` et destructeurs (RAII) |
| Évolution | Modification de plusieurs fonctions | Ajout d'une classe, gestionnaire inchangé |

La POO apporte surtout ici la garantie locale des règles métier et l'extensibilité. Elle a un coût modeste : davantage de fichiers et une indirection à chaque appel virtuel.

## Remarques sur l'énoncé

- L'exemple de sortie (§8.2) ne respecte pas les formules de la section 5 : un poste à 14 000 avec 64 Go donne 700 + 25 = **725**, et non 950. Le programme suit la section 5.
- Les majorations données en € sont affichées en DH, comme dans l'exemple de sortie, sans conversion.
- Le projet livré est la version finale : `Equipement` y est abstraite (partie 5), les tests des parties 2 et 3 utilisent donc des classes dérivées.

## Compilation

`make` puis `./gestion_parc`. Les traces d'exécution sont dans `traces_execution.txt`.
