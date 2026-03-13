#ifndef Catalographie_H
#define Catalographie_H

#include "Genre.h"
#include "Film.h"

// Structure qui regroupe toutes les données nécessaires aux traitements Catalographie
typedef struct
{
	// --- pour les traitements demandés ---
	TTabGenres Genres;
	TTabFilms Films;
	// --- pour la phase de chargement ---
	long IndiceGenre;
} TCatalographie;

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Catalographie_Initialiser(TCatalographie& donnees);

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Catalographie_Detruire(TCatalographie& donnees);

// Fonction qui permet de charger toutes les données nécessaires à Catalographie à partir du fichier des créatures (et Films)
bool Catalographie_Charger(TCatalographie& donnees, const char* nomFichier);

#endif//Catalographie_H