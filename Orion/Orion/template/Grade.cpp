#include "BisConsole.h"
#include "Tableau.h"
#include "Grade.h"

////////////////////////////
// Gestion d'une créature //
////////////////////////////

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type créature
long Grade_NombreComparaisons()
{
	return 2;
}


// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type créature au sein d'un tableau
bool Grade_EstComparaisonUnicite(long modaliteComparaison)
{
	return (modaliteComparaison == Grade_CMP_PAR_NOM);
}


// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Grade_Initialiser(TGrade& entite)
{
	Chaine_Initialiser(entite.Nom);
	entite.PuissanceBonus = 0;
}


// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Grade_Detruire(TGrade& entite)
{
	Chaine_Detruire(entite.Nom);
}


// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type créature
bool Grade_Definir(TGrade& entite, const char* nom, short PuissanceBonus)
{
	if ((nom == NULL) || (nom[0] == 0)) return false;
	long longueurNom = strlen(nom);
	if (longueurNom < LONGUEUR_MINIMALE_NOM_Grade) return false;
	if (PuissanceBonus < 1) return false;
	if (!Chaine_Definir(entite.Nom, nom, longueurNom)) return false;
	entite.PuissanceBonus = PuissanceBonus;
	return true;
}

// Fonction de "clonage" des caractéristiques d'une entité au sein d'une autre
bool Grade_Copier(TGrade& entite, const TGrade& entiteSource)
{
	return Grade_Definir(entite, entiteSource.Nom, entiteSource.PuissanceBonus);

}

// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée
int Grade_Comparer(const TGrade& entite1, const TGrade& entite2, long modaliteComparaison)
{
	switch (modaliteComparaison)
	{
	case Grade_CMP_PAR_VALEUR: // A supprimer si comparaison sur base du nom seule
	{
		double val1 = Grade_PuissanceBonus(entite1);
		double val2 = Grade_PuissanceBonus(entite2);
		if (val1 < val2) return -(-1); // inversion du signe de la valeur de retour, car il s'agit d'un tri DÉcroissant
		if (val1 > val2) return -(1);  // inversion du signe de la valeur de retour, car il s'agit d'un tri DÉcroissant
	}
	// break; // pas de break pour pouvoir reporter la comparaison de FP vers la comparaison de nom, suite à l'égalité des deux FP déjà comparés
	case Grade_CMP_PAR_NOM:
		return stricmp(entite1.Nom, entite2.Nom); // utilisation du retour de la fonction "standard" de comparaison sans distinction minuscule/majuscule du C (attention les caractères accentués ne sont pas pris "correctement" en charge par les fonctions de comparaison de C)
	}
	return 0; // valeur indiquant par défaut une égalité entre les deux entités, si la modalité de comparaison est erronée
}

// Fonction vérifiant si l'entité spécifiée si ses caractéristiques sont valides
bool Grade_EstValide(const TGrade& entite)
{
	return (entite.Nom[0] != 0)
		&& (entite.PuissanceBonus >= 1);
}


// Accesseur du nom de l'entité spécifiée de type créature
const char* Grade_Nom(const TGrade& entite)
{
	return entite.Nom;
}


// Accesseur du numérateur de l'entité spécifiée de type créature
short Grade_PuissanceBonus(const TGrade& entite)
{
	return entite.PuissanceBonus;
}

//////////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type TGrade //
//////////////////////////////////////////////////////

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités spécifié
void TabGrades_Initialiser(TTabGrades& tableau)
{
	tableau.Nombre = 0; // aucun élément présent dans le tableau
	tableau.Elements = NULL; // pas de tableau de structures actuellement alloué
	tableau.ModaliteTriActuel = -1; // on indique que les éléments du tableau ne sont pas triés actuellement (il n'y en a pas)
}


// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités spécifié
void TabGrades_Detruire(TTabGrades& tableau)
{
	TabGrades_Vider(tableau);
}


