#include "BisConsole.h"
#include "Fichier.h"
#include "Pays.h"

// Constructeur qui permet d'initialiser les données de l'entité spécifiée
void Pays_Initialiser(TPays& donnees)
{
	TabEntites_Initialiser(donnees.Entites);
	TabCommunes_Initialiser(donnees.Communes);
	TabZones_Initialiser(donnees.Zones);
	TabReleves_Initialiser(donnees.Releves);
	donnees.IndiceEntite = -1;
	donnees.IndiceCommune = -1;
	donnees.IndiceZone = -1;

}

// Destructeur qui permet de libérer les ressources utilisées par l'entité spécifiée
void Pays_Detruire(TPays& donnees)
{
	TabEntites_Detruire(donnees.Entites);
	TabCommunes_Detruire(donnees.Communes);
	TabZones_Detruire(donnees.Zones);
	TabReleves_Detruire(donnees.Releves);
	donnees.IndiceEntite = -1;
	donnees.IndiceCommune = -1;
	donnees.IndiceZone = -1;
}

// Fonction "callback" de traitement des lignes lues lors du chargement des données de Pays à partir du fichier texte des entités (et Communes)
bool Pays_TraiterChamps_EC(long nombreChamps, const char** champs, void* contexte)
{
	TPays& donnees = *((TPays*)contexte);
	if (strcmp(champs[0], "E") == 0)
	{
		donnees.IndiceEntite = -1;
		if (nombreChamps < 2) return true;
		const char* nomEntite = champs[1];
		TEntite Entite;
		Entite_Initialiser(Entite);
		if (Entite_Definir(Entite, nomEntite))
		{
			donnees.IndiceEntite = TabEntites_Rechercher(donnees.Entites, Entite, ENTITE_CMP_NOMENTITE);
			if ((donnees.IndiceEntite < 0) && TabEntites_Ajouter(donnees.Entites, Entite))
			{
				donnees.IndiceEntite = TabEntites_Nombre(donnees.Entites) - 1;
			}
		}
		Entite_Detruire(Entite);
	}
	else if (strcmp(champs[0], "C") == 0)
	{
		if (donnees.IndiceEntite < 0) return true;
		TEntite& Entite = (TEntite&)TabEntites_Element(donnees.Entites, donnees.IndiceEntite);
		if (nombreChamps < 2) return true;
		const char* nomCommune = champs[1];
		TCommune Commune;
		Commune_Initialiser(Commune);
		if (Commune_Definir(Commune, nomCommune))
		{
			if (TabCommunes_Ajouter(Entite.Communes, Commune))
			{
				TabCommunes_Ajouter(donnees.Communes, Commune);
			}
		}
		Commune_Detruire(Commune);
	}
	return true;
}

bool Pays_TraiterChamps_CZR(long nombreChamps, const char** champs, void* contexte)
{
	TPays& donnees = *((TPays*)contexte);
	if (strcmp(champs[0], "C") == 0)
	{
		//donnees.IndiceEntites = -1;
		//donnees.IndiceCommune = -1;
		TCommune& Commune = (TCommune&)TabCommunes_Element(donnees.Communes, donnees.IndiceCommune);
		if (nombreChamps < 2) return true;
		const char* nomCommune = champs[1];
		Commune_Initialiser(Commune);
		if (Commune_Definir(Commune, nomCommune))
		{
			long nE = TabEntites_Nombre(donnees.Entites);
			for (long iE = 0; iE < nE; iE++)
			{
				const TEntite& e = TabEntites_Element(donnees.Entites, iE);
				long iC = TabCommunes_Rechercher(e.Communes, Commune, COMMUNE_CMP_NOMCOMMUNE);
				if (iC >= 0)
				{
					donnees.IndiceEntite = iE;
					donnees.IndiceCommune = iC;
					break;
				}
			}
		}
		Commune_Detruire(Commune);
	}
	else if (strcmp(champs[0], "Z") == 0)
	{
		donnees.IndiceZone = -1;
		if (donnees.IndiceEntite < 0) return true;
		TEntite& Entite = (TEntite&)TabEntites_Element(donnees.Entites, donnees.IndiceEntite);
		if (donnees.IndiceCommune < 0) return true;
		TCommune& Commune = (TCommune&)TabCommunes_Element(Entite.Communes, donnees.IndiceCommune);
		if (nombreChamps < 2) return true;
		const char* nomZone = champs[1];
		TZone zone;
		Zone_Initialiser(zone);
		if (Zone_Definir(zone, nomZone))
		{
			donnees.IndiceZone = TabZones_Rechercher(Commune.Zones, zone, ZONE_CMP_NOMZONE);
			if ((donnees.IndiceZone < 0) && TabZones_Ajouter(Commune.Zones, zone))
			{
				donnees.IndiceZone = TabZones_Nombre(Commune.Zones) - 1;
			}
		}
		Zone_Detruire(zone);
	}
	else if (strcmp(champs[0], "R") == 0)
	{
		if (donnees.IndiceEntite < 0) return true;
		TEntite& Entite = (TEntite&)TabEntites_Element(donnees.Entites, donnees.IndiceEntite);
		if (donnees.IndiceCommune < 0) return true;
		TCommune& Commune = (TCommune&)TabCommunes_Element(Entite.Communes, donnees.IndiceCommune);
		if (donnees.IndiceZone < 0) return true;
		TZone& Zone = (TZone&)TabZones_Element(Commune.Zones, donnees.IndiceZone);
		if (nombreChamps < 3) return true;
		const char* nomAnnee = champs[1];
		short annee = (short)atol(nomAnnee);
		const char* nomSuperficie = champs[2];
		double superficie = (double)atof(nomSuperficie);
		TReleve releve;
		Releve_Initialiser(releve);
		if (Releve_Definir(releve, annee, superficie))
		{
			if (TabReleves_Ajouter(Zone.Releves, releve))
			{
				TabReleves_Ajouter(donnees.Releves, releve);
			}
		}Releve_Detruire(releve);
	}
	return true;
}

// Fonction qui permet de charger toutes les données nécessaires à Pays à partir du fichier des entités (et Communes)
bool Pays_Charger(TPays& donnees, const char* nomFichier)
{
	donnees.IndiceEntite = -1;
	if (!Fichier_ChargerChamps(nomFichier, Pays_TraiterChamps_EC, &donnees)
		&& !Fichier_ChargerChamps(nomFichier, Pays_TraiterChamps_CZR, &donnees)) return false;
	TabEntites_Trier(donnees.Entites, ENTITE_CMP_NOMENTITE);
	for (long iC = 0, nC = TabEntites_Nombre(donnees.Entites); iC < nC; iC++)
	{
		TEntite& c = (TEntite&)TabEntites_Element(donnees.Entites, iC);
		TabCommunes_Trier(c.Communes, COMMUNE_CMP_NOMCOMMUNE);
	}
	TabCommunes_Trier(donnees.Communes, COMMUNE_CMP_NOMCOMMUNE);
	return true;
}
