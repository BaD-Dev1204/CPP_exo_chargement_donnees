#include "BisConsole.h"
#include "Tableau.h"
#include "Officier.h"

////////////////////////////
// Gestion d'une officier //
////////////////////////////

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type officier
long Officier_NombreComparaisons()
{
	return 2;
}


// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type officier au sein d'un tableau
bool Officier_EstComparaisonUnicite(long modaliteComparaison)
{
	return (modaliteComparaison == Officier_CMP_PAR_NOM);
}


// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Officier_Initialiser(TOfficier& entite)
{
	Chaine_Initialiser(entite.Nom);
	TabSpecialisations_Initialiser(entite.SpecialisationsSpecifiques);
}


// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Officier_Detruire(TOfficier& entite)
{
	Chaine_Detruire(entite.Nom);
	TabSpecialisations_Detruire(entite.SpecialisationsSpecifiques);
}

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type officier
bool Officier_Definir(TOfficier& entite, const char* nom/*, short numerateurFP, short denominateurFP*/)
{
	if ((nom == NULL) || (nom[0] == 0)) return false;
	long longueurNom = strlen(nom);
	if (longueurNom < LONGUEUR_MINIMALE_NOM_Officier) return false;
	if (!Chaine_Definir(entite.Nom, nom, longueurNom)) return false;
	return true;
}

// Fonction de "clonage" des caractéristiques d'une entité au sein d'une autre
bool Officier_Copier(TOfficier& entite, const TOfficier& entiteSource)
{
	return Officier_Definir(entite, entiteSource.Nom)
		&& TabSpecialisations_Copier(entite.SpecialisationsSpecifiques, entiteSource.SpecialisationsSpecifiques);
}

// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée
int Officier_Comparer(const TOfficier& entite1, const TOfficier& entite2, long modaliteComparaison)
{
	switch (modaliteComparaison)
	{
	case Officier_CMP_PAR_NOM:
		return stricmp(entite1.Nom, entite2.Nom); // utilisation du retour de la fonction "standard" de comparaison sans distinction minuscule/majuscule du C (attention les caractères accentués ne sont pas pris "correctement" en charge par les fonctions de comparaison de C)
	}
	return 0; // valeur indiquant par défaut une égalité entre les deux entités, si la modalité de comparaison est erronée
}

// Fonction vérifiant si l'entité spécifiée si ses caractéristiques sont valides
bool Officier_EstValide(const TOfficier& entite)
{
	return (entite.Nom[0] != 0);

}


// Accesseur du nom de l'entité spécifiée de type officier
const char* Officier_Nom(const TOfficier& entite)
{
	return entite.Nom;
}


//////////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type TOfficier //
//////////////////////////////////////////////////////

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités spécifié
void TabOfficiers_Initialiser(TTabOfficiers& tableau)
{
	tableau.Nombre = 0; // aucun élément présent dans le tableau
	tableau.Elements = NULL; // pas de tableau de structures actuellement alloué
	tableau.ModaliteTriActuel = -1; // on indique que les éléments du tableau ne sont pas triés actuellement (il n'y en a pas)
}


// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités spécifié
void TabOfficiers_Detruire(TTabOfficiers& tableau)
{
	TabOfficiers_Vider(tableau);
}


// Fonction de "clonage" d'un tableau au sein d'un autre
bool TabOfficiers_Copier(TTabOfficiers& tableau, const TTabOfficiers& tableauSource)
{
	TabOfficiers_Vider(tableau);
	for (long indice = 0; indice < tableauSource.Nombre; indice++)
	{
		if (!TabOfficiers_Ajouter(tableau, tableauSource.Elements[indice])) return false;
	}
	tableau.ModaliteTriActuel = tableauSource.ModaliteTriActuel;
	return true;
}

