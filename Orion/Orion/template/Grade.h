#ifndef Grade_H
#define Grade_H

#include "Chaine.h"

/////////////////////////////
// Gestion d'une Grade //
/////////////////////////////

// Longueur minimale exprimée en nombre de caractères significatifs que doit contenir un nom de Grade
#define LONGUEUR_MINIMALE_NOM_Grade 2

// Modalité de comparaison de Grade par nom (dans une optique de recherche unique, ou de tri croissant)
#define Grade_CMP_PAR_NOM 0


// Modalité de comparaison de créature (dans une optique de tri) par FP décroissant, et en cas d'égalité par nom croissant
#define Grade_CMP_PAR_VALEUR  1

// Structure définissant les caractéristiques de toute entité de type créature
typedef struct
{
	TChaine     Nom;
	short       PuissanceBonus;
} TGrade;

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type créature
long Grade_NombreComparaisons();

// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type créature au sein d'un tableau
bool Grade_EstComparaisonUnicite(long modaliteComparaison);

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Grade_Initialiser(TGrade& entite);

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Grade_Detruire(TGrade& entite);

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type créature
bool Grade_Definir(TGrade& entite, const char* nom, short puissanceBonus);

// Fonction de "clonage" des caractéristiques d'une entité au sein d'une autre
bool Grade_Copier(TGrade& entite, const TGrade& entiteSource);

// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée
int  Grade_Comparer(const TGrade& entite1, const TGrade& entite2, long modaliteComparaison);

// Fonction vérifiant si l'entité spécifiée si ses caractéristiques sont valides
bool Grade_EstValide(const TGrade& entite);

// Accesseur du nom de l'entité spécifiée de type créature
const char* Grade_Nom(const TGrade& entite);

// Accesseur du numérateur de l'entité spécifiée de type créature
short       Grade_PuissanceBonus(const TGrade& entite);


//////////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type TGrade //
//////////////////////////////////////////////////////

// Structure regroupant les données qui permettent de gérer un tableau de créatures
typedef struct
{
	long       Nombre;
	TGrade* Elements;
	long       ModaliteTriActuel;
} TTabGrades;

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités spécifié
void TabGrades_Initialiser(TTabGrades& tableau);

// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités spécifié
void TabGrades_Detruire(TTabGrades& tableau);

// Fonction de "clonage" d'un tableau au sein d'un autre
bool TabGrades_Copier(TTabGrades& tableau, const TTabGrades& tableauSource);

// Fonction qui permet de supprimer tous les éléments du tableau d'entités spécifié
void TabGrades_Vider(TTabGrades& tableau);

// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités spécifié
bool TabGrades_Ajouter(TTabGrades& tableau, const TGrade& entiteAAjouter);

// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités spécifié
bool TabGrades_Inserer(TTabGrades& tableau, const TGrade& entiteAAjouter, long indiceInsertion);

// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités spécifié
bool TabGrades_Supprimer(TTabGrades& tableau, long indiceEntite);

// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabGrades_Rechercher(const TTabGrades& tableau, const TGrade& entiteRecherchee, long modaliteComparaison);

// Fonction qui permet de trier les éléments du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabGrades_Trier(TTabGrades& tableau, long modaliteComparaison);

// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités spécifié
long             TabGrades_Nombre(const TTabGrades& tableau);

// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités spécifié
const TGrade& TabGrades_Element(const TTabGrades& tableau, long indiceEntite);

#endif//Grade_H
