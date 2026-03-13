#include "BisConsole.h"
#include "Tableau.h"
#include "Entite.h"

/////////////////////////////////////////
// Gestion d'une entité de type Entite //
/////////////////////////////////////////

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type Entite
long Entite_NombreComparaisons()
{
	return 1;
}

// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type Entite au sein d'un tableau
bool Entite_EstComparaisonUnicite(long modaliteComparaison)
{
	return (modaliteComparaison == ENTITE_CMP_NOMENTITE);
}

// Constructeur qui permet d'initialiser les données de l'entité spécifiée de type Entite
void Entite_Initialiser(TEntite& entite)
{
	Chaine_Initialiser(entite.NomEntite);
	TabCommunes_Initialiser(entite.Communes);
}

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée de type Entite
void Entite_Detruire(TEntite& entite)
{
	Chaine_Detruire(entite.NomEntite);
	TabCommunes_Detruire(entite.Communes);
}

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type Entite
bool Entite_Definir(TEntite& entite, const char* nomEntite)
{
	if ((nomEntite == NULL) || (nomEntite[0] == 0)) return false;
	// long longueurNomEntite = (long)strlen(nomEntite);
	// if (longueurNomEntite < /*longueur minimale*/) return false;
	// TODO : test de validité du paramètre nomEntite ; if (/*erreur*/) return false;
	if (!Chaine_Definir(entite.NomEntite, nomEntite)) return false;
	return true;
}

// Fonction de "clonage" des caractéristiques d'une entité de type Entite au sein d'une autre de même type
bool Entite_Copier(TEntite& entite, const TEntite& entiteSource)
{
	return Entite_Definir(entite, entiteSource.NomEntite)
	    && TabCommunes_Copier(entite.Communes, entiteSource.Communes);
}

// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée de type Entite
int Entite_Comparer(const TEntite& entite1, const TEntite& entite2, long modaliteComparaison)
{
	switch(modaliteComparaison)
	{
	case ENTITE_CMP_NOMENTITE:
		{
			int cmpNomEntite = strcmp(entite1.NomEntite, entite2.NomEntite);
			if (cmpNomEntite != 0) return cmpNomEntite;
		}
		return 0;
	}
	return 0; // valeur indiquant par défaut une égalité entre les deux entités, si la modalité de comparaison est erronée
}

// Fonction vérifiant pour l'entité spécifiée de type Entite si ses caractéristiques sont valides
bool Entite_EstValide(const TEntite& entite)
{
	if (entite.NomEntite[0] == 0) return false;
	return true;
}

// Accesseur de NomEntite de l'entité spécifiée de type Entite
const char* Entite_NomEntite(const TEntite& entite)
{
	return entite.NomEntite;
}


///////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type Entite //
///////////////////////////////////////////////////

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités spécifié
void TabEntites_Initialiser(TTabEntites& tableau)
{
	tableau.Nombre = 0; // aucun élément présent dans le tableau
	tableau.Elements = NULL; // pas de tableau de structures actuellement alloué
	tableau.ModaliteTriActuel = -1; // on indique que les éléments du tableau ne sont pas triés actuellement (il n'y en a pas)
}

// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités spécifié
void TabEntites_Detruire(TTabEntites& tableau)
{
	TabEntites_Vider(tableau);
}

// Fonction de "clonage" d'un tableau au sein d'un autre
bool TabEntites_Copier(TTabEntites& tableau, const TTabEntites& tableauSource)
{
	TabEntites_Vider(tableau);
	for (long indice = 0; indice < tableauSource.Nombre; indice++)
	{
		if (!TabEntites_Ajouter(tableau, tableauSource.Elements[indice])) return false;
	}
	tableau.ModaliteTriActuel = tableauSource.ModaliteTriActuel;
	return true;
}

// Fonction qui permet de supprimer tous les éléments du tableau d'entités spécifié
void TabEntites_Vider(TTabEntites& tableau)
{
	if (tableau.Elements != NULL)
	{
		for (long indice = 0; indice < tableau.Nombre; indice++)
		{
			Entite_Detruire(tableau.Elements[indice]);
		}
		free(tableau.Elements);
		tableau.Elements = NULL;
	}
	tableau.Nombre = 0;
	tableau.ModaliteTriActuel = -1;
}

// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités spécifié
bool TabEntites_Ajouter(TTabEntites& tableau, const TEntite& entiteAAjouter)
{
	return TabEntites_Inserer(tableau, entiteAAjouter, tableau.Nombre);
}

// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités spécifié
bool TabEntites_Inserer(TTabEntites& tableau, const TEntite& entiteAAjouter, long indiceInsertion)
{
	if ((indiceInsertion < 0) || (indiceInsertion > tableau.Nombre)) return false; // on peut insérer une entité dans le tableau qu'à un indice d'insertion existant ou juste après le dernier
	if (!Entite_EstValide(entiteAAjouter)) return false; // on ne peut pas ajouter une entité non valide dans le tableau
	for (long modCmp = 0, nbrCmp = Entite_NombreComparaisons(); modCmp < nbrCmp; modCmp++) // on parcourt chaque modalité de comparaison
	{
		if (Entite_EstComparaisonUnicite(modCmp) && (TabEntites_Rechercher(tableau, entiteAAjouter, modCmp) >= 0)) return false; // si, pour une modalité de comparaison correspondant à un critère d'unicité, on retrouve une entité du tableau équivalente à celle à ajouter, on refuse l'ajout
	}
	void* nouvelleAdresse = (tableau.Elements == NULL)
		? malloc((tableau.Nombre + 1) * sizeof(TEntite)) // le + 1 est nécessaire car on désire ajouter une entité de plus dans le tableau
		: realloc(tableau.Elements, (tableau.Nombre + 1) * sizeof(TEntite));
	if (nouvelleAdresse == NULL) return false;
	tableau.Elements = (TEntite*)nouvelleAdresse;
	if (indiceInsertion < tableau.Nombre) memmove(tableau.Elements + (indiceInsertion + 1), tableau.Elements + indiceInsertion, (tableau.Nombre - indiceInsertion) * sizeof(TEntite)); // on fait de la place à la position d'insertion en décallant les éléments qui sont positionnés à cette position d'insertion et au delà, vers leur position suivante respective
	Entite_Initialiser(tableau.Elements[indiceInsertion]); // on initialise la case d'insertion du nouvel élément
	if (!Entite_Copier(tableau.Elements[indiceInsertion], entiteAAjouter)) // si la copie de la nouvelle entité à la position d'insertion ne fonctionne pas ...
	{
		if (indiceInsertion < tableau.Nombre) memmove(tableau.Elements + indiceInsertion, tableau.Elements + (indiceInsertion + 1), (tableau.Nombre - indiceInsertion) * sizeof(TEntite)); // on annule le décallage réalisé précédemment
		return false; // et on indique un échec de l'insertion
	}
	tableau.Nombre++; // on indique que l'on dispose d'un élément de plus dans le tableau
	tableau.ModaliteTriActuel = -1; // le fait d'ajouter un nouvel élément dans le tableau risque de corrompre l'état de tri actuel du tableau ; on indique donc que le tableau n'est (sans doute) plus trié
	return true;
}

// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités spécifié
bool TabEntites_Supprimer(TTabEntites& tableau, long indiceEntite)
{
	if ((indiceEntite < 0) || (indiceEntite >= tableau.Nombre)) return false; // si l'indice de l'entité à supprimer n'est pas valide, on refuse la suppression
	Entite_Detruire(tableau.Elements[indiceEntite]);
	if (indiceEntite < (tableau.Nombre - 1)) memmove(tableau.Elements + indiceEntite, tableau.Elements + (indiceEntite + 1), (tableau.Nombre - indiceEntite - 1) * sizeof(TEntite)); // on décalle tous les éléments situés après celui qui doit être supprimé, d'une position vers la position précédente
	tableau.Nombre--; // on indique que l'on dispose d'un élément de moins dans le tableau
	return true; // remarque : la suppression d'un élément ne modifie pas l'ordonnancement des éléments restants ; donc l'état de tri est préservé
}

// Fonction qui sert de "passerelle" entre la fonction non typée nécessaire aux fonctions qsort, bsearch et lfind, et la fonction typée Entite_Comparer
int TabEntites_ComparerElements(const void* adresseElement1, const void* adresseElement2, const void* contexte)
{
	return Entite_Comparer(*((const TEntite*)adresseElement1), *((const TEntite*)adresseElement2), *((const long*)contexte));
}

// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabEntites_Rechercher(const TTabEntites& tableau, const TEntite& entiteRecherchee, long modaliteComparaison)
{
	if ((modaliteComparaison < 0) || (modaliteComparaison >= Entite_NombreComparaisons())) return -1; // si la modalité de comparaison n'est pas valide, on ne peut pas trouver d'élément
	if (!Entite_EstValide(entiteRecherchee)) return -1; // on ne trouvera pas d'entité non valide dans un tableau qui ne contient que des entités valides
	const TEntite* resultat = (const TEntite*)
		((modaliteComparaison == tableau.ModaliteTriActuel) ? bsearch_c : lfind_c)
		(&entiteRecherchee, tableau.Elements, tableau.Nombre, sizeof(TEntite), TabEntites_ComparerElements, &modaliteComparaison);
	return (resultat != NULL) ? (long)(resultat - tableau.Elements) : -1;
}

// Fonction qui permet de trier les éléments du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabEntites_Trier(TTabEntites& tableau, long modaliteComparaison)
{
	if ((modaliteComparaison < 0) || (modaliteComparaison >= Entite_NombreComparaisons())) return; // inutile d'essayer de trier avec une modalité de comparaison non valide
	if (modaliteComparaison == tableau.ModaliteTriActuel) return; // inutile d'essayer de trier un tableau déjà trié comme demandé
	if (tableau.Nombre >= 2) // il faut au moins deux éléments pour devoir faire quelque chose pour obtenir le tri demandé
	{
		qsort_c(tableau.Elements, tableau.Nombre, sizeof(TEntite), TabEntites_ComparerElements, &modaliteComparaison);
	}
	tableau.ModaliteTriActuel = modaliteComparaison; // le tableau est maintenant trié comme demandé
}

// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités spécifié
long TabEntites_Nombre(const TTabEntites& tableau)
{
	return tableau.Nombre;
}

// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités spécifié
const TEntite& TabEntites_Element(const TTabEntites& tableau, long indiceEntite)
{
	static TEntite entiteParDefaut;
	static bool entiteParDefautInitialisee = false;
	if (!entiteParDefautInitialisee)
	{
		Entite_Initialiser(entiteParDefaut);
		entiteParDefautInitialisee = true;
	}
	return ((indiceEntite >= 0) && (indiceEntite < tableau.Nombre)) ? tableau.Elements[indiceEntite] : entiteParDefaut;
}
