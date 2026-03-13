#ifndef Vaisseau_H
#define Vaisseau_H

#include "Chaine.h"
#include "Poste.h"



////////////////////////////
// Gestion d'une Vaisseau //
////////////////////////////

// Longueur minimale exprimée en nombre de caractères significatifs que doit contenir un nom de Vaisseau
#define LONGUEUR_MINIMALE_NOM_Vaisseau 1

// Modalité de comparaison de Vaisseau par nom (dans une optique de recherche unique, ou de tri croissant)
#define Vaisseau_CMP_PAR_NOM 0

// Structure définissant les caractéristiques de toute entité de type vaisseau
typedef struct
{
	TChaine     Nom;
	TTabPostes PostesOccupes;
} TVaisseau;

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type vaisseau
long Vaisseau_NombreComparaisons();

// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type vaisseau au sein d'un tableau
bool Vaisseau_EstComparaisonUnicite(long modaliteComparaison);

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Vaisseau_Initialiser(TVaisseau& entite);

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Vaisseau_Detruire(TVaisseau& entite);

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type vaisseau
bool Vaisseau_Definir(TVaisseau& entite, const char* nom);

// Fonction de "clonage" des caractéristiques d'une entité au sein d'une autre
bool Vaisseau_Copier(TVaisseau& entite, const TVaisseau& entiteSource);

// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée
int  Vaisseau_Comparer(const TVaisseau& entite1, const TVaisseau& entite2, long modaliteComparaison);

// Fonction vérifiant si l'entité spécifiée si ses caractéristiques sont valides
bool Vaisseau_EstValide(const TVaisseau& entite);

// Accesseur du nom de l'entité spécifiée de type vaisseau
const char* Vaisseau_Nom(const TVaisseau& entite);


//////////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type TVaisseau //
//////////////////////////////////////////////////////

// Structure regroupant les données qui permettent de gérer un tableau de vaisseaux
typedef struct
{
	long       Nombre;
	TVaisseau* Elements;
	long       ModaliteTriActuel;
} TTabVaisseaux;

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités spécifié
void TabVaisseaux_Initialiser(TTabVaisseaux& tableau);

// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités spécifié
void TabVaisseaux_Detruire(TTabVaisseaux& tableau);

// Fonction de "clonage" d'un tableau au sein d'un autre
bool TabVaisseaux_Copier(TTabVaisseaux& tableau, const TTabVaisseaux& tableauSource);

// Fonction qui permet de supprimer tous les éléments du tableau d'entités spécifié
void TabVaisseaux_Vider(TTabVaisseaux& tableau);

// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités spécifié
bool TabVaisseaux_Ajouter(TTabVaisseaux& tableau, const TVaisseau& entiteAAjouter);

// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités spécifié
bool TabVaisseaux_Inserer(TTabVaisseaux& tableau, const TVaisseau& entiteAAjouter, long indiceInsertion);

// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités spécifié
bool TabVaisseaux_Supprimer(TTabVaisseaux& tableau, long indiceEntite);

// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabVaisseaux_Rechercher(const TTabVaisseaux& tableau, const TVaisseau& entiteRecherchee, long modaliteComparaison);

// Fonction qui permet de trier les éléments du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabVaisseaux_Trier(TTabVaisseaux& tableau, long modaliteComparaison);

// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités spécifié
long             TabVaisseaux_Nombre(const TTabVaisseaux& tableau);

// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités spécifié
const TVaisseau& TabVaisseaux_Element(const TTabVaisseaux& tableau, long indiceEntite);

#endif//Vaisseau_H

