#include "BisConsole.h"
#include "Fichier.h"
#include "Catalographie.h"

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Catalographie_Initialiser(TCatalographie& donnees)
{
	TabGenres_Initialiser(donnees.Genres);
	TabFilms_Initialiser(donnees.Films);
	donnees.IndiceGenre = -1;
}

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Catalographie_Detruire(TCatalographie& donnees)
{
	TabGenres_Detruire(donnees.Genres);
	TabFilms_Detruire(donnees.Films);
	donnees.IndiceGenre = -1;
}

// Fonction "callback" de traitement des lignes lues lors du chargement des données de Catalographie à partir du fichier texte des genres (et Films)
bool Catalographie_TraiterChamps(long nombreChamps, const char** champs, void* contexte)
{
	TCatalographie& donnees = *((TCatalographie*)contexte);
	if (strcmp(champs[0], "G") == 0)
	{
		donnees.IndiceGenre = -1;
		if (nombreChamps < 2) return true;
		const char* nomGenre = champs[1];
		TGenre Genre;
		Genre_Initialiser(Genre);
		if (Genre_Definir(Genre, nomGenre))
		{
			donnees.IndiceGenre = TabGenres_Rechercher(donnees.Genres, Genre, Genre_CMP_PAR_NOM);
			if ((donnees.IndiceGenre < 0) && TabGenres_Ajouter(donnees.Genres, Genre))
			{
				donnees.IndiceGenre = TabGenres_Nombre(donnees.Genres) - 1;
			}
		}
		Genre_Detruire(Genre);
	}
	else if (strcmp(champs[0], "F") == 0)
	{
		if (donnees.IndiceGenre < 0) return true;
		TGenre& Genre = (TGenre&)TabGenres_Element(donnees.Genres, donnees.IndiceGenre);
		if (nombreChamps < 2) return true;
		const char* nomFilm = champs[1];
		TFilm Film;
		Film_Initialiser(Film);
		if (Film_Definir(Film, nomFilm))
		{
			if (TabFilms_Ajouter(Genre.FilmsSpecifiques, Film))
			{
				TabFilms_Ajouter(donnees.Films, Film);
			}
		}
		Film_Detruire(Film);
	}
	return true;
}

// Fonction qui permet de charger toutes les données nécessaires à Catalographie à partir du fichier des genres (et Films)
bool Catalographie_Charger(TCatalographie& donnees, const char* nomFichier)
{
	donnees.IndiceGenre = -1;
	if (!Fichier_ChargerChamps(nomFichier, Catalographie_TraiterChamps, &donnees)) return false;
	TabGenres_Trier(donnees.Genres, Genre_CMP_PAR_NOM);
	for (long iC = 0, nC = TabGenres_Nombre(donnees.Genres); iC < nC; iC++)
	{
		TGenre& c = (TGenre&)TabGenres_Element(donnees.Genres, iC);
		TabFilms_Trier(c.FilmsSpecifiques, Film_CMP_PAR_NOM);
	}
	TabFilms_Trier(donnees.Films, Film_CMP_PAR_NOM);
	return true;
}
