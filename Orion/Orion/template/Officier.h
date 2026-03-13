#ifndef Officier_H
#define Officier_H

#include "Chaine.h"
#include "Specialisation.h"

/////////////////////////////
// Gestion d'une Officier //
/////////////////////////////

// Longueur minimale exprimée en nombre de caractères significatifs que doit contenir un nom de Officier
#define LONGUEUR_MINIMALE_NOM_Officier 2

// Modalité de comparaison de Officier par nom (dans une optique de recherche unique, ou de tri croissant)
#define Officier_CMP_PAR_NOM 0

// Structure définissant les caractéristiques de toute entité de type officier
typedef struct
{
	TChaine     Nom;
	TTabSpecialisations SpecialisationsSpecifiques;
} TOfficier;

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type officier
long Officier_NombreComparaisons();

// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type officier au sein d'un tableau
bool Officier_EstComparaisonUnicite(long modaliteComparaison);

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Officier_Initialiser(TOfficier& entite);

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Officier_Detruire(TOfficier& entite);

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type officier
bool Officier_Definir(TOfficier& entite, const char* nom);

// Fonction de "clonage" des caractéristiques d'une entité au sein d'une autre
bool Officier_Copier(TOfficier& entite, const TOfficier& entiteSource);

// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée
int  Officier_Comparer(const TOfficier& entite1, const TOfficier& entite2, long modaliteComparaison);

// Fonction vérifiant si l'entité spécifiée si ses caractéristiques sont valides
bool Officier_EstValide(const TOfficier& entite);

// Accesseur du nom de l'entité spécifiée de type officier
const char* Officier_Nom(const TOfficier& entite);

//////////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type TOfficier //
//////////////////////////////////////////////////////

// Structure regroupant les données qui permettent de gérer un tableau de officiers
typedef struct
{
	long       Nombre;
	TOfficier* Elements;
	long       ModaliteTriActuel;
} TTabOfficiers;

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités spécifié
void TabOfficiers_Initialiser(TTabOfficiers& tableau);

// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités spécifié
void TabOfficiers_Detruire(TTabOfficiers& tableau);

// Fonction de "clonage" d'un tableau au sein d'un autre
bool TabOfficiers_Copier(TTabOfficiers& tableau, const TTabOfficiers& tableauSource);

// Fonction qui permet de supprimer tous les éléments du tableau d'entités spécifié
void TabOfficiers_Vider(TTabOfficiers& tableau);

// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités spécifié
bool TabOfficiers_Ajouter(TTabOfficiers& tableau, const TOfficier& entiteAAjouter);

// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités spécifié
bool TabOfficiers_Inserer(TTabOfficiers& tableau, const TOfficier& entiteAAjouter, long indiceInsertion);

// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités spécifié
bool TabOfficiers_Supprimer(TTabOfficiers& tableau, long indiceEntite);

// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabOfficiers_Rechercher(const TTabOfficiers& tableau, const TOfficier& entiteRecherchee, long modaliteComparaison);

// Fonction qui permet de trier les éléments du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabOfficiers_Trier(TTabOfficiers& tableau, long modaliteComparaison);

// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités spécifié
long             TabOfficiers_Nombre(const TTabOfficiers& tableau);

// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités spécifié
const TOfficier& TabOfficiers_Element(const TTabOfficiers& tableau, long indiceEntite);

#endif//Officier_H
