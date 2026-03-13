#ifndef __INCLUDE_RELEVE_H
#define __INCLUDE_RELEVE_H


/////////////////////////////////////////
// Gestion d'une entité de type Releve //
/////////////////////////////////////////

#define RELEVE_CMP_ANNEE 0
#define RELEVE_CMP_SUPERFICIE 1

// Structure définissant les caractéristiques de toute entité de type Releve
typedef struct
{
	short Annee;
	double Superficie;
} TReleve;

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type Releve
long Releve_NombreComparaisons();

// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type Releve au sein d'un tableau
bool Releve_EstComparaisonUnicite(long modaliteComparaison);

// Constructeur qui permet d'initialiser les données de l'entité spécifiée de type Releve
void Releve_Initialiser(TReleve& entite);

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée de type Releve
void Releve_Detruire(TReleve& entite);

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type Releve
bool Releve_Definir(TReleve& entite, short annee, double superficie);

// Fonction de "clonage" des caractéristiques d'une entité de type Releve au sein d'une autre de même type
bool Releve_Copier(TReleve& entite, const TReleve& entiteSource);

// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée de type Releve
int Releve_Comparer(const TReleve& entite1, const TReleve& entite2, long modaliteComparaison);

// Fonction vérifiant pour l'entité spécifiée de type Releve si ses caractéristiques sont valides
bool Releve_EstValide(const TReleve& entite);

// Accesseur du numérateur de l'entité spécifiée de type relevé
short Releve_Annee(const TReleve& entite);

// Accesseur du numérateur de l'entité spécifiée de type relevé
double Releve_Superficie(const TReleve& entite);

///////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type Releve //
///////////////////////////////////////////////////

// Structure regroupant les données qui permettent de gérer un tableau d'entités de type Releve
typedef struct
{
	long Nombre;
	TReleve* Elements;
	long ModaliteTriActuel;
} TTabReleves;

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités de type Releve spécifié
void TabReleves_Initialiser(TTabReleves& tableau);

// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités de type Releve spécifié
void TabReleves_Detruire(TTabReleves& tableau);

// Fonction de "clonage" d'un tableau d'entités de type Releve au sein d'un autre
bool TabReleves_Copier(TTabReleves& tableau, const TTabReleves& tableauSource);

// Fonction qui permet de supprimer tous les éléments du tableau d'entités de type Releve spécifié
void TabReleves_Vider(TTabReleves& tableau);

// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités de type Releve spécifié
bool TabReleves_Ajouter(TTabReleves& tableau, const TReleve& entiteAAjouter);

// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités de type Releve spécifié
bool TabReleves_Inserer(TTabReleves& tableau, const TReleve& entiteAAjouter, long indiceInsertion);

// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités de type Releve spécifié
bool TabReleves_Supprimer(TTabReleves& tableau, long indiceEntite);

// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités de type Releve spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabReleves_Rechercher(const TTabReleves& tableau, const TReleve& entiteRecherchee, long modaliteComparaison);

// Fonction qui permet de trier les éléments du tableau d'entités de type Releve spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabReleves_Trier(TTabReleves& tableau, long modaliteComparaison);

// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités de type Releve spécifié
long TabReleves_Nombre(const TTabReleves& tableau);

// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités de type Releve spécifié
const TReleve& TabReleves_Element(const TTabReleves& tableau, long indiceEntite);

#endif//__INCLUDE_RELEVE_H
