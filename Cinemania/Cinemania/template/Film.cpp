#include "BisConsole.h"
#include "Tableau.h"
#include "Film.h"

////////////////////////////
// Gestion d'une film //
////////////////////////////

// Fonction "globale" qui retourne le nombre de modalités qui existent pour pouvoir comparer deux entités de type film
long Film_NombreComparaisons()
{
	return 2;
}


// Fonction "globale" qui indique si la modalité de comparaison spécifiée est utilisée dans un cadre de garantie d'unicité de telles entités de type film au sein d'un tableau
bool Film_EstComparaisonUnicite(long modaliteComparaison)
{
	return (modaliteComparaison == Film_CMP_PAR_NOM);
}


// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Film_Initialiser(TFilm& entite)
{
	Chaine_Initialiser(entite.NomFilm);
	Chaine_Initialiser(entite.NomGenre);
	Chaine_Initialiser(entite.NomRealisateur);
	TabRecompensesFilms_Initialiser(entite.RecompensesFilmsSpecifiques);
	TabRecompensesActeurs_Initialiser(entite.RecompensesActeursSpecifiques);
	TabRecompensesRealisateurs_Initialiser(entite.RecompensesRealisateursSpecifiques);
	TabActeurs_Initialiser(entite.ActeursSpecifiques);
}


// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Film_Detruire(TFilm& entite)
{
	Chaine_Detruire(entite.NomFilm);
	Chaine_Detruire(entite.NomGenre);
	Chaine_Detruire(entite.NomRealisateur);
	TabRecompensesFilms_Detruire(entite.RecompensesFilmsSpecifiques);
	TabRecompensesActeurs_Detruire(entite.RecompensesActeursSpecifiques);
	TabRecompensesRealisateurs_Detruire(entite.RecompensesRealisateursSpecifiques);
	TabActeurs_Detruire(entite.ActeursSpecifiques);
}

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type film
bool Film_DefinirFilm(TFilm& entite, const char* nomFilm)
{
	if ((nomFilm == NULL) || (nomFilm[0] == 0)) return false;
	long longueurNomFilm = strlen(nomFilm);
	if (longueurNomFilm < LONGUEUR_MINIMALE_NOM_Film) return false;
	if (!Chaine_Definir(entite.NomFilm, nomFilm, longueurNomFilm)) return false;
	return true;
}

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type film
bool Film_DefinirGenre(TFilm& entite, const char* nomGenre)
{
	if (nomGenre == NULL) return true;
	if ((nomGenre == NULL) || (nomGenre[0] == 0)) return false;
	long longueurNomGenre = strlen(nomGenre);
	if (longueurNomGenre < LONGUEUR_MINIMALE_NOM_Film) return false;
	if (!Chaine_Definir(entite.NomGenre, nomGenre, longueurNomGenre)) return false;
	return true;
}

// Fonction qui permet si possible de modifier les caractéristiques de l'entité spécifiée de type film
bool Film_DefinirRealisateur(TFilm& entite, const char* nomRealisateur)
{
	if (nomRealisateur == NULL) return true;
	if ((nomRealisateur == NULL) || (nomRealisateur[0] == 0)) return false;
	long longueurNomRealisateur = strlen(nomRealisateur);
	if (longueurNomRealisateur < LONGUEUR_MINIMALE_NOM_Film) return false;
	if (!Chaine_Definir(entite.NomRealisateur, nomRealisateur, longueurNomRealisateur)) return false;
	return true;
}

