#ifndef Genre_H
#define Genre_H

#include "Chaine.h"
#include "Film.h"

/////////////////////////////
// Gestion d'une Genre //
/////////////////////////////

// Longueur minimale exprimée en nombre de caractères significatifs que doit contenir un nom de Genre
#define LONGUEUR_MINIMALE_NOM_Genre 2

// Modalité de comparaison de Genre par nom (dans une optique de recherche unique, ou de tri croissant)
#define Genre_CMP_PAR_NOM 0


// Structure définissant les caractéristiques de toute entité de type créature
typedef struct
{
	TChaine     Nom;
	TTabFilms FilmsSpecifiques;

} TGenre;

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type créature
long Genre_NombreComparaisons();

// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type créature au sein d'un tableau
bool Genre_EstComparaisonUnicite(long modaliteComparaison);

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Genre_Initialiser(TGenre& entite);

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Genre_Detruire(TGenre& entite);

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type créature
bool Genre_Definir(TGenre& entite, const char* nom);

// Fonction de "clonage" des caractéristiques d'une entité au sein d'une autre
bool Genre_Copier(TGenre& entite, const TGenre& entiteSource);

// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée
int  Genre_Comparer(const TGenre& entite1, const TGenre& entite2, long modaliteComparaison);

// Fonction vérifiant si l'entité spécifiée si ses caractéristiques sont valides
bool Genre_EstValide(const TGenre& entite);

// Accesseur du nom de l'entité spécifiée de type créature
const char* Genre_Nom(const TGenre& entite);


//////////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type TGenre //
//////////////////////////////////////////////////////

// Structure regroupant les données qui permettent de gérer un tableau de créatures
typedef struct
{
	long       Nombre;
	TGenre* Elements;
	long       ModaliteTriActuel;
} TTabGenres;

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités spécifié
void TabGenres_Initialiser(TTabGenres& tableau);

// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités spécifié
void TabGenres_Detruire(TTabGenres& tableau);

// Fonction de "clonage" d'un tableau au sein d'un autre
bool TabGenres_Copier(TTabGenres& tableau, const TTabGenres& tableauSource);

// Fonction qui permet de supprimer tous les éléments du tableau d'entités spécifié
void TabGenres_Vider(TTabGenres& tableau);

// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités spécifié
bool TabGenres_Ajouter(TTabGenres& tableau, const TGenre& entiteAAjouter);

// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités spécifié
bool TabGenres_Inserer(TTabGenres& tableau, const TGenre& entiteAAjouter, long indiceInsertion);

// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités spécifié
bool TabGenres_Supprimer(TTabGenres& tableau, long indiceEntite);

// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabGenres_Rechercher(const TTabGenres& tableau, const TGenre& entiteRecherchee, long modaliteComparaison);

// Fonction qui permet de trier les éléments du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabGenres_Trier(TTabGenres& tableau, long modaliteComparaison);

// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités spécifié
long             TabGenres_Nombre(const TTabGenres& tableau);

// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités spécifié
const TGenre& TabGenres_Element(const TTabGenres& tableau, long indiceEntite);

#endif//Genre_H
