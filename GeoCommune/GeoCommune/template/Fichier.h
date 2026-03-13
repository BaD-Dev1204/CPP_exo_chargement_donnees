#ifndef FICHIER_H
#define FICHIER_H

// Fonction qui permet de trouver le chemin absolu vers un fichier de données contenu dans le sous-répertoire spécifié
const char* Fichier_CheminAbsoluVers(const char* nomSousRepertoire, const char* nomFichier);

// Fonction qui permet de charger des données lues à partir d'un fichier texte, ligne par ligne, et utilisant une fonction de "callback" pour traiter chaque ligne lue ; le premier paramètre de cette fonction de "callback" correspond à la ligne lue, le second à la longueur de cette ligne, et le troisième au contexte d'appel
bool Fichier_ChargerLigne(const char* nomFichier, bool(*traiterLigne)(char*,long,void*), void* contexte);

// Fonction qui permet de charger des données lues à partir d'un fichier texte, ligne par ligne, et utilisant une fonction de "callback" pour traiter chaque ligne lue comme un tableau de champs dont le séparateur est le caractère de tabulation ; le premier paramètre de cette fonction de "callback" correspond au nombre de champs récupérés de la ligne lue (>= 1), le second est un tableau de pointeurs vers les différents champs composant la ligne lue, et le troisième correspond au contexte d'appel
bool Fichier_ChargerChamps(const char* nomFichier, bool(*traiterChamps)(long,const char**,void*), void* contexte);

// Fonction qui permet de créer un fichier HTML pour exporter des résultats
bool Fichier_ExporterHtml(const char* nomFichier, const char* titre, void(*genererContenu)(FILE*,void*), void* contexte, const char* styleComplementaire = NULL);

// Fonction qui tente d'ouvrir le "document" spécifié avec l'application dédiée
bool Fichier_Ouvrir(const char* nomFichier);

#endif//FICHIER_H