// Fonction de "clonage" des caractéristiques d'une entité au sein d'une autre
bool Film_Copier(TFilm& entite, const TFilm& entiteSource)
{
	return Film_DefinirFilm(entite, entiteSource.NomFilm)
		&& Film_DefinirGenre(entite,entiteSource.NomGenre)
		&& Film_DefinirRealisateur(entite, entiteSource.NomRealisateur)
		&& TabRecompensesFilms_Copier(entite.RecompensesFilmsSpecifiques, entiteSource.RecompensesFilmsSpecifiques)
		&& TabRecompensesActeurs_Copier(entite.RecompensesActeursSpecifiques, entiteSource.RecompensesActeursSpecifiques)
		&& TabRecompensesRealisateurs_Copier(entite.RecompensesRealisateursSpecifiques, entiteSource.RecompensesRealisateursSpecifiques)
		&& TabActeurs_Copier(entite.ActeursSpecifiques, entiteSource.ActeursSpecifiques);
}

// Fonction de comparaison de deux entités selon la modalité de comparaison spécifiée
int Film_Comparer(const TFilm& entite1, const TFilm& entite2, long modaliteComparaison)
{
	switch (modaliteComparaison)
	{
	case Film_CMP_PAR_NOM:
		return stricmp(entite1.NomFilm, entite2.NomFilm); // utilisation du retour de la fonction "standard" de comparaison sans distinction minuscule/majuscule du C (attention les caractères accentués ne sont pas pris "correctement" en charge par les fonctions de comparaison de C)
	}
	return 0; // valeur indiquant par défaut une égalité entre les deux entités, si la modalité de comparaison est erronée
}

// Fonction vérifiant si l'entité spécifiée si ses caractéristiques sont valides
bool Film_EstValide(const TFilm& entite)
{
	return (entite.NomFilm != NULL) && (entite.NomFilm[0] != 0)/*
		&& (entite.NomGenre != NULL) && (entite.NomGenre[0] != 0)
		&& (entite.NomRealisateur != NULL) && (entite.NomRealisateur[0] != 0)*/;
}


// Accesseur du nom de l'entité spécifiée de type film
const char* Film_NomFilm(const TFilm& entite)
{
	return entite.NomFilm;
}
// Accesseur du nom de l'entité spécifiée de type film
const char* Film_NomGenre(const TFilm& entite)
{
	return entite.NomGenre;
}
// Accesseur du nom de l'entité spécifiée de type film
const char* Film_NomRealisateur(const TFilm& entite)
{
	return entite.NomRealisateur;
}


//////////////////////////////////////////////////////
// Gestion d'un tableau d'entités de type TFilm //
//////////////////////////////////////////////////////

// Constructeur qui permet d'initialiser "à vide" le tableau d'entités spécifié
void TabFilms_Initialiser(TTabFilms& tableau)
{
	tableau.Nombre = 0; // aucun élément présent dans le tableau
	tableau.Elements = NULL; // pas de tableau de structures actuellement alloué
	tableau.ModaliteTriActuel = -1; // on indique que les éléments du tableau ne sont pas triés actuellement (il n'y en a pas)
}


// Destructeur qui permet de libérer toutes les ressources utilisées par chaque élément du tableau d'entités spécifié
void TabFilms_Detruire(TTabFilms& tableau)
{
	TabFilms_Vider(tableau);
}


// Fonction de "clonage" d'un tableau au sein d'un autre
bool TabFilms_Copier(TTabFilms& tableau, const TTabFilms& tableauSource)
{
	TabFilms_Vider(tableau);
	for (long indice = 0; indice < tableauSource.Nombre; indice++)
	{
		if (!TabFilms_Ajouter(tableau, tableauSource.Elements[indice])) return false;
	}
	tableau.ModaliteTriActuel = tableauSource.ModaliteTriActuel;
	return true;
}

// Fonction qui permet de supprimer tous les éléments du tableau d'entités spécifié
void TabFilms_Vider(TTabFilms& tableau)
{
	if (tableau.Elements != NULL)
	{
		for (long indice = 0; indice < tableau.Nombre; indice++)
		{
			Film_Detruire(tableau.Elements[indice]);
		}
		free(tableau.Elements);
		tableau.Elements = NULL;
	}
	tableau.Nombre = 0;
	tableau.ModaliteTriActuel = -1;
}


