#include "BisConsole.h"
#include "Tableau.h"
#include "Competence.h"

////////////////////////////
// Gestion d'une créature //
////////////////////////////

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type créature
long Competence_NombreComparaisons()
{
	return 2;
}


// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type créature au sein d'un tableau
bool Competence_EstComparaisonUnicite(long modaliteComparaison)
{
	return (modaliteComparaison == Competence_CMP_PAR_NOM);
}


// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Competence_Initialiser(TCompetence& entite)
{
	Chaine_Initialiser(entite.Nom);
	TabGrades_Initialiser(entite.GradesSpecifiques);
}


// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Competence_Detruire(TCompetence& entite)
{
	Chaine_Detruire(entite.Nom);
	TabGrades_Detruire(entite.GradesSpecifiques);
}

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type créature
bool Competence_Definir(TCompetence& entite, const char* nom/*, short numerateurFP, short denominateurFP*/)
{
	if ((nom == NULL) || (nom[0] == 0)) return false;
	long longueurNom = strlen(nom);
	if (longueurNom < LONGUEUR_MINIMALE_NOM_Competence) return false;
	if (!Chaine_Definir(entite.Nom, nom, longueurNom)) return false;
	return true;
}

// Fonction de "clonage" des caractéristiques d'une entité au sein d'une autre
bool Competence_Copier(TCompetence& entite, const TCompetence& entiteSource)
{
	return Competence_Definir(entite, entiteSource.Nom)
		&& TabGrades_Copier(entite.GradesSpecifiques, entiteSource.GradesSpecifiques);
}

// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée
int Competence_Comparer(const TCompetence& entite1, const TCompetence& entite2, long modaliteComparaison)
{
	switch (modaliteComparaison)
	{
	case Competence_CMP_PAR_NOM:
		return stricmp(entite1.Nom, entite2.Nom); // utilisation du retour de la fonction "standard" de comparaison sans distinction minuscule/majuscule du C (attention les caractères accentués ne sont pas pris "correctement" en charge par les fonctions de comparaison de C)
	}
	return 0; // valeur indiquant par défaut une égalité entre les deux entités, si la modalité de comparaison est erronée
}

// Fonction vérifiant si l'entité spécifiée si ses caractéristiques sont valides
bool Competence_EstValide(const TCompetence& entite)
{
	return (entite.Nom[0] != 0);
}


// Accesseur du nom de l'entité spécifiée de type créature
const char* Competence_Nom(const TCompetence& entite)
{
	return entite.Nom;
}

//////////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type TCompetence //
//////////////////////////////////////////////////////

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités spécifié
void TabCompetences_Initialiser(TTabCompetences& tableau)
{
	tableau.Nombre = 0; // aucun élément présent dans le tableau
	tableau.Elements = NULL; // pas de tableau de structures actuellement alloué
	tableau.ModaliteTriActuel = -1; // on indique que les éléments du tableau ne sont pas triés actuellement (il n'y en a pas)
}


// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités spécifié
void TabCompetences_Detruire(TTabCompetences& tableau)
{
	TabCompetences_Vider(tableau);
}


// Fonction de "clonage" d'un tableau au sein d'un autre
bool TabCompetences_Copier(TTabCompetences& tableau, const TTabCompetences& tableauSource)
{
	TabCompetences_Vider(tableau);
	for (long indice = 0; indice < tableauSource.Nombre; indice++)
	{
		if (!TabCompetences_Ajouter(tableau, tableauSource.Elements[indice])) return false;
	}
	tableau.ModaliteTriActuel = tableauSource.ModaliteTriActuel;
	return true;
}

// Fonction qui permet de supprimer tous les éléments du tableau d'entités spécifié
void TabCompetences_Vider(TTabCompetences& tableau)
{
	if (tableau.Elements != NULL)
	{
		for (long indice = 0; indice < tableau.Nombre; indice++)
		{
			Competence_Detruire(tableau.Elements[indice]);
		}
		free(tableau.Elements);
		tableau.Elements = NULL;
	}
	tableau.Nombre = 0;
	tableau.ModaliteTriActuel = -1;
}


// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités spécifié
bool TabCompetences_Ajouter(TTabCompetences& tableau, const TCompetence& entiteAAjouter)
{
	return TabCompetences_Inserer(tableau, entiteAAjouter, tableau.Nombre);
}


// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités spécifié
bool TabCompetences_Inserer(TTabCompetences& tableau, const TCompetence& entiteAAjouter, long indiceInsertion)
{
	if ((indiceInsertion < 0) || (indiceInsertion > tableau.Nombre)) return false; // on peut insérer une entité dans le tableau qu'à un indice d'insertion existant ou juste après le dernier
	if (!Competence_EstValide(entiteAAjouter)) return false; // on ne peut pas ajouter une entité non valide dans le tableau
	for (long modCmp = 0, nbrCmp = Competence_NombreComparaisons(); modCmp < nbrCmp; modCmp++) // on parcourt chaque modalité de comparaison
	{
		if (Competence_EstComparaisonUnicite(modCmp) && (TabCompetences_Rechercher(tableau, entiteAAjouter, modCmp) >= 0)) return false; // si, pour une modalité de comparaison correspondant à un critère d'unicité, on retrouve une entité du tableau équivalente à celle à ajouter, on refuse l'ajout
	}
	void* nouvelleAdresse = (tableau.Elements == NULL)
		? malloc((tableau.Nombre + 1) * sizeof(TCompetence)) // le + 1 est nécessaire car on désire ajouter une entité de plus dans le tableau
		: realloc(tableau.Elements, (tableau.Nombre + 1) * sizeof(TCompetence));
	if (nouvelleAdresse == NULL) return false;
	tableau.Elements = (TCompetence*)nouvelleAdresse;
	if (indiceInsertion < tableau.Nombre) memmove(tableau.Elements + (indiceInsertion + 1), tableau.Elements + indiceInsertion, (tableau.Nombre - indiceInsertion) * sizeof(TCompetence)); // on fait de la place à la position d'insertion en décallant les éléments qui sont positionnés à cette position d'insertion et au delà, vers leur position suivante respective
	Competence_Initialiser(tableau.Elements[indiceInsertion]); // on initialise la case d'insertion du nouvel élément
	if (!Competence_Copier(tableau.Elements[indiceInsertion], entiteAAjouter)) // si la copie de la nouvelle entité à la position d'insertion ne fonctionne pas ...
	{
		if (indiceInsertion < tableau.Nombre) memmove(tableau.Elements + indiceInsertion, tableau.Elements + (indiceInsertion + 1), (tableau.Nombre - indiceInsertion) * sizeof(TCompetence)); // on annule le décallage réalisé précédemment
		return false; // et on indique un échec de l'insertion
	}
	tableau.Nombre++; // on indique que l'on dispose d'un élément de plus dans le tableau
	tableau.ModaliteTriActuel = -1; // le fait d'ajouter un nouvel élément dans le tableau risque de corrompre l'état de tri actuel du tableau ; on indique donc que le tableau n'est (sans doute) plus trié
	return true;
}


// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités spécifié
bool TabCompetences_Supprimer(TTabCompetences& tableau, long indiceEntite)
{
	if ((indiceEntite < 0) || (indiceEntite >= tableau.Nombre)) return false; // si l'indice de l'entité à supprimer n'est pas valide, on refuse la suppression
	Competence_Detruire(tableau.Elements[indiceEntite]);
	if (indiceEntite < (tableau.Nombre - 1)) memmove(tableau.Elements + indiceEntite, tableau.Elements + (indiceEntite + 1), (tableau.Nombre - indiceEntite - 1) * sizeof(TCompetence)); // on décalle tous les éléments situés après celui qui doit être supprimé, d'une position vers la position précédente
	tableau.Nombre--; // on indique que l'on dispose d'un élément de moins dans le tableau
	return true; // remarque : la suppression d'un élément ne modifie pas l'ordonnancement des éléments restants ; donc l'état de tri est préservé
}

