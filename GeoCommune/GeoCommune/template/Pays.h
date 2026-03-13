#ifndef Pays_H
#define Pays_H

#include "Entite.h"
#include "Commune.h"
#include "Zone.h"
#include "Releve.h"
// Structure qui regroupe toutes les données nécessaires aux traitements Pays
typedef struct
{
	// --- pour les traitements demandés ---
	TTabEntites Entites;
	TTabCommunes Communes;
	TTabZones Zones;
	TTabReleves Releves;
	// --- pour la phase de chargement ---
	long IndiceEntite;
	long IndiceCommune;
	long IndiceZone;

} TPays;

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Pays_Initialiser(TPays& donnees);

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Pays_Detruire(TPays& donnees);

// Fonction qui permet de charger toutes les données nécessaires à Pays à partir du fichier des entites (et Communes)
bool Pays_Charger(TPays& donnees, const char* nomFichier);

#endif//Pays_H