#ifndef Festival_H
#define Festival_H

#include "Chaine.h"
#include "Film.h"

/////////////////////////////
// Gestion d'une Festival //
/////////////////////////////

// Longueur minimale exprimée en nombre de caractères significatifs que doit contenir un nom de Festival
#define LONGUEUR_MINIMALE_NOM_Festival 2

// Modalité de comparaison de Festival par nom (dans une optique de recherche unique, ou de tri croissant)
#define Festival_CMP_PAR_NOM 0

// Structure définissant les caractéristiques de toute entité de type festival
typedef struct
{
	TChaine     Nom;
	TTabFilms FilmsSpecifiques;
} TFestival;

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type festival
long Festival_NombreComparaisons();

// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type festival au sein d'un tableau
bool Festival_EstComparaisonUnicite(long modaliteComparaison);

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Festival_Initialiser(TFestival& entite);

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Festival_Detruire(TFestival& entite);

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type festival
bool Festival_Definir(TFestival& entite, const char* nom);

// Fonction de "clonage" des caractéristiques d'une entité au sein d'une autre
bool Festival_Copier(TFestival& entite, const TFestival& entiteSource);

// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée
int  Festival_Comparer(const TFestival& entite1, const TFestival& entite2, long modaliteComparaison);

// Fonction vérifiant si l'entité spécifiée si ses caractéristiques sont valides
bool Festival_EstValide(const TFestival& entite);

// Accesseur du nom de l'entité spécifiée de type festival
const char* Festival_Nom(const TFestival& entite);

//////////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type TFestival //
//////////////////////////////////////////////////////

// Structure regroupant les données qui permettent de gérer un tableau de festivals
typedef struct
{
	long       Nombre;
	TFestival* Elements;
	long       ModaliteTriActuel;
} TTabFestivals;

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités spécifié
void TabFestivals_Initialiser(TTabFestivals& tableau);

// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités spécifié
void TabFestivals_Detruire(TTabFestivals& tableau);

// Fonction de "clonage" d'un tableau au sein d'un autre
bool TabFestivals_Copier(TTabFestivals& tableau, const TTabFestivals& tableauSource);

// Fonction qui permet de supprimer tous les éléments du tableau d'entités spécifié
void TabFestivals_Vider(TTabFestivals& tableau);

// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités spécifié
bool TabFestivals_Ajouter(TTabFestivals& tableau, const TFestival& entiteAAjouter);

// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités spécifié
bool TabFestivals_Inserer(TTabFestivals& tableau, const TFestival& entiteAAjouter, long indiceInsertion);

// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités spécifié
bool TabFestivals_Supprimer(TTabFestivals& tableau, long indiceEntite);

// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabFestivals_Rechercher(const TTabFestivals& tableau, const TFestival& entiteRecherchee, long modaliteComparaison);

// Fonction qui permet de trier les éléments du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabFestivals_Trier(TTabFestivals& tableau, long modaliteComparaison);

// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités spécifié
long TabFestivals_Nombre(const TTabFestivals& tableau);

// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités spécifié
const TFestival& TabFestivals_Element(const TTabFestivals& tableau, long indiceEntite);

#endif//Festival_H
