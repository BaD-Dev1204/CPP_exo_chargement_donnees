#include "BisConsole.h"
#include "Fichier.h"
#include "Alter.h"

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Alter_Initialiser(TAlter& donnees)
{
	TabCompetences_Initialiser(donnees.Competences);
	TabGrades_Initialiser(donnees.Grades);
	donnees.IndiceCompetence = -1;
}

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Alter_Detruire(TAlter& donnees)
{
	TabCompetences_Detruire(donnees.Competences);
	TabGrades_Detruire(donnees.Grades);
	donnees.IndiceCompetence = -1;
}

// Fonction "callback" de traitement des lignes lues lors du chargement des données de Alter à partir du fichier texte des créatures (et Grades)
bool Alter_TraiterChamps(long nombreChamps, const char** champs, void* contexte)
{
	TAlter& donnees = *((TAlter*)contexte);
	if (strcmp(champs[0], "C") == 0)
	{
		donnees.IndiceCompetence = -1;
		if (nombreChamps < 2) return true;
		const char* nomCompetence = champs[1];
		TCompetence Competence;
		Competence_Initialiser(Competence);
		if (Competence_Definir(Competence, nomCompetence))
		{
			donnees.IndiceCompetence = TabCompetences_Rechercher(donnees.Competences, Competence, Competence_CMP_PAR_NOM);
			if ((donnees.IndiceCompetence < 0) && TabCompetences_Ajouter(donnees.Competences, Competence))
			{
				donnees.IndiceCompetence = TabCompetences_Nombre(donnees.Competences) - 1;
			}
		}
		Competence_Detruire(Competence);
	}
	else if (strcmp(champs[0], "B") == 0)
	{
		if (donnees.IndiceCompetence < 0) return true;
		TCompetence& Competence = (TCompetence&)TabCompetences_Element(donnees.Competences, donnees.IndiceCompetence);
		if (nombreChamps < 3) return true;
		const char* nomGrade = champs[1];
		char* valeur = (char*)champs[2];
		short puissanceBonus = (short)atol(valeur);
		TGrade Grade;
		Grade_Initialiser(Grade);
		if (Grade_Definir(Grade, nomGrade, puissanceBonus))
		{
			if (TabGrades_Ajouter(Competence.GradesSpecifiques, Grade))
			{
				TabGrades_Ajouter(donnees.Grades, Grade);
			}
		}
		Grade_Detruire(Grade);
	}
	return true;
}

// Fonction qui permet de charger toutes les données nécessaires à Alter à partir du fichier des créatures (et Grades)
bool Alter_Charger(TAlter& donnees, const char* nomFichier)
{
	donnees.IndiceCompetence = -1;
	if (!Fichier_ChargerChamps(nomFichier, Alter_TraiterChamps, &donnees)) return false;
	TabCompetences_Trier(donnees.Competences, Competence_CMP_PAR_NOM);
	for (long iC = 0, nC = TabCompetences_Nombre(donnees.Competences); iC < nC; iC++)
	{
		TCompetence& c = (TCompetence&)TabCompetences_Element(donnees.Competences, iC);
		TabGrades_Trier(c.GradesSpecifiques, Grade_CMP_PAR_NOM);
	}
	TabGrades_Trier(donnees.Grades, Grade_CMP_PAR_NOM);
	return true;
}
