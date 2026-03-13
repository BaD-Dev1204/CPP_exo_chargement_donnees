#include "BisConsole.h"
#include "Tableau.h"
#include "RecompenseActeur.h"

////////////////////////////
// Gestion d'une récompenseActeur //
////////////////////////////

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type récompenseActeur
long RecompenseActeur_NombreComparaisons()
{
	return 2;
}


// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type récompenseActeur au sein d'un tableau
bool RecompenseActeur_EstComparaisonUnicite(long modaliteComparaison)
{
	return (modaliteComparaison == RecompenseActeur_CMP_PAR_NOM);
}


// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void RecompenseActeur_Initialiser(TRecompenseActeur& entite)
{
	Chaine_Initialiser(entite.NomRecompense);
	Chaine_Initialiser(entite.NomActeur);

}


// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void RecompenseActeur_Detruire(TRecompenseActeur& entite)
{
	Chaine_Detruire(entite.NomRecompense);
	Chaine_Detruire(entite.NomActeur);
}

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type récompenseActeur
bool RecompenseActeur_Definir(TRecompenseActeur& entite, const char* nomRecompense, const char* nomActeur)
{
	if ((nomRecompense == NULL) || (nomRecompense[0] == 0)) return false;
	long longueurNomRecompense = strlen(nomRecompense);
	if (longueurNomRecompense < LONGUEUR_MINIMALE_NOM_RecompenseActeur) return false;
	if (!Chaine_Definir(entite.NomRecompense, nomRecompense, longueurNomRecompense)) return false;
	if ((nomActeur == NULL) || (nomActeur[0] == 0)) return false;
	long longueurNomActeur = strlen(nomActeur);
	if (longueurNomActeur < LONGUEUR_MINIMALE_NOM_RecompenseActeur) return false;
	if (!Chaine_Definir(entite.NomActeur, nomActeur, longueurNomActeur)) return false;
	return true;
}

// Fonction de "clonage" des caractéristiques d'une entité au sein d'une autre
bool RecompenseActeur_Copier(TRecompenseActeur& entite, const TRecompenseActeur& entiteSource)
{
	return RecompenseActeur_Definir(entite, entiteSource.NomRecompense, entiteSource.NomActeur);
}

// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée
int RecompenseActeur_Comparer(const TRecompenseActeur& entite1, const TRecompenseActeur& entite2, long modaliteComparaison)
{
	switch (modaliteComparaison)
	{
	case RecompenseActeur_CMP_PAR_NOM:
		return stricmp(entite1.NomRecompense, entite2.NomRecompense); // utilisation du retour de la fonction "standard" de comparaison sans distinction minuscule/majuscule du C (attention les caractères accentués ne sont pas pris "correctement" en charge par les fonctions de comparaison de C)
	}
	return 0; // valeur indiquant par défaut une égalité entre les deux entités, si la modalité de comparaison est erronée
}

// Fonction vérifiant si l'entité spécifiée si ses caractéristiques sont valides
bool RecompenseActeur_EstValide(const TRecompenseActeur& entite)
{
	return (entite.NomRecompense[0] != 0)
		&& (entite.NomActeur[0] != 0);
}


// Accesseur du nom de l'entité spécifiée de type récompenseActeur
const char* RecompenseActeur_NomRecompense(const TRecompenseActeur& entite)
{
	return entite.NomRecompense;
}

// Accesseur du nom de l'entité spécifiée de type récompenseActeur
const char* RecompenseActeur_NomActeur(const TRecompenseActeur& entite)
{
	return entite.NomActeur;
}

//////////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type TRecompenseActeur //
//////////////////////////////////////////////////////

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités spécifié
void TabRecompensesActeurs_Initialiser(TTabRecompensesActeurs& tableau)
{
	tableau.Nombre = 0; // aucun élément présent dans le tableau
	tableau.Elements = NULL; // pas de tableau de structures actuellement alloué
	tableau.ModaliteTriActuel = -1; // on indique que les éléments du tableau ne sont pas triés actuellement (il n'y en a pas)
}


// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités spécifié
void TabRecompensesActeurs_Detruire(TTabRecompensesActeurs& tableau)
{
	TabRecompensesActeurs_Vider(tableau);
}


// Fonction de "clonage" d'un tableau au sein d'un autre
bool TabRecompensesActeurs_Copier(TTabRecompensesActeurs& tableau, const TTabRecompensesActeurs& tableauSource)
{
	TabRecompensesActeurs_Vider(tableau);
	for (long indice = 0; indice < tableauSource.Nombre; indice++)
	{
		if (!TabRecompensesActeurs_Ajouter(tableau, tableauSource.Elements[indice])) return false;
	}
	tableau.ModaliteTriActuel = tableauSource.ModaliteTriActuel;
	return true;
}