// Fonction qui permet d'ajouter une nouvelle entité en fin de partie utile du tableau d'entités spécifié
bool TabFilms_Ajouter(TTabFilms& tableau, const TFilm& entiteAAjouter)
{
	return TabFilms_Inserer(tableau, entiteAAjouter, tableau.Nombre);
}


// Fonction qui permet d'insérer une nouvelle entité à un endroit spécifié du tableau d'entités spécifié
bool TabFilms_Inserer(TTabFilms& tableau, const TFilm& entiteAAjouter, long indiceInsertion)
{
	if ((indiceInsertion < 0) || (indiceInsertion > tableau.Nombre)) return false; // on peut insérer une entité dans le tableau qu'à un indice d'insertion existant ou juste après le dernier
	if (!Film_EstValide(entiteAAjouter)) return false; // on ne peut pas ajouter une entité non valide dans le tableau
	for (long modCmp = 0, nbrCmp = Film_NombreComparaisons(); modCmp < nbrCmp; modCmp++) // on parcourt chaque modalité de comparaison
	{
		if (Film_EstComparaisonUnicite(modCmp) && (TabFilms_Rechercher(tableau, entiteAAjouter, modCmp) >= 0)) return false; // si, pour une modalité de comparaison correspondant à un critère d'unicité, on retrouve une entité du tableau équivalente à celle à ajouter, on refuse l'ajout
	}
	void* nouvelleAdresse = (tableau.Elements == NULL)
		? malloc((tableau.Nombre + 1) * sizeof(TFilm)) // le + 1 est nécessaire car on désire ajouter une entité de plus dans le tableau
		: realloc(tableau.Elements, (tableau.Nombre + 1) * sizeof(TFilm));
	if (nouvelleAdresse == NULL) return false;
	tableau.Elements = (TFilm*)nouvelleAdresse;
	if (indiceInsertion < tableau.Nombre) memmove(tableau.Elements + (indiceInsertion + 1), tableau.Elements + indiceInsertion, (tableau.Nombre - indiceInsertion) * sizeof(TFilm)); // on fait de la place à la position d'insertion en décallant les éléments qui sont positionnés à cette position d'insertion et au delà, vers leur position suivante respective
	Film_Initialiser(tableau.Elements[indiceInsertion]); // on initialise la case d'insertion du nouvel élément
	if (!Film_Copier(tableau.Elements[indiceInsertion], entiteAAjouter)) // si la copie de la nouvelle entité à la position d'insertion ne fonctionne pas ...
	{
		if (indiceInsertion < tableau.Nombre) memmove(tableau.Elements + indiceInsertion, tableau.Elements + (indiceInsertion + 1), (tableau.Nombre - indiceInsertion) * sizeof(TFilm)); // on annule le décallage réalisé précédemment
		return false; // et on indique un échec de l'insertion
	}
	tableau.Nombre++; // on indique que l'on dispose d'un élément de plus dans le tableau
	tableau.ModaliteTriActuel = -1; // le fait d'ajouter un nouvel élément dans le tableau risque de corrompre l'état de tri actuel du tableau ; on indique donc que le tableau n'est (sans doute) plus trié
	return true;
}


// Fonction qui permet de supprimer une entité spécifiée par sa position au sein du tableau d'entités spécifié
bool TabFilms_Supprimer(TTabFilms& tableau, long indiceEntite)
{
	if ((indiceEntite < 0) || (indiceEntite >= tableau.Nombre)) return false; // si l'indice de l'entité à supprimer n'est pas valide, on refuse la suppression
	Film_Detruire(tableau.Elements[indiceEntite]);
	if (indiceEntite < (tableau.Nombre - 1)) memmove(tableau.Elements + indiceEntite, tableau.Elements + (indiceEntite + 1), (tableau.Nombre - indiceEntite - 1) * sizeof(TFilm)); // on décalle tous les éléments situés après celui qui doit être supprimé, d'une position vers la position précédente
	tableau.Nombre--; // on indique que l'on dispose d'un élément de moins dans le tableau
	return true; // remarque : la suppression d'un élément ne modifie pas l'ordonnancement des éléments restants ; donc l'état de tri est préservé
}

