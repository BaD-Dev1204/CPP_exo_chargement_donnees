#ifndef Acteur_H
#define Acteur_H

#include "Chaine.h"

/////////////////////////////
// Gestion d'une Acteur //
/////////////////////////////

// Longueur minimale exprimée en nombre de caractères significatifs que doit contenir un nom de Acteur
#define LONGUEUR_MINIMALE_NOM_Acteur 2

// Modalité de comparaison de Acteur par nom (dans une optique de recherche unique, ou de tri croissant)
#define Acteur_CMP_PAR_NOM 0

// Structure définissant les caractéristiques de toute entité de type acteur
typedef struct
{
	TChaine     Nom;

} TActeur;

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type acteur
long Acteur_NombreComparaisons();

// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type acteur au sein d'un tableau
bool Acteur_EstComparaisonUnicite(long modaliteComparaison);

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Acteur_Initialiser(TActeur& entite);

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Acteur_Detruire(TActeur& entite);

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type acteur
bool Acteur_Definir(TActeur& entite, const char* nom);

// Fonction de "clonage" des caractéristiques d'une entité au sein d'une autre
bool Acteur_Copier(TActeur& entite, const TActeur& entiteSource);

// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée
int  Acteur_Comparer(const TActeur& entite1, const TActeur& entite2, long modaliteComparaison);

// Fonction vérifiant si l'entité spécifiée si ses caractéristiques sont valides
bool Acteur_EstValide(const TActeur& entite);

// Accesseur du nom de l'entité spécifiée de type acteur
const char* Acteur_Nom(const TActeur& entite);

//////////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type TActeur //
//////////////////////////////////////////////////////

// Structure regroupant les données qui permettent de gérer un tableau de acteurs
typedef struct
{
	long       Nombre;
	TActeur* Elements;
	long       ModaliteTriActuel;
} TTabActeurs;

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités spécifié
void TabActeurs_Initialiser(TTabActeurs& tableau);

// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités spécifié
void TabActeurs_Detruire(TTabActeurs& tableau);

// Fonction de "clonage" d'un tableau au sein d'un autre
bool TabActeurs_Copier(TTabActeurs& tableau, const TTabActeurs& tableauSource);

// Fonction qui permet de supprimer tous les éléments du tableau d'entités spécifié
void TabActeurs_Vider(TTabActeurs& tableau);

// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités spécifié
bool TabActeurs_Ajouter(TTabActeurs& tableau, const TActeur& entiteAAjouter);

// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités spécifié
bool TabActeurs_Inserer(TTabActeurs& tableau, const TActeur& entiteAAjouter, long indiceInsertion);

// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités spécifié
bool TabActeurs_Supprimer(TTabActeurs& tableau, long indiceEntite);

// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabActeurs_Rechercher(const TTabActeurs& tableau, const TActeur& entiteRecherchee, long modaliteComparaison);

// Fonction qui permet de trier les éléments du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabActeurs_Trier(TTabActeurs& tableau, long modaliteComparaison);

// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités spécifié
long             TabActeurs_Nombre(const TTabActeurs& tableau);

// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités spécifié
const TActeur& TabActeurs_Element(const TTabActeurs& tableau, long indiceEntite);

#endif//Acteur_H
