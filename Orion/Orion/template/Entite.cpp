#include "BisConsole.h"
#include "Tableau.h"
#include "Singulier.h"

////////////////////////////
// Gestion d'une créature //
////////////////////////////

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type créature
long Singulier_NombreComparaisons()
{
	return 2;
}


// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type créature au sein d'un tableau
bool Singulier_EstComparaisonUnicite(long modaliteComparaison)
{
	return (modaliteComparaison == Singulier_CMP_PAR_NOM);
}


// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Singulier_Initialiser(TSingulier& entite)
{
	Chaine_Initialiser(entite.Nom);
	/* 
	   ----------------------------------------------------------------------------------
	-- Si plus d'un élément ou d'élément d'un autre tableau ne pas oublier de les ajouter ici et d'ajouter soit les accesseurs ou de créer le tableau --
	   ----------------------------------------------------------------------------------
	entite.NumerateurFP = 0;
	entite.DenominateurFP = 1;
	TabMilieux_Initialiser(entite.MilieuxSpecifiques);
	*/
}


// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Singulier_Detruire(TSingulier& entite)
{
	Chaine_Detruire(entite.Nom);
	TabMilieux_Detruire(entite.MilieuxSpecifiques);
}

//                        -----------------------------
//                     -- Modifier si plus d'un élément --
//                        -----------------------------
// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type créature
bool Singulier_Definir(TSingulier& entite, const char* nom/*, short numerateurFP, short denominateurFP*/)
{
	if ((nom == NULL) || (nom[0] == 0)) return false;
	long longueurNom = strlen(nom);
	if (longueurNom < LONGUEUR_MINIMALE_NOM_Singulier) return false;
	//if (numerateurFP < 1) return false;
	//if (denominateurFP < 1) return false;
	if (!Chaine_Definir(entite.Nom, nom, longueurNom)) return false;
	//entite.NumerateurFP = numerateurFP;
	//entite.DenominateurFP = denominateurFP;
	return true;
}


//                        -----------------------------
//                     -- Modifier si plus d'un élément --
//                        -----------------------------
// Fonction de "clonage" des caractéristiques d'une entité au sein d'une autre
bool Singulier_Copier(TSingulier& entite, const TSingulier& entiteSource)
{
	return Singulier_Definir(entite, entiteSource.Nom/*, entiteSource.NumerateurFP, entiteSource.DenominateurFP*/)
		/*&& TabMilieux_Copier(entite.MilieuxSpecifiques, entiteSource.MilieuxSpecifiques)*/;
}

//                        ----------------------------------------------------
//                     -- Modifier en fonction du nombre d'éléments à comparer --
//                        ----------------------------------------------------
// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée
int Singulier_Comparer(const TSingulier& entite1, const TSingulier& entite2, long modaliteComparaison)
{
	switch (modaliteComparaison)
	{
	case Singulier_CMP_PAR_FP: // A supprimer si comparaison sur base du nom seule
		{
			double fp1 = Singulier_FP(entite1);
			double fp2 = Singulier_FP(entite2);
			if (fp1 < fp2) return -(-1); // inversion du signe de la valeur de retour, car il s'agit d'un tri DÉcroissant
			if (fp1 > fp2) return -(1);  // inversion du signe de la valeur de retour, car il s'agit d'un tri DÉcroissant
		}
		// break; // pas de break pour pouvoir reporter la comparaison de FP vers la comparaison de nom, suite à l'égalité des deux FP déjà comparés
	case Singulier_CMP_PAR_NOM:
		return stricmp(entite1.Nom, entite2.Nom); // utilisation du retour de la fonction "standard" de comparaison sans distinction minuscule/majuscule du C (attention les caractères accentués ne sont pas pris "correctement" en charge par les fonctions de comparaison de C)
	}
	return 0; // valeur indiquant par défaut une égalité entre les deux entités, si la modalité de comparaison est erronée
}

//                        -----------------------------
//                     -- Modifier si plus d'un élément --
//                        -----------------------------
// Fonction vérifiant si l'entité spécifiée si ses caractéristiques sont valides
bool Singulier_EstValide(const TSingulier& entite)
{
	return (entite.Nom[0] != 0)
		/*&& (entite.NumerateurFP >= 1)
		&& (entite.DenominateurFP >= 1)*/;
}


// Accesseur du nom de l'entité spécifiée de type créature
const char* Singulier_Nom(const TSingulier& entite)
{
	return entite.Nom;
}


// Accesseur du numérateur de l'entité spécifiée de type créature
short Singulier_NumerateurFP(const TSingulier& entite)
{
	return entite.NumerateurFP;
}

