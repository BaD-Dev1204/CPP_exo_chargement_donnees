#ifndef Film_H
#define Film_H

#include "Chaine.h"
#include "Acteur.h"
#include "RecompenseActeur.h"
#include "RecompenseFilm.h"
#include "RecompenseRealisateur.h"

/////////////////////////////
// Gestion d'une Film //
/////////////////////////////

// Longueur minimale exprimée en nombre de caractères significatifs que doit contenir un nom de Film
#define LONGUEUR_MINIMALE_NOM_Film 2

// Modalité de comparaison de Film par nom (dans une optique de recherche unique, ou de tri croissant)
#define Film_CMP_PAR_NOM 0

// Structure définissant les caractéristiques de toute entité de type film
typedef struct
{
	TChaine     NomFilm;
	TChaine     NomGenre;
	TChaine     NomRealisateur;
	TTabRecompensesFilms RecompensesFilmsSpecifiques;
	TTabRecompensesActeurs RecompensesActeursSpecifiques;
	TTabRecompensesRealisateurs RecompensesRealisateursSpecifiques;
	TTabActeurs ActeursSpecifiques;
} TFilm;

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type film
long Film_NombreComparaisons();

// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type film au sein d'un tableau
bool Film_EstComparaisonUnicite(long modaliteComparaison);

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Film_Initialiser(TFilm& entite);

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Film_Detruire(TFilm& entite);

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type film
bool Film_DefinirFilm(TFilm& entite, const char* nomFilm);

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type film
bool Film_DefinirGenre(TFilm& entite, const char* nomGenre);

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type film
bool Film_DefinirRealisateur(TFilm& entite, const char* nomRealisateur);

// Fonction de "clonage" des caractéristiques d'une entité au sein d'une autre
bool Film_Copier(TFilm& entite, const TFilm& entiteSource);

// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée
int  Film_Comparer(const TFilm& entite1, const TFilm& entite2, long modaliteComparaison);

// Fonction vérifiant si l'entité spécifiée si ses caractéristiques sont valides
bool Film_EstValide(const TFilm& entite);

// Accesseur du nom de l'entité spécifiée de type film
const char* Film_NomFilm(const TFilm& entite);

// Accesseur du nom de l'entité spécifiée de type film
const char* Film_NomGenre(const TFilm& entite);

// Accesseur du nom de l'entité spécifiée de type film
const char* Film_NomRealisateur(const TFilm& entite);

//////////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type TFilm //
//////////////////////////////////////////////////////

// Structure regroupant les données qui permettent de gérer un tableau de films
typedef struct
{
	long       Nombre;
	TFilm* Elements;
	long       ModaliteTriActuel;
} TTabFilms;

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités spécifié
void TabFilms_Initialiser(TTabFilms& tableau);

// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités spécifié
void TabFilms_Detruire(TTabFilms& tableau);

// Fonction de "clonage" d'un tableau au sein d'un autre
bool TabFilms_Copier(TTabFilms& tableau, const TTabFilms& tableauSource);

// Fonction qui permet de supprimer tous les éléments du tableau d'entités spécifié
void TabFilms_Vider(TTabFilms& tableau);

// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités spécifié
bool TabFilms_Ajouter(TTabFilms& tableau, const TFilm& entiteAAjouter);

// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités spécifié
bool TabFilms_Inserer(TTabFilms& tableau, const TFilm& entiteAAjouter, long indiceInsertion);

// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités spécifié
bool TabFilms_Supprimer(TTabFilms& tableau, long indiceEntite);

// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabFilms_Rechercher(const TTabFilms& tableau, const TFilm& entiteRecherchee, long modaliteComparaison);

// Fonction qui permet de trier les éléments du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabFilms_Trier(TTabFilms& tableau, long modaliteComparaison);

// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités spécifié
long             TabFilms_Nombre(const TTabFilms& tableau);

// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités spécifié
const TFilm& TabFilms_Element(const TTabFilms& tableau, long indiceEntite);

#endif//Film_H
