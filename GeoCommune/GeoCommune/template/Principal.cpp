#include "BisConsole.h"
#include "Interface.h"
#include "Pays.h"
#include "Fichier.h"
#include <Windows.h>

void ListerEntites(const TTabEntites& Entites);
void ListerCommunes(const TTabCommunes& Communes);
void ListerZones(const TTabZones& Zones);
void ListerEntiteComplete(const TTabEntites& Entites);

int choixMenu;
bool sortie = false;

void main()
{
	TPays donneesPays;
	Pays_Initialiser(donneesPays);
	if (Pays_Charger(donneesPays, Fichier_CheminAbsoluVers("Donnees", "geo.txt")))
	{
		do
		{

			console_clear();

			printf("                                             Géo Commune\n");
			printf("                                             ============\n");
			printf("\n");
			printf("\nVeuillez sélectionner votre choix parmi les propositions ci-dessous :\n");
			printf("\n1 : Afficher la liste des Entités\n");
			printf("\n2 : Afficher la liste des Communes\n");
			printf("\n3 : Afficher la liste des Zones\n");
			printf("\n4 : Afficher la liste des Relevés\n");
			printf("\n5 : Afficher la liste des Entités Complète\n");
			printf("6 : Quitter l'application\n");
			printf("\nVotre choix : ");
			scanf("%ld\n", &choixMenu);

			switch (choixMenu)
			{
			case 1:
				ListerEntites(donneesPays.Entites);
				break;
			case 2:
				ListerCommunes(donneesPays.Communes);
				break;
			case 3:
				ListerZones(donneesPays.Zones);
				break;
			case 4:

				break;
			case 5:
				ListerEntiteComplete(donneesPays.Entites);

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
	Pays_Detruire(donneesPays);
}


void ListerEntites(const TTabEntites& Entites)
{
	console_clear();
	printf("               Liste des Entites\n");
	printf("               =================\n");
	printf("\n");
	for (long iE = 0, nE = TabEntites_Nombre(Entites); iE < nE; iE++)
	{
		const TEntite& e = TabEntites_Element(Entites, iE);
		printf("Entite %ld/%ld : %s\n",
			iE + 1, nE, Entite_NomEntite(e));
	}
	AppuyerSur(TOUCHE_ESCAPE, "revenir au menu principal");
}

void ListerCommunes(const TTabCommunes& Communes)
{
	console_clear();
	printf("               Liste des Communes\n");
	printf("               =================\n");
	printf("\n");
	for (long iC = 0, nC = TabCommunes_Nombre(Communes); iC < nC; iC++)
	{
		const TCommune& c = TabCommunes_Element(Communes, iC);
		printf("Commune %ld/%ld : %s\n",
			iC + 1, nC, Commune_NomCommune(c));
	}
	AppuyerSur(TOUCHE_ESCAPE, "revenir au menu principal");
}

void ListerZones(const TTabZones& Zones)
{
	console_clear();
	printf("               Liste des Zones\n");
	printf("               =================\n");
	printf("\n");
	for (long iZ = 0, nZ = TabZones_Nombre(Zones); iZ < nZ; iZ++)
	{
		const TZone& z = TabZones_Element(Zones, iZ);
		printf("Zone %ld/%ld : %s\n",
			iZ + 1, nZ, Zone_NomZone(z));
	}
	AppuyerSur(TOUCHE_ESCAPE, "revenir au menu principal");
}

void ListerEntiteComplete(const TTabEntites& Entites)
{
	console_clear();
	printf("\n");
	printf("               Liste Festivals et des films\n");
	printf("               ============================\n");
	for (long iE = 0, nE = TabEntites_Nombre(Entites); iE < nE; iE++)
	{
		const TEntite& e = TabEntites_Element(Entites, iE);

		printf("\Entité : %s\n",
			Entite_NomEntite(e));
		printf("====================================\n");
		long nC = TabCommunes_Nombre(e.Communes);
		if (nC >= 1)
		{
			printf("\n* %ld Commune%s :\n\n", nC, (nC >= 2) ? "s" : "", (nC >= 2) ? "s" : "");
			for (long iC = 0; iC < nC; iC++)
			{
				const TCommune& c = TabCommunes_Element(e.Communes, iC);
				printf(" - Nom de la commmune : \"%s\"\n", Commune_NomCommune(c));

				long nZ = TabZones_Nombre(c.Zones);
				if (nZ >= 1)
				{
					printf("\n* %ld Zone%s :\n\n", nZ, (nZ >= 2) ? "s" : "", (nZ >= 2) ? "s" : "");
					for (long iZ = 0; iZ < nZ; iZ++)
					{
						const TZone& z = TabZones_Element(c.Zones, iZ);
						printf(" - Nom de la Zone : \"%s\"\n", Zone_NomZone(z));

						long nR = TabReleves_Nombre(z.Releves);
						if (nR >=1)
						{
							printf("\n* %ld Relevé%s :\n\n", nR, (nR >= 2) ? "s" : "", (nR >= 2) ? "s" : "");
							for (long iR = 0; iR < nR; iR++)
							{
								const TReleve& r = TabReleves_Element(z.Releves, iR);
								printf(" - Année du relevé : \"%ld\"\n - Superficie : \"%lf\"\n", Releve_Annee(r), Releve_Superficie(r));
							}
						}
						else
						{
							printf("* Aucun relevé\n");
						}
					}

				}
				else
				{
					printf("* Aucune zone\n");
				}	
			}
		}
		else
		{
			printf("* Aucune commune\n");
		}
		printf("---------------------------------------\n");
	}
	AppuyerSur(TOUCHE_ESCAPE, "revenir au menu principal");
}

