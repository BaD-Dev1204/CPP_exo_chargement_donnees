#include "BisConsole.h"
#include "Interface.h"
#include "Casting.h"
#include "Fichier.h"
#include <Windows.h>
#include "Catalographie.h"

void ListerFilms(const TTabFilms& Films);
void ListerActeurs(const TTabActeurs& Acteurs);
void ListerActeursParFilm(const TTabFilms& Films);
void ListerGenres(const TTabGenres& Genres);
void ListerFilmsParGenre(const TTabGenres& Genres);

int choixMenu;
bool sortie = false;

void main()
{
	TCasting donnees;
	Casting_Initialiser(donnees);
	TCatalographie donnees_2;
	Catalographie_Initialiser(donnees_2);
	if (Casting_Charger(donnees,Fichier_CheminAbsoluVers("Donnees", "base_casting.txt")) && Catalographie_Charger(donnees_2, Fichier_CheminAbsoluVers("Donnees", "base_catalographie.txt")))
	{
		do
		{

			console_clear();

			printf("                                             Filmographie\n");
			printf("                                             ============\n");
			printf("\n");
			printf("\nVeuillez sélectionner votre choix parmi les propositions ci-dessous :\n");
			printf("\n1 : Afficher la liste des films\n");
			printf("2 : Afficher la liste des acteurs\n");
			printf("3 : Afficher la liste des acteurs par film(s)\n");
			printf("4 : Afficher la liste des genres\n");
			printf("5 : Afficher la liste des film(s) par genre(s)\n");
			printf("6 : Quitter l'application\n");
			printf("\nVotre choix : ");
			scanf("%ld\n", &choixMenu);

			switch (choixMenu)
			{
			case 1:
				ListerFilms(donnees.Films);
				break;
			case 2:
				ListerActeurs(donnees.Acteurs);
				break;
			case 3:
				ListerActeursParFilm(donnees.Films);
				break;
			case 4:
				ListerGenres(donnees_2.Genres);
				break;
			case 5:
				ListerFilmsParGenre(donnees_2.Genres);
				break;
			case 6:
				sortie = true;
				break;
			default:
				printf("Vous devez choisir parmi la sélection proposée !");
				break;
			}
		} while ((sortie == false) /* && (AppuyerSur(TOUCHE_RETURN, "revenir au menu")*/);
	}
	Casting_Detruire(donnees);
	Catalographie_Detruire(donnees_2);
}



void ListerActeurs(const TTabActeurs& Acteurs)
{
	console_clear();
	printf("               Liste des Acteurs\n");
	printf("               =================\n");
	printf("\n");
	for (long iM = 0, nM = TabActeurs_Nombre(Acteurs); iM < nM; iM++)
	{
		const TActeur& m = TabActeurs_Element(Acteurs, iM);
		printf("Acteur %ld/%ld : %s\n",
			iM + 1, nM, Acteur_Nom(m));
	}
	AppuyerSur(TOUCHE_ESCAPE, "revenir au menu principal");
}

void ListerFilms(const TTabFilms& Films)
{
	console_clear();
	printf("               Liste des Films\n");
	printf("               =================\n");
	printf("\n");
	for (long iM = 0, nM = TabFilms_Nombre(Films); iM < nM; iM++)
	{
		const TFilm& m = TabFilms_Element(Films, iM);
		printf("Films %ld/%ld : %s\n",
			iM + 1, nM, Film_Nom(m));
	}
	AppuyerSur(TOUCHE_ESCAPE, "revenir au menu principal");
}

void ListerActeursParFilm(const TTabFilms& films)
{
	console_clear();
	printf("               Liste des films\n");
	printf("               ===================\n");
	for (long iC = 0, nC = TabFilms_Nombre(films); iC < nC; iC++)
	{
		const TFilm& c = TabFilms_Element(films, iC);
		printf("\nfilm %ld/%ld :\n* nom : %s\n", iC + 1, nC, Film_Nom(c));
		long nM = TabActeurs_Nombre(c.ActeursSpecifiques);
		if (nM >= 1)
		{
			printf("* %ld Acteur%s spécifique%s :\n", nM, (nM >= 2) ? "s" : "", (nM >= 2) ? "s" : "");
			for (long iM = 0; iM < nM; iM++)
			{
				const TActeur& m = TabActeurs_Element(c.ActeursSpecifiques, iM);
				printf("  - %s\n", Acteur_Nom(m));
			}
		}
		else
		{
			printf("* aucun Acteur spécifique\n");
		}
		if (iC < (nC - 1)) AppuyerSur(TOUCHE_ESPACE, "continuer");
	}
	AppuyerSur(TOUCHE_ESCAPE, "revenir au menu principal");
}
void ListerGenres(const TTabGenres& Genres)
{
	console_clear();
	printf("               Liste des Genres\n");
	printf("               =================\n");
	printf("\n");
	for (long iM = 0, nM = TabGenres_Nombre(Genres); iM < nM; iM++)
	{
		const TGenre& m = TabGenres_Element(Genres, iM);
		printf("Genres %ld/%ld : %s\n",
			iM + 1, nM, Genre_Nom(m));
	}
	AppuyerSur(TOUCHE_ESCAPE, "revenir au menu principal");
}

void ListerFilmsParGenre(const TTabGenres& Genres)
{
	console_clear();
	printf("               Liste des Genres\n");
	printf("               ===================\n");
	for (long iC = 0, nC = TabGenres_Nombre(Genres); iC < nC; iC++)
	{
		const TGenre& c = TabGenres_Element(Genres, iC);
		printf("\ngenre %ld/%ld :\n* nom : %s\n", iC + 1, nC, Genre_Nom(c));
		long nM = TabFilms_Nombre(c.FilmsSpecifiques);
		if (nM >= 1)
		{
			printf("* %ld Film%s spécifique%s :\n", nM, (nM >= 2) ? "s" : "", (nM >= 2) ? "s" : "");
			for (long iM = 0; iM < nM; iM++)
			{
				const TFilm& m = TabFilms_Element(c.FilmsSpecifiques, iM);
				printf("  - %s\n", Film_Nom(m));
			}
		}
		else
		{
			printf("* aucun Film spécifique\n");
		}
		if (iC < (nC - 1)) AppuyerSur(TOUCHE_ESPACE, "continuer");
	}
	AppuyerSur(TOUCHE_ESCAPE, "revenir au menu principal");
}

