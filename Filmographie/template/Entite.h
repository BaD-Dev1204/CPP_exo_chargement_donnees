#ifndef Singulier_H
#define Singulier_H

#include "Chaine.h"

/////////////////////////////
// Gestion d'une Singulier //
/////////////////////////////

// Longueur minimale exprimée en nombre de caractères significatifs que doit contenir un nom de singulier
#define LONGUEUR_MINIMALE_NOM_Singulier 2

// Modalité de comparaison de singulier par nom (dans une optique de recherche unique, ou de tri croissant)
#define Singulier_CMP_PAR_NOM 0

/*  -------------------------------------------------------
 -- Si un seul élément ne pas ajouter de tri complémentaire --
    -------------------------------------------------------
// Modalité de comparaison de créature (dans une optique de tri) par FP décroissant, et en cas d'égalité par nom croissant
#define Singulier_CMP_PAR_FP  1
*/

// Structure définissant les caractéristiques de toute entité de type créature
typedef struct
{
	TChaine     Nom;
	/* 
	   ----------------------------------------------------------------------------------
	-- Si plus d'un élément ou d'élément d'un autre tableau ne pas oublier de les ajouter ici et d'ajouter soit les accesseurs ou de créer le tableau --
	   ----------------------------------------------------------------------------------
	short       NumerateurFP;
	short       DenominateurFP;
	TTabMilieux MilieuxSpecifiques;
	*/
} TSingulier;

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type créature
long Singulier_NombreComparaisons();

// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type créature au sein d'un tableau
bool Singulier_EstComparaisonUnicite(long modaliteComparaison);

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Singulier_Initialiser(TSingulier& entite);

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Singulier_Detruire(TSingulier& entite);

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type créature
bool Singulier_Definir(TSingulier& entite, const char* nom, short numerateurFP, short denominateurFP);

// Fonction de "clonage" des caractéristiques d'une entité au sein d'une autre
bool Singulier_Copier(TSingulier& entite, const TSingulier& entiteSource);

// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée
int  Singulier_Comparer(const TSingulier& entite1, const TSingulier& entite2, long modaliteComparaison);

// Fonction vérifiant si l'entité spécifiée si ses caractéristiques sont valides
bool Singulier_EstValide(const TSingulier& entite);

// Accesseur du nom de l'entité spécifiée de type créature
const char* Singulier_Nom(const TSingulier& entite);

/* ---------------------------------------------------
-- Effacer si on n'en tient pas compte dans le tableau --
   ---------------------------------------------------
// Accesseur du numérateur de l'entité spécifiée de type créature
short       Singulier_NumerateurFP(const TSingulier& entite);

// Accesseur du dénominateur de l'entité spécifiée de type créature
short       Singulier_DenominateurFP(const TSingulier& entite);

// Accesseur du facteur de puissance de l'entité spécifiée de type créature
double      Singulier_FP(const TSingulier& entite);
*/

//////////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type TSingulier //
//////////////////////////////////////////////////////

// Structure regroupant les données qui permettent de gérer un tableau de créatures
typedef struct
{
	long       Nombre;
	TSingulier* Elements;
	long       ModaliteTriActuel;
} TTabPluriel;

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités spécifié
void TabPluriel_Initialiser(TTabPluriel& tableau);

// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités spécifié
void TabPluriel_Detruire(TTabPluriel& tableau);

// Fonction de "clonage" d'un tableau au sein d'un autre
bool TabPluriel_Copier(TTabPluriel& tableau, const TTabPluriel& tableauSource);

// Fonction qui permet de supprimer tous les éléments du tableau d'entités spécifié
void TabPluriel_Vider(TTabPluriel& tableau);

// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités spécifié
bool TabPluriel_Ajouter(TTabPluriel& tableau, const TSingulier& entiteAAjouter);

// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités spécifié
bool TabPluriel_Inserer(TTabPluriel& tableau, const TSingulier& entiteAAjouter, long indiceInsertion);

// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités spécifié
bool TabPluriel_Supprimer(TTabPluriel& tableau, long indiceEntite);

// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabPluriel_Rechercher(const TTabPluriel& tableau, const TSingulier& entiteRecherchee, long modaliteComparaison);

// Fonction qui permet de trier les éléments du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabPluriel_Trier(TTabPluriel& tableau, long modaliteComparaison);

// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités spécifié
long             TabPluriel_Nombre(const TTabPluriel& tableau);

// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités spécifié
const TSingulier& TabPluriel_Element(const TTabPluriel& tableau, long indiceEntite);

#endif//Singulier_H
