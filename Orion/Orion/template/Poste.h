#ifndef Poste_H
#define Poste_H

#include "Chaine.h"

/////////////////////////
// Gestion d'un Poste //
/////////////////////////

// Longueur minimale exprimée en nombre de caractères significatifs que doit contenir un nom de poste
#define LONGUEUR_MINIMALE_NOM_Poste 2

// Longueur minimale exprimée en nombre de caractères significatifs que doit contenir un nom de poste
#define LONGUEUR_MINIMALE_NOM_Grade 2

// Modalité de comparaison de poste par nom (dans une optique de recherche unique, ou de tri croissant)
#define Poste_CMP_PAR_NOM 0

// Structure définissant les caractéristiques de toute entité de type poste
typedef struct
{
	TChaine NomOfficier;
	TChaine Grade;
} TPoste;

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type poste
long Poste_NombreComparaisons();

// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type poste au sein d'un tableau
bool Poste_EstComparaisonUnicite(long modaliteComparaison);

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Poste_Initialiser(TPoste& entite);

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Poste_Detruire(TPoste& entite);

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type poste
bool Poste_Definir(TPoste& entite, const char* nom, const char* grade);

// Fonction de "clonage" des caractéristiques d'une entité au sein d'une autre
bool Poste_Copier(TPoste& entite, const TPoste& entiteSource);

// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée
int  Poste_Comparer(const TPoste& entite1, const TPoste& entite2, long modaliteComparaison);

// Fonction vérifiant si l'entité spécifiée si ses caractéristiques sont valides
bool Poste_EstValide(const TPoste& entite);

// Accesseur du nom de l'entité spécifiée de type poste
const char* Poste_Nom(const TPoste& entite);

// Accesseur du nom de l'entité spécifiée de type grade
const char* Poste_Grade(const TPoste& entite);



///////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type TPoste //
///////////////////////////////////////////////////

// Structure regroupant les données qui permettent de gérer un tableau de créatures
typedef struct
{
	long       Nombre;
	TPoste* Elements;
	long       ModaliteTriActuel;
} TTabPostes;

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités spécifié
void TabPostes_Initialiser(TTabPostes& tableau);

// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités spécifié
void TabPostes_Detruire(TTabPostes& tableau);

// Fonction de "clonage" d'un tableau au sein d'un autre
bool TabPostes_Copier(TTabPostes& tableau, const TTabPostes& tableauSource);

// Fonction qui permet de supprimer tous les éléments du tableau d'entités spécifié
void TabPostes_Vider(TTabPostes& tableau);

// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités spécifié
bool TabPostes_Ajouter(TTabPostes& tableau, const TPoste& entiteAAjouter);

// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités spécifié
bool TabPostes_Inserer(TTabPostes& tableau, const TPoste& entiteAAjouter, long indiceInsertion);

// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités spécifié
bool TabPostes_Supprimer(TTabPostes& tableau, long indiceEntite);

// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabPostes_Rechercher(const TTabPostes& tableau, const TPoste& entiteRecherchee, long modaliteComparaison);

// Fonction qui permet de trier les éléments du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabPostes_Trier(TTabPostes& tableau, long modaliteComparaison);

// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités spécifié
long             TabPostes_Nombre(const TTabPostes& tableau);

// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités spécifié
const TPoste& TabPostes_Element(const TTabPostes& tableau, long indiceEntite);

#endif//Poste_H

