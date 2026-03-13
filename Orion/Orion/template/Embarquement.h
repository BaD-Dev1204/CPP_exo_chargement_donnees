#ifndef Embarquement_H
#define Embarquement_H

#include "Vaisseau.h"
#include "Poste.h"

// Structure qui regroupe toutes les données nécessaires aux traitements Embarquement
typedef struct
{
	// --- pour les traitements demandés ---
	TTabVaisseaux Vaisseaux;
	TTabPostes Postes;
	// --- pour la phase de chargement ---
	long IndiceVaisseau;
} TEmbarquement;

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Embarquement_Initialiser(TEmbarquement& donnees);

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Embarquement_Detruire(TEmbarquement& donnees);

// Fonction qui permet de charger toutes les données nécessaires à Embarquement à partir du fichier des Vaisseaux (et Postes)
bool Embarquement_Charger(TEmbarquement& donnees, const char* nomFichier);

#endif//Embarquement_H
