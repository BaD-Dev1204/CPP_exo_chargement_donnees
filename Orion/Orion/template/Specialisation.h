#ifndef Specialisation_H
#define Specialisation_H

#include "Chaine.h"

/////////////////////////////
// Gestion d'une Specialisation //
/////////////////////////////

// Longueur minimale exprimée en nombre de caractères significatifs que doit contenir un nom de Specialisation
#define LONGUEUR_MINIMALE_NOM_Specialisation 2

// Modalité de comparaison de Specialisation par nom (dans une optique de recherche unique, ou de tri croissant)
#define Specialisation_CMP_PAR_NOM 0

// Structure définissant les caractéristiques de toute entité de type spécialisation
typedef struct
{
	TChaine     Nom;
} TSpecialisation;

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type spécialisation
long Specialisation_NombreComparaisons();

// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type spécialisation au sein d'un tableau
bool Specialisation_EstComparaisonUnicite(long modaliteComparaison);

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Specialisation_Initialiser(TSpecialisation& entite);

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Specialisation_Detruire(TSpecialisation& entite);

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type spécialisation
bool Specialisation_Definir(TSpecialisation& entite, const char* nom);

// Fonction de "clonage" des caractéristiques d'une entité au sein d'une autre
bool Specialisation_Copier(TSpecialisation& entite, const TSpecialisation& entiteSource);

// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée
int  Specialisation_Comparer(const TSpecialisation& entite1, const TSpecialisation& entite2, long modaliteComparaison);

// Fonction vérifiant si l'entité spécifiée si ses caractéristiques sont valides
bool Specialisation_EstValide(const TSpecialisation& entite);

// Accesseur du nom de l'entité spécifiée de type spécialisation
const char* Specialisation_Nom(const TSpecialisation& entite);


//////////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type TSpecialisation //
//////////////////////////////////////////////////////

// Structure regroupant les données qui permettent de gérer un tableau de spécialisations
typedef struct
{
	long       Nombre;
	TSpecialisation* Elements;
	long       ModaliteTriActuel;
} TTabSpecialisations;

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités spécifié
void TabSpecialisations_Initialiser(TTabSpecialisations& tableau);

// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités spécifié
void TabSpecialisations_Detruire(TTabSpecialisations& tableau);

// Fonction de "clonage" d'un tableau au sein d'un autre
bool TabSpecialisations_Copier(TTabSpecialisations& tableau, const TTabSpecialisations& tableauSource);

// Fonction qui permet de supprimer tous les éléments du tableau d'entités spécifié
void TabSpecialisations_Vider(TTabSpecialisations& tableau);

// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités spécifié
bool TabSpecialisations_Ajouter(TTabSpecialisations& tableau, const TSpecialisation& entiteAAjouter);

// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités spécifié
bool TabSpecialisations_Inserer(TTabSpecialisations& tableau, const TSpecialisation& entiteAAjouter, long indiceInsertion);

// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités spécifié
bool TabSpecialisations_Supprimer(TTabSpecialisations& tableau, long indiceEntite);

// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabSpecialisations_Rechercher(const TTabSpecialisations& tableau, const TSpecialisation& entiteRecherchee, long modaliteComparaison);

// Fonction qui permet de trier les éléments du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabSpecialisations_Trier(TTabSpecialisations& tableau, long modaliteComparaison);

// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités spécifié
long             TabSpecialisations_Nombre(const TTabSpecialisations& tableau);

// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités spécifié
const TSpecialisation& TabSpecialisations_Element(const TTabSpecialisations& tableau, long indiceEntite);

#endif//Specialisation_H
