#ifndef Competence_H
#define Competence_H

#include "Chaine.h"
#include "Grade.h"

/////////////////////////////
// Gestion d'une Competence //
/////////////////////////////

// Longueur minimale exprimée en nombre de caractères significatifs que doit contenir un nom de Competence
#define LONGUEUR_MINIMALE_NOM_Competence 2

// Modalité de comparaison de Competence par nom (dans une optique de recherche unique, ou de tri croissant)
#define Competence_CMP_PAR_NOM 0

// Structure définissant les caractéristiques de toute entité de type compétence
typedef struct
{
	TChaine     Nom;
	TTabGrades GradesSpecifiques;
} TCompetence;

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type compétence
long Competence_NombreComparaisons();

// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type compétence au sein d'un tableau
bool Competence_EstComparaisonUnicite(long modaliteComparaison);

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Competence_Initialiser(TCompetence& entite);

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Competence_Detruire(TCompetence& entite);

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type compétence
bool Competence_Definir(TCompetence& entite, const char* nom);

// Fonction de "clonage" des caractéristiques d'une entité au sein d'une autre
bool Competence_Copier(TCompetence& entite, const TCompetence& entiteSource);

// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée
int  Competence_Comparer(const TCompetence& entite1, const TCompetence& entite2, long modaliteComparaison);

// Fonction vérifiant si l'entité spécifiée si ses caractéristiques sont valides
bool Competence_EstValide(const TCompetence& entite);

// Accesseur du nom de l'entité spécifiée de type compétence
const char* Competence_Nom(const TCompetence& entite);

//////////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type TCompetence //
//////////////////////////////////////////////////////

// Structure regroupant les données qui permettent de gérer un tableau de compétences
typedef struct
{
	long       Nombre;
	TCompetence* Elements;
	long       ModaliteTriActuel;
} TTabCompetences;

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités spécifié
void TabCompetences_Initialiser(TTabCompetences& tableau);

// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités spécifié
void TabCompetences_Detruire(TTabCompetences& tableau);

// Fonction de "clonage" d'un tableau au sein d'un autre
bool TabCompetences_Copier(TTabCompetences& tableau, const TTabCompetences& tableauSource);

// Fonction qui permet de supprimer tous les éléments du tableau d'entités spécifié
void TabCompetences_Vider(TTabCompetences& tableau);

// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités spécifié
bool TabCompetences_Ajouter(TTabCompetences& tableau, const TCompetence& entiteAAjouter);

// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités spécifié
bool TabCompetences_Inserer(TTabCompetences& tableau, const TCompetence& entiteAAjouter, long indiceInsertion);

// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités spécifié
bool TabCompetences_Supprimer(TTabCompetences& tableau, long indiceEntite);

// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabCompetences_Rechercher(const TTabCompetences& tableau, const TCompetence& entiteRecherchee, long modaliteComparaison);

// Fonction qui permet de trier les éléments du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabCompetences_Trier(TTabCompetences& tableau, long modaliteComparaison);

// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités spécifié
long             TabCompetences_Nombre(const TTabCompetences& tableau);

// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités spécifié
const TCompetence& TabCompetences_Element(const TTabCompetences& tableau, long indiceEntite);

#endif//Competence_H