// Fonction qui sert de "passerelle" entre la fonction non typée nécessaire aux fonctions qsort, bsearch et lfind, et la fonction typée Competence_Comparer
int TabCompetences_ComparerElements(const void* adresseElement1, const void* adresseElement2, const void* contexte)
{
	return Competence_Comparer(*((const TCompetence*)adresseElement1), *((const TCompetence*)adresseElement2), *((const long*)contexte));
}


// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabCompetences_Rechercher(const TTabCompetences& tableau, const TCompetence& entiteRecherchee, long modaliteComparaison)
{
	if ((modaliteComparaison < 0) || (modaliteComparaison >= Competence_NombreComparaisons())) return -1; // si la modalité de comparaison n'est pas valide, on ne peut pas trouver d'élément
	if (!Competence_EstValide(entiteRecherchee)) return -1; // on ne trouvera pas d'entité non valide dans un tableau qui ne contient que des entités valides
	const TCompetence* resultat = (const TCompetence*)
		((modaliteComparaison == tableau.ModaliteTriActuel) ? bsearch_c : lfind_c)
		(&entiteRecherchee, tableau.Elements, tableau.Nombre, sizeof(TCompetence), TabCompetences_ComparerElements, &modaliteComparaison);
	return (resultat != NULL) ? resultat - tableau.Elements : -1;
	/*
	if (modaliteComparaison == tableau.ModaliteTriActuel)
	{
		const TCompetence* resultat = (const TCompetence*)bsearch(&entiteRecherchee, tableau.Elements, tableau.Nombre, sizeof(TCompetence), TabCompetences_ComparerElements, &modaliteComparaison);
		return (resultat != NULL) ? resultat - tableau.Elements : -1;
	}
	else
	{
		const TCompetence* resultat = (const TCompetence*)lfind(&entiteRecherchee, tableau.Elements, tableau.Nombre, sizeof(TCompetence), TabCompetences_ComparerElements, &modaliteComparaison);
		return (resultat != NULL) ? resultat - tableau.Elements : -1;
	}
	*/
}


// Fonction qui permet de trier les éléments du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabCompetences_Trier(TTabCompetences& tableau, long modaliteComparaison)
{
	if ((modaliteComparaison < 0) || (modaliteComparaison >= Competence_NombreComparaisons())) return; // inutile d'essayer de trier avec une modalité de comparaison non valide
	if (modaliteComparaison == tableau.ModaliteTriActuel) return; // inutile d'essayer de trier un tableau déjà trié comme demandé
	if (tableau.Nombre >= 2) // il faut au moins deux éléments pour devoir faire quelque chose pour obtenir le tri demandé
	{
		qsort_c(tableau.Elements, tableau.Nombre, sizeof(TCompetence), TabCompetences_ComparerElements, &modaliteComparaison);
	}
	tableau.ModaliteTriActuel = modaliteComparaison; // le tableau est maintenant trié comme demandé
}


// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités spécifié
long TabCompetences_Nombre(const TTabCompetences& tableau)
{
	return tableau.Nombre;
}


// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités spécifié
const TCompetence& TabCompetences_Element(const TTabCompetences& tableau, long indiceEntite)
{
	static TCompetence entiteParDefaut;
	static bool entiteParDefautInitialisee = false;
	if (!entiteParDefautInitialisee)
	{
		Competence_Initialiser(entiteParDefaut);
		entiteParDefautInitialisee = true;
	}
	return ((indiceEntite >= 0) && (indiceEntite < tableau.Nombre)) ? tableau.Elements[indiceEntite] : entiteParDefaut;
}
