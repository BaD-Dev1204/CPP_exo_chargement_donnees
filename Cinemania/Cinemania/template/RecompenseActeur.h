#ifndef RecompenseActeur_H
#define RecompenseActeur_H

#include "Chaine.h"

/////////////////////////////
// Gestion d'une RecompenseActeur //
/////////////////////////////

// Longueur minimale exprimée en nombre de caractères significatifs que doit contenir un nom de RecompenseActeur
#define LONGUEUR_MINIMALE_NOM_RecompenseActeur 2

// Modalité de comparaison de RecompenseActeur par nom (dans une optique de recherche unique, ou de tri croissant)
#define RecompenseActeur_CMP_PAR_NOM 0

// Structure définissant les caractéristiques de toute entité de type récompenseActeur
typedef struct
{
	TChaine     NomRecompense;
	TChaine		NomActeur;

} TRecompenseActeur;

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type récompenseActeur
long RecompenseActeur_NombreComparaisons();

// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type récompenseActeur au sein d'un tableau
bool RecompenseActeur_EstComparaisonUnicite(long modaliteComparaison);

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void RecompenseActeur_Initialiser(TRecompenseActeur& entite);

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void RecompenseActeur_Detruire(TRecompenseActeur& entite);

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type récompenseActeur
bool RecompenseActeur_Definir(TRecompenseActeur& entite, const char* nomRecompense, const char* nomActeur);

// Fonction de "clonage" des caractéristiques d'une entité au sein d'une autre
bool RecompenseActeur_Copier(TRecompenseActeur& entite, const TRecompenseActeur& entiteSource);

// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée
int  RecompenseActeur_Comparer(const TRecompenseActeur& entite1, const TRecompenseActeur& entite2, long modaliteComparaison);

// Fonction vérifiant si l'entité spécifiée si ses caractéristiques sont valides
bool RecompenseActeur_EstValide(const TRecompenseActeur& entite);

// Accesseur du nom de l'entité spécifiée de type récompenseActeur
const char* RecompenseActeur_NomRecompense(const TRecompenseActeur& entite);

// Accesseur du nom de l'entité spécifiée de type récompenseActeur
const char* RecompenseActeur_NomActeur(const TRecompenseActeur& entite);



//////////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type TRecompenseActeur //
//////////////////////////////////////////////////////

// Structure regroupant les données qui permettent de gérer un tableau de récompenseActeurs
typedef struct
{
	long       Nombre;
	TRecompenseActeur* Elements;
	long       ModaliteTriActuel;
} TTabRecompensesActeurs;

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités spécifié
void TabRecompensesActeurs_Initialiser(TTabRecompensesActeurs& tableau);

// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités spécifié
void TabRecompensesActeurs_Detruire(TTabRecompensesActeurs& tableau);

// Fonction de "clonage" d'un tableau au sein d'un autre
bool TabRecompensesActeurs_Copier(TTabRecompensesActeurs& tableau, const TTabRecompensesActeurs& tableauSource);

// Fonction qui permet de supprimer tous les éléments du tableau d'entités spécifié
void TabRecompensesActeurs_Vider(TTabRecompensesActeurs& tableau);

// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités spécifié
bool TabRecompensesActeurs_Ajouter(TTabRecompensesActeurs& tableau, const TRecompenseActeur& entiteAAjouter);

// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités spécifié
bool TabRecompensesActeurs_Inserer(TTabRecompensesActeurs& tableau, const TRecompenseActeur& entiteAAjouter, long indiceInsertion);

// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités spécifié
bool TabRecompensesActeurs_Supprimer(TTabRecompensesActeurs& tableau, long indiceEntite);

// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabRecompensesActeurs_Rechercher(const TTabRecompensesActeurs& tableau, const TRecompenseActeur& entiteRecherchee, long modaliteComparaison);

// Fonction qui permet de trier les éléments du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabRecompensesActeurs_Trier(TTabRecompensesActeurs& tableau, long modaliteComparaison);

// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités spécifié
long             TabRecompensesActeurs_Nombre(const TTabRecompensesActeurs& tableau);

// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités spécifié
const TRecompenseActeur& TabRecompensesActeurs_Element(const TTabRecompensesActeurs& tableau, long indiceEntite);

#endif//RecompenseActeur_H