// Fonction qui permet de supprimer tous les éléments du tableau d'entités spécifié
void TabOfficiers_Vider(TTabOfficiers& tableau)
{
	if (tableau.Elements != NULL)
	{
		for (long indice = 0; indice < tableau.Nombre; indice++)
		{
			Officier_Detruire(tableau.Elements[indice]);
		}
		free(tableau.Elements);
		tableau.Elements = NULL;
	}
	tableau.Nombre = 0;
	tableau.ModaliteTriActuel = -1;
}


// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités spécifié
bool TabOfficiers_Ajouter(TTabOfficiers& tableau, const TOfficier& entiteAAjouter)
{
	return TabOfficiers_Inserer(tableau, entiteAAjouter, tableau.Nombre);
}


// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités spécifié
bool TabOfficiers_Inserer(TTabOfficiers& tableau, const TOfficier& entiteAAjouter, long indiceInsertion)
{
	if ((indiceInsertion < 0) || (indiceInsertion > tableau.Nombre)) return false; // on peut insérer une entité dans le tableau qu'à un indice d'insertion existant ou juste après le dernier
	if (!Officier_EstValide(entiteAAjouter)) return false; // on ne peut pas ajouter une entité non valide dans le tableau
	for (long modCmp = 0, nbrCmp = Officier_NombreComparaisons(); modCmp < nbrCmp; modCmp++) // on parcourt chaque modalité de comparaison
	{
		if (Officier_EstComparaisonUnicite(modCmp) && (TabOfficiers_Rechercher(tableau, entiteAAjouter, modCmp) >= 0)) return false; // si, pour une modalité de comparaison correspondant à un critère d'unicité, on retrouve une entité du tableau équivalente à celle à ajouter, on refuse l'ajout
	}
	void* nouvelleAdresse = (tableau.Elements == NULL)
		? malloc((tableau.Nombre + 1) * sizeof(TOfficier)) // le + 1 est nécessaire car on désire ajouter une entité de plus dans le tableau
		: realloc(tableau.Elements, (tableau.Nombre + 1) * sizeof(TOfficier));
	if (nouvelleAdresse == NULL) return false;
	tableau.Elements = (TOfficier*)nouvelleAdresse;
	if (indiceInsertion < tableau.Nombre) memmove(tableau.Elements + (indiceInsertion + 1), tableau.Elements + indiceInsertion, (tableau.Nombre - indiceInsertion) * sizeof(TOfficier)); // on fait de la place à la position d'insertion en décallant les éléments qui sont positionnés à cette position d'insertion et au delà, vers leur position suivante respective
	Officier_Initialiser(tableau.Elements[indiceInsertion]); // on initialise la case d'insertion du nouvel élément
	if (!Officier_Copier(tableau.Elements[indiceInsertion], entiteAAjouter)) // si la copie de la nouvelle entité à la position d'insertion ne fonctionne pas ...
	{
		if (indiceInsertion < tableau.Nombre) memmove(tableau.Elements + indiceInsertion, tableau.Elements + (indiceInsertion + 1), (tableau.Nombre - indiceInsertion) * sizeof(TOfficier)); // on annule le décallage réalisé précédemment
		return false; // et on indique un échec de l'insertion
	}
	tableau.Nombre++; // on indique que l'on dispose d'un élément de plus dans le tableau
	tableau.ModaliteTriActuel = -1; // le fait d'ajouter un nouvel élément dans le tableau risque de corrompre l'état de tri actuel du tableau ; on indique donc que le tableau n'est (sans doute) plus trié
	return true;
}


// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités spécifié
bool TabOfficiers_Supprimer(TTabOfficiers& tableau, long indiceEntite)
{
	if ((indiceEntite < 0) || (indiceEntite >= tableau.Nombre)) return false; // si l'indice de l'entité à supprimer n'est pas valide, on refuse la suppression
	Officier_Detruire(tableau.Elements[indiceEntite]);
	if (indiceEntite < (tableau.Nombre - 1)) memmove(tableau.Elements + indiceEntite, tableau.Elements + (indiceEntite + 1), (tableau.Nombre - indiceEntite - 1) * sizeof(TOfficier)); // on décalle tous les éléments situés après celui qui doit être supprimé, d'une position vers la position précédente
	tableau.Nombre--; // on indique que l'on dispose d'un élément de moins dans le tableau
	return true; // remarque : la suppression d'un élément ne modifie pas l'ordonnancement des éléments restants ; donc l'état de tri est préservé
}

