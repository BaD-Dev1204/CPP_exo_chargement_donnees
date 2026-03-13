#ifndef Alter_H
#define Alter_H

#include "Competence.h"
#include "Grade.h"

// Structure qui regroupe toutes les données nécessaires aux traitements Alter
typedef struct
{
	// --- pour les traitements demandés ---
	TTabCompetences Competences;
	TTabGrades Grades;
	// --- pour la phase de chargement ---
	long IndiceCompetence;
} TAlter;

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Alter_Initialiser(TAlter& donnees);

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Alter_Detruire(TAlter& donnees);

// Fonction qui permet de charger toutes les données nécessaires à Alter à partir du fichier des créatures (et Grades)
bool Alter_Charger(TAlter& donnees, const char* nomFichier);

#endif//Alter_H

