#include "BisConsole.h"
#include "Interface.h"
#include "Embarquement.h"
#include "Agent.h"
#include "Alter.h"
#include "Fichier.h"
#include <Windows.h>


void ListerVaisseaux(const TTabVaisseaux& Vaisseaux);
void ListerOfficers(const TTabOfficiers& Officiers);
void ListerCompetences(const TTabCompetences& Competences);

int choixMenu;
bool sortie = false;

void main()
{
	TEmbarquement donnees_Embarquement;
	Embarquement_Initialiser(donnees_Embarquement);
	TAgent donnees_Agent;
	Agent_Initialiser(donnees_Agent);
	TAlter donnees_Alter;
	Alter_Initialiser(donnees_Alter);
	if (Embarquement_Charger(donnees_Embarquement, Fichier_CheminAbsoluVers("Donnees", "orion.txt")),
		Agent_Charger(donnees_Agent, Fichier_CheminAbsoluVers("Donnees", "orion.txt")),
		Alter_Charger(donnees_Alter, Fichier_CheminAbsoluVers("Donnees", "orion.txt")))
	{
		do
		{

			console_clear();

			printf("                                             Orion\n");
			printf("                                             =====\n");
			printf("\n");
			printf("\nVeuillez sélectionner votre choix parmi les propositions ci-dessous :\n");
			printf("\n1 : Afficher la liste des vaisseaux\n");
			printf("2 : Afficher la liste des officiers \n");
			printf("3 : Afficher la liste des compétences\n");
			printf("4 : Quitter l'application\n");
			printf("\nVotre choix : ");
			scanf("%ld\n", &choixMenu);

			switch (choixMenu)
			{
			case 1:
				ListerVaisseaux(donnees_Embarquement.Vaisseaux);
				break;
			case 2:
				ListerOfficers(donnees_Agent.Officiers);
				break;
			case 3:
				ListerCompetences(donnees_Alter.Competences);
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
	Embarquement_Detruire(donnees_Embarquement);
	Agent_Detruire(donnees_Agent);
	Alter_Detruire(donnees_Alter);
}

void ListerVaisseaux(const TTabVaisseaux& vaisseaux)
{
	console_clear();
	printf("\n");
	printf("               Liste des vaisseaux et des postes occupés par les officiers\n");
	printf("               ===========================================================\n");
	for (long iV = 0, nV = TabVaisseaux_Nombre(vaisseaux); iV < nV; iV++)
	{
		const TVaisseau& v = TabVaisseaux_Element(vaisseaux, iV);
		printf("\nNom du vaisseau : \"%s\"\n",
			Vaisseau_Nom(v));
		long nP = TabPostes_Nombre(v.PostesOccupes);
		if (nP >= 1)
		{
			printf("* %ld Poste%s spécifique%s :\n", nP, (nP >= 2) ? "s" : "", (nP >= 2) ? "s" : "");
			for (long iP = 0; iP < nP; iP++)
			{
				const TPoste& p = TabPostes_Element(v.PostesOccupes, iP);
				printf("  - poste occupé par \"%s\" au grade de \"%s\"\n", Poste_Grade(p), Poste_Nom(p));
			}
		}
		else
		{
			printf("* aucun poste spécifique occupé\n");
		}
		if (iV < (nV - 1)) AppuyerSur(TOUCHE_ESPACE, "continuer");
	}
	AppuyerSur(TOUCHE_ESCAPE, "revenir au menu principal");
}

void ListerOfficers(const TTabOfficiers& Officiers)
{
	console_clear();
	printf("\n");
	printf("               Liste des officiers et de leurs spécialisations \n");
	printf("               ===========================================================\n");
	for (long iV = 0, nV = TabOfficiers_Nombre(Officiers); iV < nV; iV++)
	{
		const TOfficier& v = TabOfficiers_Element(Officiers, iV);
		printf("\nNom de l'officier : \"%s\"\n",
			Officier_Nom(v));
		long nP = TabSpecialisations_Nombre(v.SpecialisationsSpecifiques);
		if (nP >= 1)
		{
			printf("* %ld Spécialisation%s spécifique%s :\n", nP, (nP >= 2) ? "s" : "", (nP >= 2) ? "s" : "");
			for (long iP = 0; iP < nP; iP++)
			{
				const TSpecialisation& p = TabSpecialisations_Element(v.SpecialisationsSpecifiques, iP);
				printf("  - La spécialisation \"%s\" est attribuée à l'officier\n", Specialisation_Nom(p));
			}
		}
		else
		{
			printf("* aucune spécialisation spécifique occupé\n");
		}
		if (iV < (nV - 1)) AppuyerSur(TOUCHE_ESPACE, "continuer");
	}
	AppuyerSur(TOUCHE_ESCAPE, "revenir au menu principal");
}

void ListerCompetences(const TTabCompetences& Competences)
{
	console_clear();
	printf("\n");
	printf("               Liste des compétences et de leurs bonus \n");
	printf("               ===========================================================\n");
	for (long iV = 0, nV = TabCompetences_Nombre(Competences); iV < nV; iV++)
	{
		const TCompetence& v = TabCompetences_Element(Competences, iV);
		printf("\nNom de la compétence : \"%s\"\n",
			Competence_Nom(v));
		long nP = TabGrades_Nombre(v.GradesSpecifiques);
		if (nP >= 1)
		{
			printf("* %ld Grade%s spécifique%s :\n", nP, (nP >= 2) ? "s" : "", (nP >= 2) ? "s" : "");
			for (long iP = 0; iP < nP; iP++)
			{
				const TGrade& p = TabGrades_Element(v.GradesSpecifiques, iP);
				printf("  - Le grade \"%s\" possede le bonus \"%ld\" \n", Grade_Nom(p),Grade_PuissanceBonus(p));
			}
		}
		else
		{
			printf("* aucune compétence spécifique trouvée\n");
		}
		if (iV < (nV - 1)) AppuyerSur(TOUCHE_ESPACE, "continuer");
	}
	AppuyerSur(TOUCHE_ESCAPE, "revenir au menu principal");
}