// Fonction qui sert de "passerelle" entre la fonction non typée nécessaire aux fonctions qsort, bsearch et lfind, et la fonction typée Film_Comparer
int TabFilms_ComparerElements(const void* adresseElement1, const void* adresseElement2, const void* contexte)
{
	return Film_Comparer(*((const TFilm*)adresseElement1), *((const TFilm*)adresseElement2), *((const long*)contexte));
}


// Fonction qui permet de rechercher et retourner l'indice d'une entité au sein du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
long TabFilms_Rechercher(const TTabFilms& tableau, const TFilm& entiteRecherchee, long modaliteComparaison)
{
	if ((modaliteComparaison < 0) || (modaliteComparaison >= Film_NombreComparaisons())) return -1; // si la modalité de comparaison n'est pas valide, on ne peut pas trouver d'élément
	if (!Film_EstValide(entiteRecherchee)) return -1; // on ne trouvera pas d'entité non valide dans un tableau qui ne contient que des entités valides
	const TFilm* resultat = (const TFilm*)
		((modaliteComparaison == tableau.ModaliteTriActuel) ? bsearch_c : lfind_c)
		(&entiteRecherchee, tableau.Elements, tableau.Nombre, sizeof(TFilm), TabFilms_ComparerElements, &modaliteComparaison);
	return (resultat != NULL) ? resultat - tableau.Elements : -1;
	/*
	if (modaliteComparaison == tableau.ModaliteTriActuel)
	{
		const TFilm* resultat = (const TFilm*)bsearch(&entiteRecherchee, tableau.Elements, tableau.Nombre, sizeof(TFilm), TabFilms_ComparerElements, &modaliteComparaison);
		return (resultat != NULL) ? resultat - tableau.Elements : -1;
	}
	else
	{
		const TFilm* resultat = (const TFilm*)lfind(&entiteRecherchee, tableau.Elements, tableau.Nombre, sizeof(TFilm), TabFilms_ComparerElements, &modaliteComparaison);
		return (resultat != NULL) ? resultat - tableau.Elements : -1;
	}
	*/
}


// Fonction qui permet de trier les éléments du tableau d'entités spécifié, et ce, en fonction de la modalité de comparaison spécifiée
void TabFilms_Trier(TTabFilms& tableau, long modaliteComparaison)
{
	if ((modaliteComparaison < 0) || (modaliteComparaison >= Film_NombreComparaisons())) return; // inutile d'essayer de trier avec une modalité de comparaison non valide
	if (modaliteComparaison == tableau.ModaliteTriActuel) return; // inutile d'essayer de trier un tableau déjà trié comme demandé
	if (tableau.Nombre >= 2) // il faut au moins deux éléments pour devoir faire quelque chose pour obtenir le tri demandé
	{
		qsort_c(tableau.Elements, tableau.Nombre, sizeof(TFilm), TabFilms_ComparerElements, &modaliteComparaison);
	}
	tableau.ModaliteTriActuel = modaliteComparaison; // le tableau est maintenant trié comme demandé
}


// Accesseur du nombre actuel d'entités présentes au sein du tableau d'entités spécifié
long TabFilms_Nombre(const TTabFilms& tableau)
{
	return tableau.Nombre;
}


// Accesseur d'une entité spécifiée par sa position au sein du tableau d'entités spécifié
const TFilm& TabFilms_Element(const TTabFilms& tableau, long indiceEntite)
{
	static TFilm entiteParDefaut;
	static bool entiteParDefautInitialisee = false;
	if (!entiteParDefautInitialisee)
	{
		Film_Initialiser(entiteParDefaut);
		entiteParDefautInitialisee = true;
	}
	return ((indiceEntite >= 0) && (indiceEntite < tableau.Nombre)) ? tableau.Elements[indiceEntite] : entiteParDefaut;
}
