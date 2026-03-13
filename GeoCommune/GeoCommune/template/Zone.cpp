#include "BisConsole.h"
#include "Tableau.h"
#include "Zone.h"

///////////////////////////////////////
// Gestion d'une entité de type Zone //
///////////////////////////////////////

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type Zone
long Zone_NombreComparaisons()
{
	return 1;
}

// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type Zone au sein d'un tableau
bool Zone_EstComparaisonUnicite(long modaliteComparaison)
{
	return (modaliteComparaison == ZONE_CMP_NOMZONE);
}

// Constructeur qui permet d'initialiser les données de l'entité spécifiée de type Zone
void Zone_Initialiser(TZone& entite)
{
	Chaine_Initialiser(entite.NomZone);
	TabReleves_Initialiser(entite.Releves);
}

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée de type Zone
void Zone_Detruire(TZone& entite)
{
	Chaine_Detruire(entite.NomZone);
	TabReleves_Detruire(entite.Releves);
}

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type Zone
bool Zone_Definir(TZone& entite, const char* nomZone)
{
	if ((nomZone == NULL) || (nomZone[0] == 0)) return false;
	// long longueurNomZone = (long)strlen(nomZone);
	// if (longueurNomZone < /*longueur minimale*/) return false;
	// TODO : test de validité du paramètre nomZone ; if (/*erreur*/) return false;
	if (!Chaine_Definir(entite.NomZone, nomZone)) return false;
	return true;
}

// Fonction de "clonage" des caractéristiques d'une entité de type Zone au sein d'une autre de même type
bool Zone_Copier(TZone& entite, const TZone& entiteSource)
{
	return Zone_Definir(entite, entiteSource.NomZone)
	    && TabReleves_Copier(entite.Releves, entiteSource.Releves);
}

// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée de type Zone
int Zone_Comparer(const TZone& entite1, const TZone& entite2, long modaliteComparaison)
{
	switch(modaliteComparaison)
	{
	case ZONE_CMP_NOMZONE:
		{
			int cmpNomZone = strcmp(entite1.NomZone, entite2.NomZone);
			if (cmpNomZone != 0) return cmpNomZone;
		}
		return 0;
	}
	return 0; // valeur indiquant par défaut une égalité entre les deux entités, si la modalité de comparaison est erronée
}

// Fonction vérifiant pour l'entité spécifiée de type Zone si ses caractéristiques sont valides
bool Zone_EstValide(const TZone& entite)
{
	if (entite.NomZone[0] == 0) return false;
	return true;
}

// Accesseur de NomZone de l'entité spécifiée de type Zone
const char* Zone_NomZone(const TZone& entite)
{
	return entite.NomZone;
}


/////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type Zone //
/////////////////////////////////////////////////

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités spécifié
void TabZones_Initialiser(TTabZones& tableau)
{
	tableau.Nombre = 0; // aucun élément présent dans le tableau
	tableau.Elements = NULL; // pas de tableau de structures actuellement alloué
	tableau.ModaliteTriActuel = -1; // on indique que les éléments du tableau ne sont pas triés actuellement (il n'y en a pas)
}

// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités spécifié
void TabZones_Detruire(TTabZones& tableau)
{
	TabZones_Vider(tableau);
}

// Fonction de "clonage" d'un tableau au sein d'un autre
bool TabZones_Copier(TTabZones& tableau, const TTabZones& tableauSource)
{
	TabZones_Vider(tableau);
	for (long indice = 0; indice < tableauSource.Nombre; indice++)
	{
		if (!TabZones_Ajouter(tableau, tableauSource.Elements[indice])) return false;
	}
	tableau.ModaliteTriActuel = tableauSource.ModaliteTriActuel;
	return true;
}

// Fonction qui permet de supprimer tous les éléments du tableau d'entités spécifié
void TabZones_Vider(TTabZones& tableau)
{
	if (tableau.Elements != NULL)
	{
		for (long indice = 0; indice < tableau.Nombre; indice++)
		{
			Zone_Detruire(tableau.Elements[indice]);
		}
		free(tableau.Elements);
		tableau.Elements = NULL;
	}
	tableau.Nombre = 0;
	tableau.ModaliteTriActuel = -1;
}

// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités spécifié
bool TabZones_Ajouter(TTabZones& tableau, const TZone& entiteAAjouter)
{
	return TabZones_Inserer(tableau, entiteAAjouter, tableau.Nombre);
}

// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités spécifié
bool TabZones_Inserer(TTabZones& tableau, const TZone& entiteAAjouter, long indiceInsertion)
{
	if ((indiceInsertion < 0) || (indiceInsertion > tableau.Nombre)) return false; // on peut insérer une entité dans le tableau qu'à un indice d'insertion existant ou juste après le dernier
	if (!Zone_EstValide(entiteAAjouter)) return false; // on ne peut pas ajouter une entité non valide dans le tableau
	for (long modCmp = 0, nbrCmp = Zone_NombreComparaisons(); modCmp < nbrCmp; modCmp++) // on parcourt chaque modalité de comparaison
	{
		if (Zone_EstComparaisonUnicite(modCmp) && (TabZones_Rechercher(tableau, entiteAAjouter, modCmp) >= 0)) return false; // si, pour une modalité de comparaison correspondant à un critère d'unicité, on retrouve une entité du tableau équivalente à celle à ajouter, on refuse l'ajout
	}
	void* nouvelleAdresse = (tableau.Elements == NULL)
		? malloc((tableau.Nombre + 1) * sizeof(TZone)) // le + 1 est nécessaire car on désire ajouter une entité de plus dans le tableau
		: realloc(tableau.Elements, (tableau.Nombre + 1) * sizeof(TZone));
	if (nouvelleAdresse == NULL) return false;
	tableau.Elements = (TZone*)nouvelleAdresse;
	if (indiceInsertion < tableau.Nombre) memmove(tableau.Elements + (indiceInsertion + 1), tableau.Elements + indiceInsertion, (tableau.Nombre - indiceInsertion) * sizeof(TZone)); // on fait de la place à la position d'insertion en décallant les éléments qui sont positionnés à cette position d'insertion et au delà, vers leur position suivante respective
	Zone_Initialiser(tableau.Elements[indiceInsertion]); // on initialise la case d'insertion du nouvel élément
	if (!Zone_Copier(tableau.Elements[indiceInsertion], entiteAAjouter)) // si la copie de la nouvelle entité à la position d'insertion ne fonctionne pas ...
	{
		if (indiceInsertion < tableau.Nombre) memmove(tableau.Elements + indiceInsertion, tableau.Elements + (indiceInsertion + 1), (tableau.Nombre - indiceInsertion) * sizeof(TZone)); // on annule le décallage réalisé précédemment
		return false; // et on indique un échec de l'insertion
	}
	tableau.Nombre++; // on indique que l'on dispose d'un élément de plus dans le tableau
	tableau.ModaliteTriActuel = -1; // le fait d'ajouter un nouvel élément dans le tableau risque de corrompre l'état de tri actuel du tableau ; on indique donc que le tableau n'est (sans doute) plus trié
	return true;
}

// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités spécifié
bool TabZones_Supprimer(TTabZones& tableau, long indiceEntite)
{
	if ((indiceEntite < 0) || (indiceEntite >= tableau.Nombre)) return false; // si l'indice de l'entité à supprimer n'est pas valide, on refuse la suppression
	Zone_Detruire(tableau.Elements[indiceEntite]);
	if (indiceEntite < (tableau.Nombre - 1)) memmove(tableau.Elements + indiceEntite, tableau.Elements + (indiceEntite + 1), (tableau.Nombre - indiceEntite - 1) * sizeof(TZone)); // on décalle tous les éléments situés après celui qui doit être supprimé, d'une position vers la position précédente
	tableau.Nombre--; // on indique que l'on dispose d'un élément de moins dans le tableau
	return true; // remarque : la suppression d'un élément ne modifie pas l'ordonnancement des éléments restants ; donc l'état de tri est préservé
}

// Fonction qui sert de "passerelle" entre la fonction non typée nécessaire aux fonctions qsort, bsearch et lfind, et la fonction typée Zone_Comparer
int TabZones_ComparerElements(const void* adresseElement1, const void* adresseElement2, const void* contexte)
{
	return Zone_Comparer(*((const TZone*)adresseElement1), *((const TZone*)adresseElement2), *((const long*)contexte));
}

// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabZones_Rechercher(const TTabZones& tableau, const TZone& entiteRecherchee, long modaliteComparaison)
{
	if ((modaliteComparaison < 0) || (modaliteComparaison >= Zone_NombreComparaisons())) return -1; // si la modalité de comparaison n'est pas valide, on ne peut pas trouver d'élément
	if (!Zone_EstValide(entiteRecherchee)) return -1; // on ne trouvera pas d'entité non valide dans un tableau qui ne contient que des entités valides
	const TZone* resultat = (const TZone*)
		((modaliteComparaison == tableau.ModaliteTriActuel) ? bsearch_c : lfind_c)
		(&entiteRecherchee, tableau.Elements, tableau.Nombre, sizeof(TZone), TabZones_ComparerElements, &modaliteComparaison);
	return (resultat != NULL) ? (long)(resultat - tableau.Elements) : -1;
}

// Fonction qui permet de trier les éléments du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabZones_Trier(TTabZones& tableau, long modaliteComparaison)
{
	if ((modaliteComparaison < 0) || (modaliteComparaison >= Zone_NombreComparaisons())) return; // inutile d'essayer de trier avec une modalité de comparaison non valide
	if (modaliteComparaison == tableau.ModaliteTriActuel) return; // inutile d'essayer de trier un tableau déjà trié comme demandé
	if (tableau.Nombre >= 2) // il faut au moins deux éléments pour devoir faire quelque chose pour obtenir le tri demandé
	{
		qsort_c(tableau.Elements, tableau.Nombre, sizeof(TZone), TabZones_ComparerElements, &modaliteComparaison);
	}
	tableau.ModaliteTriActuel = modaliteComparaison; // le tableau est maintenant trié comme demandé
}

// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités spécifié
long TabZones_Nombre(const TTabZones& tableau)
{
	return tableau.Nombre;
}

// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités spécifié
const TZone& TabZones_Element(const TTabZones& tableau, long indiceEntite)
{
	static TZone entiteParDefaut;
	static bool entiteParDefautInitialisee = false;
	if (!entiteParDefautInitialisee)
	{
		Zone_Initialiser(entiteParDefaut);
		entiteParDefautInitialisee = true;
	}
	return ((indiceEntite >= 0) && (indiceEntite < tableau.Nombre)) ? tableau.Elements[indiceEntite] : entiteParDefaut;
}
