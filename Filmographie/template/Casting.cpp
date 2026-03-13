#include "BisConsole.h"
#include "Fichier.h"
#include "Casting.h"

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Casting_Initialiser(TCasting& donnees)
{
	TabFilms_Initialiser(donnees.Films);
	TabActeurs_Initialiser(donnees.Acteurs);
	donnees.IndiceFilm = -1;
}

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Casting_Detruire(TCasting& donnees)
{
	TabFilms_Detruire(donnees.Films);
	TabActeurs_Detruire(donnees.Acteurs);
	donnees.IndiceFilm = -1;
}

// Fonction "callback" de traitement des lignes lues lors du chargement des données de Casting à partir du fichier texte des films (et Acteurs)
bool Casting_TraiterChamps(long nombreChamps, const char** champs, void* contexte)
{
	TCasting& donnees = *((TCasting*)contexte);
	if (strcmp(champs[0], "F") == 0)
	{
		donnees.IndiceFilm = -1;
		if (nombreChamps < 2) return true;
		const char* nomFilm = champs[1];
		TFilm Film;
		Film_Initialiser(Film);
		if (Film_Definir(Film, nomFilm))
		{
			donnees.IndiceFilm = TabFilms_Rechercher(donnees.Films, Film, Film_CMP_PAR_NOM);
			if ((donnees.IndiceFilm < 0) && TabFilms_Ajouter(donnees.Films, Film))
			{
				donnees.IndiceFilm = TabFilms_Nombre(donnees.Films) - 1;
			}
		}
		Film_Detruire(Film);
	}
	else if (strcmp(champs[0], "A") == 0)
	{
		if (donnees.IndiceFilm < 0) return true;
		TFilm& Film = (TFilm&)TabFilms_Element(donnees.Films, donnees.IndiceFilm);
		if (nombreChamps < 2) return true;
		const char* nomActeur = champs[1];
		TActeur Acteur;
		Acteur_Initialiser(Acteur);
		if (Acteur_Definir(Acteur, nomActeur))
		{
			if (TabActeurs_Ajouter(Film.ActeursSpecifiques, Acteur))
			{
				TabActeurs_Ajouter(donnees.Acteurs, Acteur);
			}
		}
		Acteur_Detruire(Acteur);
	}
	return true;
}

// Fonction qui permet de charger toutes les données nécessaires à Casting à partir du fichier des films (et Acteurs)
bool Casting_Charger(TCasting& donnees, const char* nomFichier)
{
	donnees.IndiceFilm = -1;
	if (!Fichier_ChargerChamps(nomFichier, Casting_TraiterChamps, &donnees)) return false;
	TabFilms_Trier(donnees.Films, Film_CMP_PAR_NOM);
	for (long iC = 0, nC = TabFilms_Nombre(donnees.Films); iC < nC; iC++)
	{
		TFilm& c = (TFilm&)TabFilms_Element(donnees.Films, iC);
		TabActeurs_Trier(c.ActeursSpecifiques, Acteur_CMP_PAR_NOM);
	}
	TabActeurs_Trier(donnees.Acteurs, Acteur_CMP_PAR_NOM);
	return true;
}

