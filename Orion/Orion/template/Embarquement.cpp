#include "BisConsole.h"
#include "Fichier.h"
#include "Tableau.h"
#include "Embarquement.h"

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Embarquement_Initialiser(TEmbarquement& donnees)
{
	TabVaisseaux_Initialiser(donnees.Vaisseaux);
	TabPostes_Initialiser(donnees.Postes);
	donnees.IndiceVaisseau = -1;
}

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Embarquement_Detruire(TEmbarquement& donnees)
{
	TabVaisseaux_Detruire(donnees.Vaisseaux);
	TabPostes_Detruire(donnees.Postes);
	donnees.IndiceVaisseau = -1;
}

// Fonction "callback" de traitement des lignes lues lors du chargement des données de Embarquement à partir du fichier texte des vaisseaus (et Postes)
bool Embarquement_TraiterChamps(long nombreChamps, const char** champs, void* contexte)
{
	TEmbarquement& donnees = *((TEmbarquement*)contexte);
	if (strcmp(champs[0], "V") == 0)
	{
		donnees.IndiceVaisseau = -1;
		if (nombreChamps < 2) return true;
		const char* nomVaisseau = champs[1];
		TVaisseau Vaisseau;
		Vaisseau_Initialiser(Vaisseau);
		if (Vaisseau_Definir(Vaisseau, nomVaisseau))
		{
			donnees.IndiceVaisseau = TabVaisseaux_Rechercher(donnees.Vaisseaux, Vaisseau, Vaisseau_CMP_PAR_NOM);
			if ((donnees.IndiceVaisseau < 0) && TabVaisseaux_Ajouter(donnees.Vaisseaux, Vaisseau))
			{
				donnees.IndiceVaisseau = TabVaisseaux_Nombre(donnees.Vaisseaux) - 1;
			}
		}
		Vaisseau_Detruire(Vaisseau);
	}
	else if (strcmp(champs[0], "P") == 0)
	{
		if (donnees.IndiceVaisseau < 0) return true;
		TVaisseau& Vaisseau = (TVaisseau&)TabVaisseaux_Element(donnees.Vaisseaux, donnees.IndiceVaisseau);
		if (nombreChamps < 3) return true;
		const char* nomGrade = champs[1];
		const char* nomPoste = champs[2];
		TPoste Poste;
		Poste_Initialiser(Poste);
		if (Poste_Definir(Poste, nomGrade, nomPoste))
		{
			if (TabPostes_Ajouter(Vaisseau.PostesOccupes, Poste))
			{
				TabPostes_Ajouter(donnees.Postes, Poste);
			}
		}
		Poste_Detruire(Poste);
	}
	return true;
}

// Fonction qui permet de charger toutes les données nécessaires à Embarquement à partir du fichier des vaisseaus (et Postes)
bool Embarquement_Charger(TEmbarquement& donnees, const char* nomFichier)
{
	donnees.IndiceVaisseau = -1;
	if (!Fichier_ChargerChamps(nomFichier, Embarquement_TraiterChamps, &donnees)) return false;
	TabVaisseaux_Trier(donnees.Vaisseaux, Vaisseau_CMP_PAR_NOM);
	for (long iC = 0, nC = TabVaisseaux_Nombre(donnees.Vaisseaux); iC < nC; iC++)
	{
		TVaisseau& c = (TVaisseau&)TabVaisseaux_Element(donnees.Vaisseaux, iC);
		TabPostes_Trier(c.PostesOccupes, Poste_CMP_PAR_NOM);
	}
	TabPostes_Trier(donnees.Postes, Poste_CMP_PAR_NOM);
	return true;
}
