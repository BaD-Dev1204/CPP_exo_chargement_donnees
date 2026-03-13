#include "BisConsole.h"
#include "Fichier.h"
#include "Tableau.h"
#include "Agent.h"

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Agent_Initialiser(TAgent& donnees)
{
	TabOfficiers_Initialiser(donnees.Officiers);
	TabSpecialisations_Initialiser(donnees.Specialisations);
	donnees.IndiceOfficier = -1;
}

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Agent_Detruire(TAgent& donnees)
{
	TabOfficiers_Detruire(donnees.Officiers);
	TabSpecialisations_Detruire(donnees.Specialisations);
	donnees.IndiceOfficier = -1;
}

// Fonction "callback" de traitement des lignes lues lors du chargement des données de Agent à partir du fichier texte des créatures (et Specialisations)
bool Agent_TraiterChamps(long nombreChamps, const char** champs, void* contexte)
{
	TAgent& donnees = *((TAgent*)contexte);
	if (strcmp(champs[0], "O") == 0)
	{
		donnees.IndiceOfficier = -1;
		if (nombreChamps < 2) return true;
		const char* nomOfficier = champs[1];
		TOfficier Officier;
		Officier_Initialiser(Officier);
		if (Officier_Definir(Officier, nomOfficier))
		{
			donnees.IndiceOfficier = TabOfficiers_Rechercher(donnees.Officiers, Officier, Officier_CMP_PAR_NOM);
			if ((donnees.IndiceOfficier < 0) && TabOfficiers_Ajouter(donnees.Officiers, Officier))
			{
				donnees.IndiceOfficier = TabOfficiers_Nombre(donnees.Officiers) - 1;
			}
		}
		Officier_Detruire(Officier);
	}
	else if (strcmp(champs[0], "S") == 0)
	{
		if (donnees.IndiceOfficier < 0) return true;
		TOfficier& Officier = (TOfficier&)TabOfficiers_Element(donnees.Officiers, donnees.IndiceOfficier);
		if (nombreChamps < 2) return true;
		const char* nomSpecialisation = champs[1];
		TSpecialisation Specialisation;
		Specialisation_Initialiser(Specialisation);
		if (Specialisation_Definir(Specialisation, nomSpecialisation))
		{
			if (TabSpecialisations_Ajouter(Officier.SpecialisationsSpecifiques, Specialisation))
			{
				TabSpecialisations_Ajouter(donnees.Specialisations, Specialisation);
			}
		}
		Specialisation_Detruire(Specialisation);
	}
	return true;
}

// Fonction qui permet de charger toutes les données nécessaires à Agent à partir du fichier des créatures (et Specialisations)
bool Agent_Charger(TAgent& donnees, const char* nomFichier)
{
	donnees.IndiceOfficier = -1;
	if (!Fichier_ChargerChamps(nomFichier, Agent_TraiterChamps, &donnees)) return false;
	TabOfficiers_Trier(donnees.Officiers, Officier_CMP_PAR_NOM);
	for (long iC = 0, nC = TabOfficiers_Nombre(donnees.Officiers); iC < nC; iC++)
	{
		TOfficier& c = (TOfficier&)TabOfficiers_Element(donnees.Officiers, iC);
		TabSpecialisations_Trier(c.SpecialisationsSpecifiques, Specialisation_CMP_PAR_NOM);
	}
	TabSpecialisations_Trier(donnees.Specialisations, Specialisation_CMP_PAR_NOM);
	return true;
}
