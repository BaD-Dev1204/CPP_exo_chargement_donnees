#ifndef Casting_H
#define Casting_H

#include "Film.h"
#include "Acteur.h"

// Structure qui regroupe toutes les données nécessaires aux traitements Casting
typedef struct
{
	// --- pour les traitements demandés ---
	TTabFilms Films;
	TTabActeurs Acteurs;
	// --- pour la phase de chargement ---
	long IndiceFilm;
} TCasting;

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Casting_Initialiser(TCasting& donnees);

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Casting_Detruire(TCasting& donnees);

// Fonction qui permet de charger toutes les données nécessaires à Casting à partir du fichier des films (et Acteurs)
bool Casting_Charger(TCasting& donnees, const char* nomFichier);

#endif//Casting_H