// Fonction de "clonage" d'un tableau au sein d'un autre
bool TabGrades_Copier(TTabGrades& tableau, const TTabGrades& tableauSource)
{
	TabGrades_Vider(tableau);
	for (long indice = 0; indice < tableauSource.Nombre; indice++)
	{
		if (!TabGrades_Ajouter(tableau, tableauSource.Elements[indice])) return false;
	}
	tableau.ModaliteTriActuel = tableauSource.ModaliteTriActuel;
	return true;
}

// Fonction qui permet de supprimer tous les éléments du tableau d'entités spécifié
void TabGrades_Vider(TTabGrades& tableau)
{
	if (tableau.Elements != NULL)
	{
		for (long indice = 0; indice < tableau.Nombre; indice++)
		{
			Grade_Detruire(tableau.Elements[indice]);
		}
		free(tableau.Elements);
		tableau.Elements = NULL;
	}
	tableau.Nombre = 0;
	tableau.ModaliteTriActuel = -1;
}


// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités spécifié
bool TabGrades_Ajouter(TTabGrades& tableau, const TGrade& entiteAAjouter)
{
	return TabGrades_Inserer(tableau, entiteAAjouter, tableau.Nombre);
}


// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités spécifié
bool TabGrades_Inserer(TTabGrades& tableau, const TGrade& entiteAAjouter, long indiceInsertion)
{
	if ((indiceInsertion < 0) || (indiceInsertion > tableau.Nombre)) return false; // on peut insérer une entité dans le tableau qu'à un indice d'insertion existant ou juste après le dernier
	if (!Grade_EstValide(entiteAAjouter)) return false; // on ne peut pas ajouter une entité non valide dans le tableau
	for (long modCmp = 0, nbrCmp = Grade_NombreComparaisons(); modCmp < nbrCmp; modCmp++) // on parcourt chaque modalité de comparaison
	{
		if (Grade_EstComparaisonUnicite(modCmp) && (TabGrades_Rechercher(tableau, entiteAAjouter, modCmp) >= 0)) return false; // si, pour une modalité de comparaison correspondant à un critère d'unicité, on retrouve une entité du tableau équivalente à celle à ajouter, on refuse l'ajout
	}
	void* nouvelleAdresse = (tableau.Elements == NULL)
		? malloc((tableau.Nombre + 1) * sizeof(TGrade)) // le + 1 est nécessaire car on désire ajouter une entité de plus dans le tableau
		: realloc(tableau.Elements, (tableau.Nombre + 1) * sizeof(TGrade));
	if (nouvelleAdresse == NULL) return false;
	tableau.Elements = (TGrade*)nouvelleAdresse;
	if (indiceInsertion < tableau.Nombre) memmove(tableau.Elements + (indiceInsertion + 1), tableau.Elements + indiceInsertion, (tableau.Nombre - indiceInsertion) * sizeof(TGrade)); // on fait de la place à la position d'insertion en décallant les éléments qui sont positionnés à cette position d'insertion et au delà, vers leur position suivante respective
	Grade_Initialiser(tableau.Elements[indiceInsertion]); // on initialise la case d'insertion du nouvel élément
	if (!Grade_Copier(tableau.Elements[indiceInsertion], entiteAAjouter)) // si la copie de la nouvelle entité à la position d'insertion ne fonctionne pas ...
	{
		if (indiceInsertion < tableau.Nombre) memmove(tableau.Elements + indiceInsertion, tableau.Elements + (indiceInsertion + 1), (tableau.Nombre - indiceInsertion) * sizeof(TGrade)); // on annule le décallage réalisé précédemment
		return false; // et on indique un échec de l'insertion
	}
	tableau.Nombre++; // on indique que l'on dispose d'un élément de plus dans le tableau
	tableau.ModaliteTriActuel = -1; // le fait d'ajouter un nouvel élément dans le tableau risque de corrompre l'état de tri actuel du tableau ; on indique donc que le tableau n'est (sans doute) plus trié
	return true;
}


// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités spécifié
bool TabGrades_Supprimer(TTabGrades& tableau, long indiceEntite)
{
	if ((indiceEntite < 0) || (indiceEntite >= tableau.Nombre)) return false; // si l'indice de l'entité à supprimer n'est pas valide, on refuse la suppression
	Grade_Detruire(tableau.Elements[indiceEntite]);
	if (indiceEntite < (tableau.Nombre - 1)) memmove(tableau.Elements + indiceEntite, tableau.Elements + (indiceEntite + 1), (tableau.Nombre - indiceEntite - 1) * sizeof(TGrade)); // on décalle tous les éléments situés après celui qui doit être supprimé, d'une position vers la position précédente
	tableau.Nombre--; // on indique que l'on dispose d'un élément de moins dans le tableau
	return true; // remarque : la suppression d'un élément ne modifie pas l'ordonnancement des éléments restants ; donc l'état de tri est préservé
}

// Fonction qui sert de "passerelle" entre la fonction non typée nécessaire aux fonctions qsort, bsearch et lfind, et la fonction typée Grade_Comparer
int TabGrades_ComparerElements(const void* adresseElement1, const void* adresseElement2, const void* contexte)
{
	return Grade_Comparer(*((const TGrade*)adresseElement1), *((const TGrade*)adresseElement2), *((const long*)contexte));
}


// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabGrades_Rechercher(const TTabGrades& tableau, const TGrade& entiteRecherchee, long modaliteComparaison)
{
	if ((modaliteComparaison < 0) || (modaliteComparaison >= Grade_NombreComparaisons())) return -1; // si la modalité de comparaison n'est pas valide, on ne peut pas trouver d'élément
	if (!Grade_EstValide(entiteRecherchee)) return -1; // on ne trouvera pas d'entité non valide dans un tableau qui ne contient que des entités valides
	const TGrade* resultat = (const TGrade*)
		((modaliteComparaison == tableau.ModaliteTriActuel) ? bsearch_c : lfind_c)
		(&entiteRecherchee, tableau.Elements, tableau.Nombre, sizeof(TGrade), TabGrades_ComparerElements, &modaliteComparaison);
	return (resultat != NULL) ? resultat - tableau.Elements : -1;
	/*
	if (modaliteComparaison == tableau.ModaliteTriActuel)
	{
		const TGrade* resultat = (const TGrade*)bsearch(&entiteRecherchee, tableau.Elements, tableau.Nombre, sizeof(TGrade), TabGrades_ComparerElements, &modaliteComparaison);
		return (resultat != NULL) ? resultat - tableau.Elements : -1;
	}
	else
	{
		const TGrade* resultat = (const TGrade*)lfind(&entiteRecherchee, tableau.Elements, tableau.Nombre, sizeof(TGrade), TabGrades_ComparerElements, &modaliteComparaison);
		return (resultat != NULL) ? resultat - tableau.Elements : -1;
	}
	*/
}


// Fonction qui permet de trier les éléments du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabGrades_Trier(TTabGrades& tableau, long modaliteComparaison)
{
	if ((modaliteComparaison < 0) || (modaliteComparaison >= Grade_NombreComparaisons())) return; // inutile d'essayer de trier avec une modalité de comparaison non valide
	if (modaliteComparaison == tableau.ModaliteTriActuel) return; // inutile d'essayer de trier un tableau déjà trié comme demandé
	if (tableau.Nombre >= 2) // il faut au moins deux éléments pour devoir faire quelque chose pour obtenir le tri demandé
	{
		qsort_c(tableau.Elements, tableau.Nombre, sizeof(TGrade), TabGrades_ComparerElements, &modaliteComparaison);
	}
	tableau.ModaliteTriActuel = modaliteComparaison; // le tableau est maintenant trié comme demandé
}


// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités spécifié
long TabGrades_Nombre(const TTabGrades& tableau)
{
	return tableau.Nombre;
}


// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités spécifié
const TGrade& TabGrades_Element(const TTabGrades& tableau, long indiceEntite)
{
	static TGrade entiteParDefaut;
	static bool entiteParDefautInitialisee = false;
	if (!entiteParDefautInitialisee)
	{
		Grade_Initialiser(entiteParDefaut);
		entiteParDefautInitialisee = true;
	}
	return ((indiceEntite >= 0) && (indiceEntite < tableau.Nombre)) ? tableau.Elements[indiceEntite] : entiteParDefaut;
}
