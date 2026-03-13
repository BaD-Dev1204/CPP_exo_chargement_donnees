#include "BisConsole.h"
#include "Interface.h"
#include "Celebration.h"
#include "Fichier.h"
#include <Windows.h>

void ListerFestivals(const TTabFestivals& Festival);
void ListerActeurs(const TTabActeurs& Acteurs);
void ListerFilms(const TTabFilms& Films);

int choixMenu;
bool sortie = false;

void main()
{
	TCelebration donnees;
	Celebration_Initialiser(donnees);

	if (Celebration_Charger(donnees, Fichier_CheminAbsoluVers("Donnees", "donnees.txt")))
	{
		do
		{

			console_clear();

			printf("                                             Cinémania\n");
			printf("                                             ============\n");
			printf("\n");
			printf("\nVeuillez sélectionner votre choix parmi les propositions ci-dessous :\n");
			printf("\n1 : Afficher la liste des Festivals\n");
			printf("6 : Quitter l'application\n");
			printf("\nVotre choix : ");
			scanf("%ld\n", &choixMenu);

			switch (choixMenu)
			{
			case 1:
				ListerFestivals(donnees.Festivals);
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
	Celebration_Detruire(donnees);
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
			iM + 1, nM, Film_NomFilm(m));
	}
	AppuyerSur(TOUCHE_ESCAPE, "revenir au menu principal");
}

void ListerFestivals(const TTabFestivals& Festivals)
{
	console_clear();
	printf("               Liste des Festivals\n");
	printf("               ===================\n");
	for (long iFe = 0, nFe = TabFestivals_Nombre(Festivals); iFe < nFe; iFe++)
	{
		const TFestival& fe = TabFestivals_Element(Festivals, iFe);
		printf("\nFestival %ld/%ld :\n* nom : %s\n", iFe + 1, nFe, Festival_Nom(fe));
		long nFi = TabFilms_Nombre(fe.FilmsSpecifiques);
		if(nFi >= 1)
		{
			printf("* %ld Film%s spécifique%s :\n", nFi, (nFi >= 2) ? "s" : "", (nFi >= 2) ? "s" : "");
			for (long iFi = 0; iFi < nFi; iFi++)
			{
				const TFilm& fi = TabFilms_Element(fe.FilmsSpecifiques, iFi);
				printf("  - %s\n", Film_NomFilm(fi));
			}

		}
		else
		{
		printf("* aucun Film spécfique\n");
		}
		if(iFe < (nFe - 1)) AppuyerSur(TOUCHE_ESPACE, "continuer");
	}
	AppuyerSur(TOUCHE_ESCAPE, "revenir au menu principal");
}