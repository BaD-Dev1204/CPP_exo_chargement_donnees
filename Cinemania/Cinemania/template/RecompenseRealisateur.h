#ifndef RecompenseRealisateur_H
#define RecompenseRealisateur_H

#include "Chaine.h"

/////////////////////////////
// Gestion d'une RecompenseRealisateur //
/////////////////////////////

// Longueur minimale exprimée en nombre de caractères significatifs que doit contenir un nom de RecompenseRealisateur
#define LONGUEUR_MINIMALE_NOM_RecompenseRealisateur 2

// Modalité de comparaison de RecompenseRealisateur par nom (dans une optique de recherche unique, ou de tri croissant)
#define RecompenseRealisateur_CMP_PAR_NOM 0

// Structure définissant les caractéristiques de toute entité de type récompenseRéalisateur
typedef struct
{
	TChaine     Nom;

} TRecompenseRealisateur;

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type récompenseRéalisateur
long RecompenseRealisateur_NombreComparaisons();

// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type récompenseRéalisateur au sein d'un tableau
bool RecompenseRealisateur_EstComparaisonUnicite(long modaliteComparaison);

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void RecompenseRealisateur_Initialiser(TRecompenseRealisateur& entite);

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void RecompenseRealisateur_Detruire(TRecompenseRealisateur& entite);

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type récompenseRéalisateur
bool RecompenseRealisateur_Definir(TRecompenseRealisateur& entite, const char* nom);

// Fonction de "clonage" des caractéristiques d'une entité au sein d'une autre
bool RecompenseRealisateur_Copier(TRecompenseRealisateur& entite, const TRecompenseRealisateur& entiteSource);

// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée
int  RecompenseRealisateur_Comparer(const TRecompenseRealisateur& entite1, const TRecompenseRealisateur& entite2, long modaliteComparaison);

// Fonction vérifiant si l'entité spécifiée si ses caractéristiques sont valides
bool RecompenseRealisateur_EstValide(const TRecompenseRealisateur& entite);

// Accesseur du nom de l'entité spécifiée de type récompenseRéalisateur
const char* RecompenseRealisateur_Nom(const TRecompenseRealisateur& entite);

//////////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type TRecompenseRealisateur //
//////////////////////////////////////////////////////

// Structure regroupant les données qui permettent de gérer un tableau de récompenseRéalisateurs
typedef struct
{
	long       Nombre;
	TRecompenseRealisateur* Elements;
	long       ModaliteTriActuel;
} TTabRecompensesRealisateurs;

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités spécifié
void TabRecompensesRealisateurs_Initialiser(TTabRecompensesRealisateurs& tableau);

// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités spécifié
void TabRecompensesRealisateurs_Detruire(TTabRecompensesRealisateurs& tableau);

// Fonction de "clonage" d'un tableau au sein d'un autre
bool TabRecompensesRealisateurs_Copier(TTabRecompensesRealisateurs& tableau, const TTabRecompensesRealisateurs& tableauSource);

// Fonction qui permet de supprimer tous les éléments du tableau d'entités spécifié
void TabRecompensesRealisateurs_Vider(TTabRecompensesRealisateurs& tableau);

// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités spécifié
bool TabRecompensesRealisateurs_Ajouter(TTabRecompensesRealisateurs& tableau, const TRecompenseRealisateur& entiteAAjouter);

// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités spécifié
bool TabRecompensesRealisateurs_Inserer(TTabRecompensesRealisateurs& tableau, const TRecompenseRealisateur& entiteAAjouter, long indiceInsertion);

// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités spécifié
bool TabRecompensesRealisateurs_Supprimer(TTabRecompensesRealisateurs& tableau, long indiceEntite);

// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabRecompensesRealisateurs_Rechercher(const TTabRecompensesRealisateurs& tableau, const TRecompenseRealisateur& entiteRecherchee, long modaliteComparaison);

// Fonction qui permet de trier les éléments du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabRecompensesRealisateurs_Trier(TTabRecompensesRealisateurs& tableau, long modaliteComparaison);

// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités spécifié
long             TabRecompensesRealisateurs_Nombre(const TTabRecompensesRealisateurs& tableau);

// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités spécifié
const TRecompenseRealisateur& TabRecompensesRealisateurs_Element(const TTabRecompensesRealisateurs& tableau, long indiceEntite);

#endif//RecompenseRealisateur_H
