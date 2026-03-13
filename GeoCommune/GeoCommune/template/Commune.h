#ifndef __INCLUDE_COMMUNE_H
#define __INCLUDE_COMMUNE_H

#include "Chaine.h"
#include "Zone.h"

//////////////////////////////////////////
// Gestion d'une entité de type Commune //
//////////////////////////////////////////

#define COMMUNE_CMP_NOMCOMMUNE 0

// Structure définissant les caractéristiques de toute entité de type Commune
typedef struct
{
	TChaine NomCommune;
	TTabZones Zones;
} TCommune;

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type Commune
long Commune_NombreComparaisons();

// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type Commune au sein d'un tableau
bool Commune_EstComparaisonUnicite(long modaliteComparaison);

// Constructeur qui permet d'initialiser les données de l'entité spécifiée de type Commune
void Commune_Initialiser(TCommune& entite);

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée de type Commune
void Commune_Detruire(TCommune& entite);

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type Commune
bool Commune_Definir(TCommune& entite, const char* nomCommune);

// Fonction de "clonage" des caractéristiques d'une entité de type Commune au sein d'une autre de même type
bool Commune_Copier(TCommune& entite, const TCommune& entiteSource);

// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée de type Commune
int Commune_Comparer(const TCommune& entite1, const TCommune& entite2, long modaliteComparaison);

// Fonction vérifiant pour l'entité spécifiée de type Commune si ses caractéristiques sont valides
bool Commune_EstValide(const TCommune& entite);

// Accesseur de NomCommune de l'entité spécifiée de type Commune
const char* Commune_NomCommune(const TCommune& entite);


////////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type Commune //
////////////////////////////////////////////////////

// Structure regroupant les données qui permettent de gérer un tableau d'entités de type Commune
typedef struct
{
	long Nombre;
	TCommune* Elements;
	long ModaliteTriActuel;
} TTabCommunes;

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités de type Commune spécifié
void TabCommunes_Initialiser(TTabCommunes& tableau);

// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités de type Commune spécifié
void TabCommunes_Detruire(TTabCommunes& tableau);

// Fonction de "clonage" d'un tableau d'entités de type Commune au sein d'un autre
bool TabCommunes_Copier(TTabCommunes& tableau, const TTabCommunes& tableauSource);

// Fonction qui permet de supprimer tous les éléments du tableau d'entités de type Commune spécifié
void TabCommunes_Vider(TTabCommunes& tableau);

// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités de type Commune spécifié
bool TabCommunes_Ajouter(TTabCommunes& tableau, const TCommune& entiteAAjouter);

// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités de type Commune spécifié
bool TabCommunes_Inserer(TTabCommunes& tableau, const TCommune& entiteAAjouter, long indiceInsertion);

// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités de type Commune spécifié
bool TabCommunes_Supprimer(TTabCommunes& tableau, long indiceEntite);

// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités de type Commune spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabCommunes_Rechercher(const TTabCommunes& tableau, const TCommune& entiteRecherchee, long modaliteComparaison);

// Fonction qui permet de trier les éléments du tableau d'entités de type Commune spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabCommunes_Trier(TTabCommunes& tableau, long modaliteComparaison);

// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités de type Commune spécifié
long TabCommunes_Nombre(const TTabCommunes& tableau);

// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités de type Commune spécifié
const TCommune& TabCommunes_Element(const TTabCommunes& tableau, long indiceEntite);

#endif//__INCLUDE_COMMUNE_H
