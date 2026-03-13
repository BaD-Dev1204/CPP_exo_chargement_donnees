#ifndef Celebration_H
#define Celebration_H

#include "Festival.h"
#include "Film.h"
#include "Acteur.h"
#include "RecompenseRealisateur.h"
#include "RecompenseFilm.h"
#include "RecompenseActeur.h"

// Structure qui regroupe toutes les données nécessaires aux traitements Celebration
typedef struct
{
	// --- pour les traitements demandés ---
	TTabFestivals Festivals;
	TTabFilms Films;
	TTabActeurs Acteurs;
	TTabRecompensesRealisateurs RecompensesRealisateurs;
	TTabRecompensesFilms RecompensesFilms;
	TTabRecompensesActeurs RecompensesActeurs;
	// --- pour la phase de chargement ---
	long IndiceFestival;
	long IndiceFilm;
} TCelebration;

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Celebration_Initialiser(TCelebration& donnees);

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Celebration_Detruire(TCelebration& donnees);

// Fonction qui permet de charger toutes les données nécessaires à Celebration à partir du fichier des festivals (et milieux)
bool Celebration_Charger(TCelebration& donnees, const char* nomFichier);

#endif//Celebration_H
