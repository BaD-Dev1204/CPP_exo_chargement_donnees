#ifndef __INCLUDE_ENTITE_H
#define __INCLUDE_ENTITE_H

#include "Chaine.h"
#include "Commune.h"

/////////////////////////////////////////
// Gestion d'une entité de type Entite //
/////////////////////////////////////////

#define ENTITE_CMP_NOMENTITE 0

// Structure définissant les caractéristiques de toute entité de type Entite
typedef struct
{
	TChaine NomEntite;
	TTabCommunes Communes;
} TEntite;

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type Entite
long Entite_NombreComparaisons();

// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type Entite au sein d'un tableau
bool Entite_EstComparaisonUnicite(long modaliteComparaison);

// Constructeur qui permet d'initialiser les données de l'entité spécifiée de type Entite
void Entite_Initialiser(TEntite& entite);

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée de type Entite
void Entite_Detruire(TEntite& entite);

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type Entite
bool Entite_Definir(TEntite& entite, const char* nomEntite);

// Fonction de "clonage" des caractéristiques d'une entité de type Entite au sein d'une autre de même type
bool Entite_Copier(TEntite& entite, const TEntite& entiteSource);

// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée de type Entite
int Entite_Comparer(const TEntite& entite1, const TEntite& entite2, long modaliteComparaison);

// Fonction vérifiant pour l'entité spécifiée de type Entite si ses caractéristiques sont valides
bool Entite_EstValide(const TEntite& entite);

// Accesseur de NomEntite de l'entité spécifiée de type Entite
const char* Entite_NomEntite(const TEntite& entite);


///////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type Entite //
///////////////////////////////////////////////////

// Structure regroupant les données qui permettent de gérer un tableau d'entités de type Entite
typedef struct
{
	long Nombre;
	TEntite* Elements;
	long ModaliteTriActuel;
} TTabEntites;

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités de type Entite spécifié
void TabEntites_Initialiser(TTabEntites& tableau);

// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités de type Entite spécifié
void TabEntites_Detruire(TTabEntites& tableau);

// Fonction de "clonage" d'un tableau d'entités de type Entite au sein d'un autre
bool TabEntites_Copier(TTabEntites& tableau, const TTabEntites& tableauSource);

// Fonction qui permet de supprimer tous les éléments du tableau d'entités de type Entite spécifié
void TabEntites_Vider(TTabEntites& tableau);

// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités de type Entite spécifié
bool TabEntites_Ajouter(TTabEntites& tableau, const TEntite& entiteAAjouter);

// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités de type Entite spécifié
bool TabEntites_Inserer(TTabEntites& tableau, const TEntite& entiteAAjouter, long indiceInsertion);

// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités de type Entite spécifié
bool TabEntites_Supprimer(TTabEntites& tableau, long indiceEntite);

// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités de type Entite spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabEntites_Rechercher(const TTabEntites& tableau, const TEntite& entiteRecherchee, long modaliteComparaison);

// Fonction qui permet de trier les éléments du tableau d'entités de type Entite spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabEntites_Trier(TTabEntites& tableau, long modaliteComparaison);

// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités de type Entite spécifié
long TabEntites_Nombre(const TTabEntites& tableau);

// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités de type Entite spécifié
const TEntite& TabEntites_Element(const TTabEntites& tableau, long indiceEntite);

#endif//__INCLUDE_ENTITE_H