// Fonction qui permet de supprimer tous les éléments du tableau d'entités spécifié
void TabRecompensesActeurs_Vider(TTabRecompensesActeurs& tableau)
{
	if (tableau.Elements != NULL)
	{
		for (long indice = 0; indice < tableau.Nombre; indice++)
		{
			RecompenseActeur_Detruire(tableau.Elements[indice]);
		}
		free(tableau.Elements);
		tableau.Elements = NULL;
	}
	tableau.Nombre = 0;
	tableau.ModaliteTriActuel = -1;
}


// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités spécifié
bool TabRecompensesActeurs_Ajouter(TTabRecompensesActeurs& tableau, const TRecompenseActeur& entiteAAjouter)
{
	return TabRecompensesActeurs_Inserer(tableau, entiteAAjouter, tableau.Nombre);
}


// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités spécifié
bool TabRecompensesActeurs_Inserer(TTabRecompensesActeurs& tableau, const TRecompenseActeur& entiteAAjouter, long indiceInsertion)
{
	if ((indiceInsertion < 0) || (indiceInsertion > tableau.Nombre)) return false; // on peut insérer une entité dans le tableau qu'à un indice d'insertion existant ou juste après le dernier
	if (!RecompenseActeur_EstValide(entiteAAjouter)) return false; // on ne peut pas ajouter une entité non valide dans le tableau
	for (long modCmp = 0, nbrCmp = RecompenseActeur_NombreComparaisons(); modCmp < nbrCmp; modCmp++) // on parcourt chaque modalité de comparaison
	{
		if (RecompenseActeur_EstComparaisonUnicite(modCmp) && (TabRecompensesActeurs_Rechercher(tableau, entiteAAjouter, modCmp) >= 0)) return false; // si, pour une modalité de comparaison correspondant à un critère d'unicité, on retrouve une entité du tableau équivalente à celle à ajouter, on refuse l'ajout
	}
	void* nouvelleAdresse = (tableau.Elements == NULL)
		? malloc((tableau.Nombre + 1) * sizeof(TRecompenseActeur)) // le + 1 est nécessaire car on désire ajouter une entité de plus dans le tableau
		: realloc(tableau.Elements, (tableau.Nombre + 1) * sizeof(TRecompenseActeur));
	if (nouvelleAdresse == NULL) return false;
	tableau.Elements = (TRecompenseActeur*)nouvelleAdresse;
	if (indiceInsertion < tableau.Nombre) memmove(tableau.Elements + (indiceInsertion + 1), tableau.Elements + indiceInsertion, (tableau.Nombre - indiceInsertion) * sizeof(TRecompenseActeur)); // on fait de la place à la position d'insertion en décallant les éléments qui sont positionnés à cette position d'insertion et au delà, vers leur position suivante respective
	RecompenseActeur_Initialiser(tableau.Elements[indiceInsertion]); // on initialise la case d'insertion du nouvel élément
	if (!RecompenseActeur_Copier(tableau.Elements[indiceInsertion], entiteAAjouter)) // si la copie de la nouvelle entité à la position d'insertion ne fonctionne pas ...
	{
		if (indiceInsertion < tableau.Nombre) memmove(tableau.Elements + indiceInsertion, tableau.Elements + (indiceInsertion + 1), (tableau.Nombre - indiceInsertion) * sizeof(TRecompenseActeur)); // on annule le décallage réalisé précédemment
		return false; // et on indique un échec de l'insertion
	}
	tableau.Nombre++; // on indique que l'on dispose d'un élément de plus dans le tableau
	tableau.ModaliteTriActuel = -1; // le fait d'ajouter un nouvel élément dans le tableau risque de corrompre l'état de tri actuel du tableau ; on indique donc que le tableau n'est (sans doute) plus trié
	return true;
}


// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités spécifié
bool TabRecompensesActeurs_Supprimer(TTabRecompensesActeurs& tableau, long indiceEntite)
{
	if ((indiceEntite < 0) || (indiceEntite >= tableau.Nombre)) return false; // si l'indice de l'entité à supprimer n'est pas valide, on refuse la suppression
	RecompenseActeur_Detruire(tableau.Elements[indiceEntite]);
	if (indiceEntite < (tableau.Nombre - 1)) memmove(tableau.Elements + indiceEntite, tableau.Elements + (indiceEntite + 1), (tableau.Nombre - indiceEntite - 1) * sizeof(TRecompenseActeur)); // on décalle tous les éléments situés après celui qui doit être supprimé, d'une position vers la position précédente
	tableau.Nombre--; // on indique que l'on dispose d'un élément de moins dans le tableau
	return true; // remarque : la suppression d'un élément ne modifie pas l'ordonnancement des éléments restants ; donc l'état de tri est préservé
}

// Fonction qui sert de "passerelle" entre la fonction non typée nécessaire aux fonctions qsort, bsearch et lfind, et la fonction typée RecompenseActeur_Comparer
int TabRecompensesActeurs_ComparerElements(const void* adresseElement1, const void* adresseElement2, const void* contexte)
{
	return RecompenseActeur_Comparer(*((const TRecompenseActeur*)adresseElement1), *((const TRecompenseActeur*)adresseElement2), *((const long*)contexte));
}


// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabRecompensesActeurs_Rechercher(const TTabRecompensesActeurs& tableau, const TRecompenseActeur& entiteRecherchee, long modaliteComparaison)
{
	if ((modaliteComparaison < 0) || (modaliteComparaison >= RecompenseActeur_NombreComparaisons())) return -1; // si la modalité de comparaison n'est pas valide, on ne peut pas trouver d'élément
	if (!RecompenseActeur_EstValide(entiteRecherchee)) return -1; // on ne trouvera pas d'entité non valide dans un tableau qui ne contient que des entités valides
	const TRecompenseActeur* resultat = (const TRecompenseActeur*)
		((modaliteComparaison == tableau.ModaliteTriActuel) ? bsearch_c : lfind_c)
		(&entiteRecherchee, tableau.Elements, tableau.Nombre, sizeof(TRecompenseActeur), TabRecompensesActeurs_ComparerElements, &modaliteComparaison);
	return (resultat != NULL) ? resultat - tableau.Elements : -1;
	/*
	if (modaliteComparaison == tableau.ModaliteTriActuel)
	{
		const TRecompenseActeur* resultat = (const TRecompenseActeur*)bsearch(&entiteRecherchee, tableau.Elements, tableau.Nombre, sizeof(TRecompenseActeur), TabRecompensesActeurs_ComparerElements, &modaliteComparaison);
		return (resultat != NULL) ? resultat - tableau.Elements : -1;
	}
	else
	{
		const TRecompenseActeur* resultat = (const TRecompenseActeur*)lfind(&entiteRecherchee, tableau.Elements, tableau.Nombre, sizeof(TRecompenseActeur), TabRecompensesActeurs_ComparerElements, &modaliteComparaison);
		return (resultat != NULL) ? resultat - tableau.Elements : -1;
	}
	*/
}


// Fonction qui permet de trier les éléments du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabRecompensesActeurs_Trier(TTabRecompensesActeurs& tableau, long modaliteComparaison)
{
	if ((modaliteComparaison < 0) || (modaliteComparaison >= RecompenseActeur_NombreComparaisons())) return; // inutile d'essayer de trier avec une modalité de comparaison non valide
	if (modaliteComparaison == tableau.ModaliteTriActuel) return; // inutile d'essayer de trier un tableau déjà trié comme demandé
	if (tableau.Nombre >= 2) // il faut au moins deux éléments pour devoir faire quelque chose pour obtenir le tri demandé
	{
		qsort_c(tableau.Elements, tableau.Nombre, sizeof(TRecompenseActeur), TabRecompensesActeurs_ComparerElements, &modaliteComparaison);
	}
	tableau.ModaliteTriActuel = modaliteComparaison; // le tableau est maintenant trié comme demandé
}


// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités spécifié
long TabRecompensesActeurs_Nombre(const TTabRecompensesActeurs& tableau)
{
	return tableau.Nombre;
}


// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités spécifié
const TRecompenseActeur& TabRecompensesActeurs_Element(const TTabRecompensesActeurs& tableau, long indiceEntite)
{
	static TRecompenseActeur entiteParDefaut;
	static bool entiteParDefautInitialisee = false;
	if (!entiteParDefautInitialisee)
	{
		RecompenseActeur_Initialiser(entiteParDefaut);
		entiteParDefautInitialisee = true;
	}
	return ((indiceEntite >= 0) && (indiceEntite < tableau.Nombre)) ? tableau.Elements[indiceEntite] : entiteParDefaut;
}
