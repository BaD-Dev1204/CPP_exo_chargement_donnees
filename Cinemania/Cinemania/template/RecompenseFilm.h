#ifndef RecompenseFilm_H
#define RecompenseFilm_H

#include "Chaine.h"

/////////////////////////////
// Gestion d'une RecompenseFilm //
/////////////////////////////

// Longueur minimale exprimée en nombre de caractères significatifs que doit contenir un nom de RecompenseFilm
#define LONGUEUR_MINIMALE_NOM_RecompenseFilm 2

// Modalité de comparaison de RecompenseFilm par nom (dans une optique de recherche unique, ou de tri croissant)
#define RecompenseFilm_CMP_PAR_NOM 0

// Structure définissant les caractéristiques de toute entité de type récompenseFilm
typedef struct
{
	TChaine     Nom;

} TRecompenseFilm;

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type récompenseFilm
long RecompenseFilm_NombreComparaisons();

// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type récompenseFilm au sein d'un tableau
bool RecompenseFilm_EstComparaisonUnicite(long modaliteComparaison);

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void RecompenseFilm_Initialiser(TRecompenseFilm& entite);

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void RecompenseFilm_Detruire(TRecompenseFilm& entite);

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type récompenseFilm
bool RecompenseFilm_Definir(TRecompenseFilm& entite, const char* nom);

// Fonction de "clonage" des caractéristiques d'une entité au sein d'une autre
bool RecompenseFilm_Copier(TRecompenseFilm& entite, const TRecompenseFilm& entiteSource);

// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée
int  RecompenseFilm_Comparer(const TRecompenseFilm& entite1, const TRecompenseFilm& entite2, long modaliteComparaison);

// Fonction vérifiant si l'entité spécifiée si ses caractéristiques sont valides
bool RecompenseFilm_EstValide(const TRecompenseFilm& entite);

// Accesseur du nom de l'entité spécifiée de type récompenseFilm
const char* RecompenseFilm_Nom(const TRecompenseFilm& entite);

//////////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type TRecompenseFilm //
//////////////////////////////////////////////////////

// Structure regroupant les données qui permettent de gérer un tableau de récompenseFilms
typedef struct
{
	long       Nombre;
	TRecompenseFilm* Elements;
	long       ModaliteTriActuel;
} TTabRecompensesFilms;

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités spécifié
void TabRecompensesFilms_Initialiser(TTabRecompensesFilms& tableau);

// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités spécifié
void TabRecompensesFilms_Detruire(TTabRecompensesFilms& tableau);

// Fonction de "clonage" d'un tableau au sein d'un autre
bool TabRecompensesFilms_Copier(TTabRecompensesFilms& tableau, const TTabRecompensesFilms& tableauSource);

// Fonction qui permet de supprimer tous les éléments du tableau d'entités spécifié
void TabRecompensesFilms_Vider(TTabRecompensesFilms& tableau);

// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités spécifié
bool TabRecompensesFilms_Ajouter(TTabRecompensesFilms& tableau, const TRecompenseFilm& entiteAAjouter);

// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités spécifié
bool TabRecompensesFilms_Inserer(TTabRecompensesFilms& tableau, const TRecompenseFilm& entiteAAjouter, long indiceInsertion);

// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités spécifié
bool TabRecompensesFilms_Supprimer(TTabRecompensesFilms& tableau, long indiceEntite);

// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabRecompensesFilms_Rechercher(const TTabRecompensesFilms& tableau, const TRecompenseFilm& entiteRecherchee, long modaliteComparaison);

// Fonction qui permet de trier les éléments du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabRecompensesFilms_Trier(TTabRecompensesFilms& tableau, long modaliteComparaison);

// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités spécifié
long             TabRecompensesFilms_Nombre(const TTabRecompensesFilms& tableau);

// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités spécifié
const TRecompenseFilm& TabRecompensesFilms_Element(const TTabRecompensesFilms& tableau, long indiceEntite);

#endif//RecompenseFilm_H
