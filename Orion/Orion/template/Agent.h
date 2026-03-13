#ifndef Agent_H
#define Agent_H

#include "Officier.h"
#include "Specialisation.h"

// Structure qui regroupe toutes les données nécessaires aux traitements Agent
typedef struct
{
	// --- pour les traitements demandés ---
	TTabOfficiers Officiers;
	TTabSpecialisations Specialisations;
	// --- pour la phase de chargement ---
	long IndiceOfficier;
} TAgent;

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Agent_Initialiser(TAgent& donnees);

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Agent_Detruire(TAgent& donnees);

// Fonction qui permet de charger toutes les données nécessaires à Agent à partir du fichier des créatures (et Specialisationx)
bool Agent_Charger(TAgent& donnees, const char* nomFichier);

#endif//Agent_H
