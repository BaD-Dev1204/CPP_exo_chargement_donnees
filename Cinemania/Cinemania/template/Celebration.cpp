#include "BisConsole.h"
#include "Fichier.h"
#include "Celebration.h"

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Celebration_Initialiser(TCelebration& donnees)
{
	TabFestivals_Initialiser(donnees.Festivals);
	TabFilms_Initialiser(donnees.Films);
	TabActeurs_Initialiser(donnees.Acteurs);
	TabRecompensesRealisateurs_Initialiser(donnees.RecompensesRealisateurs);
	TabRecompensesFilms_Initialiser(donnees.RecompensesFilms);
	TabRecompensesActeurs_Initialiser(donnees.RecompensesActeurs);
	donnees.IndiceFestival = -1;
	donnees.IndiceFilm = -1;
}

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Celebration_Detruire(TCelebration& donnees)
{
	TabFestivals_Detruire(donnees.Festivals);
	TabFilms_Detruire(donnees.Films);
	TabActeurs_Detruire(donnees.Acteurs);
	TabRecompensesRealisateurs_Detruire(donnees.RecompensesRealisateurs);
	TabRecompensesFilms_Detruire(donnees.RecompensesFilms);
	TabRecompensesActeurs_Detruire(donnees.RecompensesActeurs);
	donnees.IndiceFestival = -1;
	donnees.IndiceFilm = -1;
}

// Fonction "callback" de traitement des lignes lues lors du chargement des données de Celebration à partir du fichier texte des créatures (et milieux)
bool Celebration_TraiterChamps(long nombreChamps, const char** champs, void* contexte)
{
	TCelebration& donnees = *((TCelebration*)contexte);
	if (strcmp(champs[0], "FE") == 0)
	{
		donnees.IndiceFestival = -1;
		if (nombreChamps < 2) return true;
		const char* nomFestival = champs[1];
		TFestival festival;
		Festival_Initialiser(festival);
		if (Festival_Definir(festival, nomFestival))
		{
			donnees.IndiceFestival = TabFestivals_Rechercher(donnees.Festivals, festival, Festival_CMP_PAR_NOM);
			if ((donnees.IndiceFestival < 0) && TabFestivals_Ajouter(donnees.Festivals, festival))
			{
				donnees.IndiceFestival = TabFestivals_Nombre(donnees.Festivals) - 1;
			}
		}
		Festival_Detruire(festival);
	}
	else if (strcmp(champs[0], "FI") == 0)
	{
		donnees.IndiceFilm = -1;
		if (donnees.IndiceFestival < 0) return true;
		TFestival& festival = (TFestival&)TabFestivals_Element(donnees.Festivals, donnees.IndiceFestival);
		if (nombreChamps < 2) return true;
		const char* nomFilm = champs[1];
		TFilm film;
		Film_Initialiser(film);
		if (Film_DefinirFilm(film, nomFilm))
		{
			donnees.IndiceFilm = TabFilms_Rechercher(festival.FilmsSpecifiques, film, Film_CMP_PAR_NOM);
			if (TabFilms_Ajouter(festival.FilmsSpecifiques, film))
			{
				TabFilms_Ajouter(donnees.Films, film);
			}
		}
		Film_Detruire(film);
	}
	else if (strcmp(champs[0], "GE") == 0)
	{
		if (donnees.IndiceFestival < 0) return true;
		TFestival& festival = (TFestival&)TabFestivals_Element(donnees.Festivals, donnees.IndiceFestival);		
		if (donnees.IndiceFilm < 0) return true;
		TFilm& film = (TFilm&)TabFilms_Element(festival.FilmsSpecifiques, donnees.IndiceFestival);
		if (nombreChamps < 2) return true;
		const char* nomGenre = champs[1];
		Film_DefinirGenre(film, nomGenre);
	}
	else if (strcmp(champs[0], "RE") == 0)
	{
		if (donnees.IndiceFestival < 0) return true;
		TFestival& festival = (TFestival&)TabFestivals_Element(donnees.Festivals, donnees.IndiceFestival);
		if (donnees.IndiceFilm < 0) return true;
		TFilm& film = (TFilm&)TabFilms_Element(festival.FilmsSpecifiques, donnees.IndiceFestival);
		if (nombreChamps < 2) return true;
		const char* nomRealisateur = champs[1];
		Film_DefinirRealisateur(film, nomRealisateur);
	}
	else if (strcmp(champs[0], "AC") == 0)
	{
		if (donnees.IndiceFestival < 0) return true;
		TFestival& festival = (TFestival&)TabFestivals_Element(donnees.Festivals, donnees.IndiceFestival);
		if (donnees.IndiceFilm < 0) return true;
		TFilm& film = (TFilm&)TabFilms_Element(festival.FilmsSpecifiques, donnees.IndiceFestival);
		if (nombreChamps < 2) return true;
		const char* nomActeur = champs[1];
		TActeur acteur;
		Acteur_Initialiser(acteur);
		if (Acteur_Definir(acteur, nomActeur))
		{
			if (TabActeurs_Ajouter(film.ActeursSpecifiques, acteur))
			{
				TabActeurs_Ajouter(donnees.Acteurs, acteur);
			}
		}
		Acteur_Detruire(acteur);
	}
	else if (strcmp(champs[0], "RR") == 0)
	{
		if (donnees.IndiceFestival < 0) return true;
		TFilm& film = (TFilm&)TabFilms_Element(donnees.Films, donnees.IndiceFestival);
		if (nombreChamps < 2) return true;
		const char* nomRecompenseRealisateur = champs[1];
		TRecompenseRealisateur recompenseRealisateur;
		RecompenseRealisateur_Initialiser(recompenseRealisateur);
		if (RecompenseRealisateur_Definir(recompenseRealisateur, nomRecompenseRealisateur))
		{
			if (TabRecompensesRealisateurs_Ajouter(film.RecompensesRealisateursSpecifiques, recompenseRealisateur))
			{
				TabRecompensesRealisateurs_Ajouter(donnees.RecompensesRealisateurs, recompenseRealisateur);
			}
		}
		RecompenseRealisateur_Detruire(recompenseRealisateur);
	}
	else if (strcmp(champs[0], "RF") == 0)
	{
		if (donnees.IndiceFestival < 0) return true;
		TFilm& film = (TFilm&)TabFilms_Element(donnees.Films, donnees.IndiceFestival);

		if (nombreChamps < 2) return true;
		const char* nomRecompenseFilm = champs[1];
		TRecompenseFilm recompenseFilm;
		RecompenseFilm_Initialiser(recompenseFilm);
		if (RecompenseFilm_Definir(recompenseFilm, nomRecompenseFilm))
		{
			if (TabRecompensesFilms_Ajouter(film.RecompensesFilmsSpecifiques, recompenseFilm))
			{
				TabRecompensesFilms_Ajouter(donnees.RecompensesFilms, recompenseFilm);
			}
		}
		RecompenseFilm_Detruire(recompenseFilm);
	}
	else if (strcmp(champs[0], "RA") == 0)
	{
		if (donnees.IndiceFestival < 0) return true;
		TFilm& film = (TFilm&)TabFilms_Element(donnees.Films, donnees.IndiceFestival);
		if (nombreChamps < 3) return true;
		const char* nomRecompenseActeur = champs[1];
		const char* nomActeur = champs[2];
		TRecompenseActeur recompenseActeur;
		RecompenseActeur_Initialiser(recompenseActeur);
		if (RecompenseActeur_Definir(recompenseActeur, nomRecompenseActeur, nomActeur))
		{
			if (TabRecompensesActeurs_Ajouter(film.RecompensesActeursSpecifiques, recompenseActeur))
			{
				TabRecompensesActeurs_Ajouter(donnees.RecompensesActeurs, recompenseActeur);
			}
		}
		RecompenseActeur_Detruire(recompenseActeur);
	}
	return true;
}