/*                        -----------------------------
//                     -- Modifier si plus d'un élément --
//                        -----------------------------
// Accesseur du dénominateur de l'entité spécifiée de type créature
short Singulier_DenominateurFP(const TSingulier& entite)
{
	return entite.DenominateurFP;
}


// Accesseur du facteur de puissance de l'entité spécifiée de type créature
double Singulier_FP(const TSingulier& entite)
{
	return (double)entite.NumerateurFP / (double)entite.DenominateurFP;
}
*/

//////////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type TSingulier //
//////////////////////////////////////////////////////

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités spécifié
void TabPluriel_Initialiser(TTabPluriel& tableau)
{
	tableau.Nombre = 0; // aucun élément présent dans le tableau
	tableau.Elements = NULL; // pas de tableau de structures actuellement alloué
	tableau.ModaliteTriActuel = -1; // on indique que les éléments du tableau ne sont pas triés actuellement (il n'y en a pas)
}


// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités spécifié
void TabPluriel_Detruire(TTabPluriel& tableau)
{
	TabPluriel_Vider(tableau);
}


// Fonction de "clonage" d'un tableau au sein d'un autre
bool TabPluriel_Copier(TTabPluriel& tableau, const TTabPluriel& tableauSource)
{
	TabPluriel_Vider(tableau);
	for (long indice = 0; indice < tableauSource.Nombre; indice++)
	{
		if (!TabPluriel_Ajouter(tableau, tableauSource.Elements[indice])) return false;
	}
	tableau.ModaliteTriActuel = tableauSource.ModaliteTriActuel;
	return true;
}

// Fonction qui permet de supprimer tous les éléments du tableau d'entités spécifié
void TabPluriel_Vider(TTabPluriel& tableau)
{
	if (tableau.Elements != NULL)
	{
		for (long indice = 0; indice < tableau.Nombre; indice++)
		{
			Singulier_Detruire(tableau.Elements[indice]);
		}
		free(tableau.Elements);
		tableau.Elements = NULL;
	}
	tableau.Nombre = 0;
	tableau.ModaliteTriActuel = -1;
}


// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités spécifié
bool TabPluriel_Ajouter(TTabPluriel& tableau, const TSingulier& entiteAAjouter)
{
	return TabPluriel_Inserer(tableau, entiteAAjouter, tableau.Nombre);
}


// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités spécifié
bool TabPluriel_Inserer(TTabPluriel& tableau, const TSingulier& entiteAAjouter, long indiceInsertion)
{
	if ((indiceInsertion < 0) || (indiceInsertion > tableau.Nombre)) return false; // on peut insérer une entité dans le tableau qu'à un indice d'insertion existant ou juste après le dernier
	if (!Singulier_EstValide(entiteAAjouter)) return false; // on ne peut pas ajouter une entité non valide dans le tableau
	for (long modCmp = 0, nbrCmp = Singulier_NombreComparaisons(); modCmp < nbrCmp; modCmp++) // on parcourt chaque modalité de comparaison
	{
		if (Singulier_EstComparaisonUnicite(modCmp) && (TabPluriel_Rechercher(tableau, entiteAAjouter, modCmp) >= 0)) return false; // si, pour une modalité de comparaison correspondant à un critère d'unicité, on retrouve une entité du tableau équivalente à celle à ajouter, on refuse l'ajout
	}
	void* nouvelleAdresse = (tableau.Elements == NULL)
		? malloc((tableau.Nombre + 1) * sizeof(TSingulier)) // le + 1 est nécessaire car on désire ajouter une entité de plus dans le tableau
		: realloc(tableau.Elements, (tableau.Nombre + 1) * sizeof(TSingulier));
	if (nouvelleAdresse == NULL) return false;
	tableau.Elements = (TSingulier*)nouvelleAdresse;
	if (indiceInsertion < tableau.Nombre) memmove(tableau.Elements + (indiceInsertion + 1), tableau.Elements + indiceInsertion, (tableau.Nombre - indiceInsertion) * sizeof(TSingulier)); // on fait de la place à la position d'insertion en décallant les éléments qui sont positionnés à cette position d'insertion et au delà, vers leur position suivante respective
	Singulier_Initialiser(tableau.Elements[indiceInsertion]); // on initialise la case d'insertion du nouvel élément
	if (!Singulier_Copier(tableau.Elements[indiceInsertion], entiteAAjouter)) // si la copie de la nouvelle entité à la position d'insertion ne fonctionne pas ...
	{
		if (indiceInsertion < tableau.Nombre) memmove(tableau.Elements + indiceInsertion, tableau.Elements + (indiceInsertion + 1), (tableau.Nombre - indiceInsertion) * sizeof(TSingulier)); // on annule le décallage réalisé précédemment
		return false; // et on indique un échec de l'insertion
	}
	tableau.Nombre++; // on indique que l'on dispose d'un élément de plus dans le tableau
	tableau.ModaliteTriActuel = -1; // le fait d'ajouter un nouvel élément dans le tableau risque de corrompre l'état de tri actuel du tableau ; on indique donc que le tableau n'est (sans doute) plus trié
	return true;
}


// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités spécifié
bool TabPluriel_Supprimer(TTabPluriel& tableau, long indiceEntite)
{
	if ((indiceEntite < 0) || (indiceEntite >= tableau.Nombre)) return false; // si l'indice de l'entité à supprimer n'est pas valide, on refuse la suppression
	Singulier_Detruire(tableau.Elements[indiceEntite]);
	if (indiceEntite < (tableau.Nombre - 1)) memmove(tableau.Elements + indiceEntite, tableau.Elements + (indiceEntite + 1), (tableau.Nombre - indiceEntite - 1) * sizeof(TSingulier)); // on décalle tous les éléments situés après celui qui doit être supprimé, d'une position vers la position précédente
	tableau.Nombre--; // on indique que l'on dispose d'un élément de moins dans le tableau
	return true; // remarque : la suppression d'un élément ne modifie pas l'ordonnancement des éléments restants ; donc l'état de tri est préservé
}

// Fonction qui sert de "passerelle" entre la fonction non typée nécessaire aux fonctions qsort, bsearch et lfind, et la fonction typée Singulier_Comparer
int TabPluriel_ComparerElements(const void* adresseElement1, const void* adresseElement2, const void* contexte)
{
	return Singulier_Comparer(*((const TSingulier*)adresseElement1), *((const TSingulier*)adresseElement2), *((const long*)contexte));
}


// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabPluriel_Rechercher(const TTabPluriel& tableau, const TSingulier& entiteRecherchee, long modaliteComparaison)
{
	if ((modaliteComparaison < 0) || (modaliteComparaison >= Singulier_NombreComparaisons())) return -1; // si la modalité de comparaison n'est pas valide, on ne peut pas trouver d'élément
	if (!Singulier_EstValide(entiteRecherchee)) return -1; // on ne trouvera pas d'entité non valide dans un tableau qui ne contient que des entités valides
	const TSingulier* resultat = (const TSingulier*)
		((modaliteComparaison == tableau.ModaliteTriActuel) ? bsearch_c : lfind_c)
		(&entiteRecherchee, tableau.Elements, tableau.Nombre, sizeof(TSingulier), TabPluriel_ComparerElements, &modaliteComparaison);
	return (resultat != NULL) ? resultat - tableau.Elements : -1;
	/*
	if (modaliteComparaison == tableau.ModaliteTriActuel)
	{
		const TSingulier* resultat = (const TSingulier*)bsearch(&entiteRecherchee, tableau.Elements, tableau.Nombre, sizeof(TSingulier), TabPluriel_ComparerElements, &modaliteComparaison);
		return (resultat != NULL) ? resultat - tableau.Elements : -1;
	}
	else
	{
		const TSingulier* resultat = (const TSingulier*)lfind(&entiteRecherchee, tableau.Elements, tableau.Nombre, sizeof(TSingulier), TabPluriel_ComparerElements, &modaliteComparaison);
		return (resultat != NULL) ? resultat - tableau.Elements : -1;
	}
	*/
}


// Fonction qui permet de trier les éléments du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabPluriel_Trier(TTabPluriel& tableau, long modaliteComparaison)
{
	if ((modaliteComparaison < 0) || (modaliteComparaison >= Singulier_NombreComparaisons())) return; // inutile d'essayer de trier avec une modalité de comparaison non valide
	if (modaliteComparaison == tableau.ModaliteTriActuel) return; // inutile d'essayer de trier un tableau déjà trié comme demandé
	if (tableau.Nombre >= 2) // il faut au moins deux éléments pour devoir faire quelque chose pour obtenir le tri demandé
	{
		qsort_c(tableau.Elements, tableau.Nombre, sizeof(TSingulier), TabPluriel_ComparerElements, &modaliteComparaison);
	}
	tableau.ModaliteTriActuel = modaliteComparaison; // le tableau est maintenant trié comme demandé
}


// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités spécifié
long TabPluriel_Nombre(const TTabPluriel& tableau)
{
	return tableau.Nombre;
}


// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités spécifié
const TSingulier& TabPluriel_Element(const TTabPluriel& tableau, long indiceEntite)
{
	static TSingulier entiteParDefaut;
	static bool entiteParDefautInitialisee = false;
	if (!entiteParDefautInitialisee)
	{
		Singulier_Initialiser(entiteParDefaut);
		entiteParDefautInitialisee = true;
	}
	return ((indiceEntite >= 0) && (indiceEntite < tableau.Nombre)) ? tableau.Elements[indiceEntite] : entiteParDefaut;
}
