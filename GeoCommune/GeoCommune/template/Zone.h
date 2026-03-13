#ifndef __INCLUDE_ZONE_H
#define __INCLUDE_ZONE_H

#include "Chaine.h"
#include "Releve.h"

///////////////////////////////////////
// Gestion d'une entité de type Zone //
///////////////////////////////////////

#define ZONE_CMP_NOMZONE 0

// Structure définissant les caractéristiques de toute entité de type Zone
typedef struct
{
	TChaine NomZone;
	TTabReleves Releves;
} TZone;

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type Zone
long Zone_NombreComparaisons();

// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type Zone au sein d'un tableau
bool Zone_EstComparaisonUnicite(long modaliteComparaison);

// Constructeur qui permet d'initialiser les données de l'entité spécifiée de type Zone
void Zone_Initialiser(TZone& entite);

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée de type Zone
void Zone_Detruire(TZone& entite);

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type Zone
bool Zone_Definir(TZone& entite, const char* nomZone);

// Fonction de "clonage" des caractéristiques d'une entité de type Zone au sein d'une autre de même type
bool Zone_Copier(TZone& entite, const TZone& entiteSource);

// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée de type Zone
int Zone_Comparer(const TZone& entite1, const TZone& entite2, long modaliteComparaison);

// Fonction vérifiant pour l'entité spécifiée de type Zone si ses caractéristiques sont valides
bool Zone_EstValide(const TZone& entite);

// Accesseur de NomZone de l'entité spécifiée de type Zone
const char* Zone_NomZone(const TZone& entite);


/////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type Zone //
/////////////////////////////////////////////////

// Structure regroupant les données qui permettent de gérer un tableau d'entités de type Zone
typedef struct
{
	long Nombre;
	TZone* Elements;
	long ModaliteTriActuel;
} TTabZones;

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités de type Zone spécifié
void TabZones_Initialiser(TTabZones& tableau);

// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités de type Zone spécifié
void TabZones_Detruire(TTabZones& tableau);

// Fonction de "clonage" d'un tableau d'entités de type Zone au sein d'un autre
bool TabZones_Copier(TTabZones& tableau, const TTabZones& tableauSource);

// Fonction qui permet de supprimer tous les éléments du tableau d'entités de type Zone spécifié
void TabZones_Vider(TTabZones& tableau);

// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités de type Zone spécifié
bool TabZones_Ajouter(TTabZones& tableau, const TZone& entiteAAjouter);

// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités de type Zone spécifié
bool TabZones_Inserer(TTabZones& tableau, const TZone& entiteAAjouter, long indiceInsertion);

// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités de type Zone spécifié
bool TabZones_Supprimer(TTabZones& tableau, long indiceEntite);

// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités de type Zone spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabZones_Rechercher(const TTabZones& tableau, const TZone& entiteRecherchee, long modaliteComparaison);

// Fonction qui permet de trier les éléments du tableau d'entités de type Zone spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabZones_Trier(TTabZones& tableau, long modaliteComparaison);

// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités de type Zone spécifié
long TabZones_Nombre(const TTabZones& tableau);

// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités de type Zone spécifié
const TZone& TabZones_Element(const TTabZones& tableau, long indiceEntite);

#endif//__INCLUDE_ZONE_H