// Fonction qui permet de charger toutes les données nécessaires à Celebration à partir du fichier des créatures (et milieux)
bool Celebration_Charger(TCelebration& donnees, const char* nomFichier)
{
	donnees.IndiceFestival = -1;
	if (!Fichier_ChargerChamps(nomFichier, Celebration_TraiterChamps, &donnees)) return false;
	TabFestivals_Trier(donnees.Festivals, Festival_CMP_PAR_NOM);
	TabFilms_Trier(donnees.Films, Film_CMP_PAR_NOM);
	for (long iFE = 0, nFE = TabFestivals_Nombre(donnees.Festivals); iFE < nFE; iFE++)
	{
		TFilm& f = (TFilm&)TabFilms_Element(donnees.Films, iFE);
		TabActeurs_Trier(f.ActeursSpecifiques, Acteur_CMP_PAR_NOM);
		TabRecompensesRealisateurs_Trier(f.RecompensesRealisateursSpecifiques, RecompenseRealisateur_CMP_PAR_NOM);
		TabRecompensesFilms_Trier(f.RecompensesFilmsSpecifiques, RecompenseFilm_CMP_PAR_NOM);
		TabRecompensesActeurs_Trier(f.RecompensesActeursSpecifiques, RecompenseActeur_CMP_PAR_NOM);
	}
	TabFilms_Trier(donnees.Films, Film_CMP_PAR_NOM);
	TabActeurs_Trier(donnees.Acteurs, Acteur_CMP_PAR_NOM);
	TabRecompensesRealisateurs_Trier(donnees.RecompensesRealisateurs, RecompenseRealisateur_CMP_PAR_NOM);
	TabRecompensesFilms_Trier(donnees.RecompensesFilms, RecompenseFilm_CMP_PAR_NOM);
	TabRecompensesActeurs_Trier(donnees.RecompensesActeurs, RecompenseActeur_CMP_PAR_NOM);
	return true;
}