// Fonction qui sert de "passerelle" entre la fonction non typée nécessaire aux fonctions qsort, bsearch et lfind, et la fonction typée Officier_Comparer
int TabOfficiers_ComparerElements(const void* adresseElement1, const void* adresseElement2, const void* contexte)
{
	return Officier_Comparer(*((const TOfficier*)adresseElement1), *((const TOfficier*)adresseElement2), *((const long*)contexte));
}


// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabOfficiers_Rechercher(const TTabOfficiers& tableau, const TOfficier& entiteRecherchee, long modaliteComparaison)
{
	if ((modaliteComparaison < 0) || (modaliteComparaison >= Officier_NombreComparaisons())) return -1; // si la modalité de comparaison n'est pas valide, on ne peut pas trouver d'élément
	if (!Officier_EstValide(entiteRecherchee)) return -1; // on ne trouvera pas d'entité non valide dans un tableau qui ne contient que des entités valides
	const TOfficier* resultat = (const TOfficier*)
		((modaliteComparaison == tableau.ModaliteTriActuel) ? bsearch_c : lfind_c)
		(&entiteRecherchee, tableau.Elements, tableau.Nombre, sizeof(TOfficier), TabOfficiers_ComparerElements, &modaliteComparaison);
	return (resultat != NULL) ? resultat - tableau.Elements : -1;
	/*
	if (modaliteComparaison == tableau.ModaliteTriActuel)
	{
		const TOfficier* resultat = (const TOfficier*)bsearch(&entiteRecherchee, tableau.Elements, tableau.Nombre, sizeof(TOfficier), TabOfficiers_ComparerElements, &modaliteComparaison);
		return (resultat != NULL) ? resultat - tableau.Elements : -1;
	}
	else
	{
		const TOfficier* resultat = (const TOfficier*)lfind(&entiteRecherchee, tableau.Elements, tableau.Nombre, sizeof(TOfficier), TabOfficiers_ComparerElements, &modaliteComparaison);
		return (resultat != NULL) ? resultat - tableau.Elements : -1;
	}
	*/
}


// Fonction qui permet de trier les éléments du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabOfficiers_Trier(TTabOfficiers& tableau, long modaliteComparaison)
{
	if ((modaliteComparaison < 0) || (modaliteComparaison >= Officier_NombreComparaisons())) return; // inutile d'essayer de trier avec une modalité de comparaison non valide
	if (modaliteComparaison == tableau.ModaliteTriActuel) return; // inutile d'essayer de trier un tableau déjà trié comme demandé
	if (tableau.Nombre >= 2) // il faut au moins deux éléments pour devoir faire quelque chose pour obtenir le tri demandé
	{
		qsort_c(tableau.Elements, tableau.Nombre, sizeof(TOfficier), TabOfficiers_ComparerElements, &modaliteComparaison);
	}
	tableau.ModaliteTriActuel = modaliteComparaison; // le tableau est maintenant trié comme demandé
}


// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités spécifié
long TabOfficiers_Nombre(const TTabOfficiers& tableau)
{
	return tableau.Nombre;
}


// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités spécifié
const TOfficier& TabOfficiers_Element(const TTabOfficiers& tableau, long indiceEntite)
{
	static TOfficier entiteParDefaut;
	static bool entiteParDefautInitialisee = false;
	if (!entiteParDefautInitialisee)
	{
		Officier_Initialiser(entiteParDefaut);
		entiteParDefautInitialisee = true;
	}
	return ((indiceEntite >= 0) && (indiceEntite < tableau.Nombre)) ? tableau.Elements[indiceEntite] : entiteParDefaut;
}
