#include "BisConsole.h"
#include "Fichier.h"
#include "Chaine.h"
#include <Windows.h>

// Fonction qui permet de trouver le chemin absolu vers un fichier de données contenu dans le sous-répertoire spécifié
// Remarques : ne peut pas être utilisé dans une application multi-tâche !
const char* Fichier_CheminAbsoluVers(const char* nomSousRepertoire, const char* nomFichier)
{
	if ((nomSousRepertoire == NULL) || (nomFichier == NULL)) return NULL;
	static char resultat[1000 + 1];
	char nomRepertoire[1000 + 1];
	GetModuleFileNameA(NULL, nomRepertoire, sizeof(nomRepertoire));
	while (true)
	{
		char* separateur = strrchr(nomRepertoire, '\\');
		if (separateur == NULL) return NULL;
		*separateur = 0;
		strcpy(resultat, nomRepertoire);
		strcat(resultat, "\\");
		strcat(resultat, nomSousRepertoire);
		DWORD attributs = GetFileAttributesA(resultat);
		if ((attributs != INVALID_FILE_ATTRIBUTES) && ((attributs & FILE_ATTRIBUTE_DIRECTORY) == FILE_ATTRIBUTE_DIRECTORY))
		{
			// Répertoire des données trouvé
			strcat(resultat, "\\");
			strcat(resultat, nomFichier);
			return resultat;
		}
	}
}

// Fonction qui permet de charger des données lues à partir d'un fichier texte, ligne par ligne, et utilisant une fonction de "callback" pour traiter chaque ligne lue ; le premier paramètre de cette fonction de "callback" correspond à la ligne lue, le second à la longueur de cette ligne, et le troisième au contexte d'appel
bool Fichier_ChargerLigne(const char* nomFichier, bool(*traiterLigne)(char*,long,void*), void* contexte)
{
	// Vérification de validité du nom du fichier
	if ((nomFichier == NULL) || (*nomFichier == 0)) return false;
	// Tentative d'ouverture du fichier texte en lecture seule
	FILE* fichier = fopen(nomFichier, "rt");
	if (fichier == NULL) return false;
	// Initialisation de la gestion du "buffer" dynamique de lecture, pour le stockage d'une ligne
	const long incrementTaille = 100;
	char* ligne = (char*)malloc(incrementTaille * sizeof(char));
	if (ligne == NULL) { fclose(fichier); return false; }
	long tailleLigne = incrementTaille;
	long longueurLigne = 0;
	// Boucle de lecture du contenu du fichier
	while (!feof(fichier))
	{
		// Tentative de lecture d'une ligne (complètement ou partiellement) à partir de la position courante dans le fichier texte ouvert
		if ((fgets(ligne + longueurLigne, tailleLigne - longueurLigne, fichier) == NULL) && !feof(fichier)) { free(ligne); fclose(fichier); return false; }
		// Calcul de la longueur de la ligne
		longueurLigne += (long)strlen(ligne + longueurLigne);
		// Vérification de la fin de ligne atteinte ou non
		if ((longueurLigne == 0) || (ligne[longueurLigne - 1] != '\n'))
		{
			if (!feof(fichier))
			{
				// Tentative d'accroissement de la taille du "buffer" de lecture de ligne
				void* nouvelleAdresse = realloc(ligne, (tailleLigne + incrementTaille) * sizeof(char));
				if (nouvelleAdresse == NULL) { free(ligne); fclose(fichier); return false; }
				ligne = (char*)nouvelleAdresse;
				tailleLigne += incrementTaille;
				// On continue la lecture de la ligne en cours
				continue;
			}
		}
		else
		{
			// Élimination du \n de fin de ligne
			ligne[--longueurLigne] = 0;
		}
		// On réalise le traitement de la ligne via la fonction de "callback" avec son contexte
		if (!traiterLigne(ligne, longueurLigne, contexte)) break;
		// Réinitialisation de la longueur de la ligne à 0, pour indiquer que l'on repart avec une ligne vide
		longueurLigne = 0;
	}
	// On libère le "buffer" de lecture de ligne
	free(ligne);
	// On referme le fichier
	fclose(fichier);
	// On indique la réussite du "chargement"
	return true;
}

// Structure utilisée comme contexte par les fonctions Fichier_ChargerChamps et Fichier_ChargerChamps_TraiterLigne
typedef struct
{
	bool(*TraiterChamps)(long,const char**,void*);
	void* Contexte;
} TFichier_ChargerChamps_TraiterLigne_Contexte;

// Fonction de traitement de ligne pour réaliser la fonction Fichier_ChargerChamps
bool Fichier_ChargerChamps_TraiterLigne(char* ligne, long longueurLigne, void* contexte)
{
	TFichier_ChargerChamps_TraiterLigne_Contexte& ctx = *((TFichier_ChargerChamps_TraiterLigne_Contexte*)contexte);
	long nombreChamps = 1;
	const char** champs = (const char**)malloc(nombreChamps * sizeof(char*));
	if (champs == NULL) return false;
	champs[0] = (const char*)ligne;
	for (char* car = ligne; *car != 0; car++)
	{
		if (*car == '\t')
		{
			void* nouvelleAdresse = realloc(champs, (nombreChamps + 1) * sizeof(char*));
			if (nouvelleAdresse == NULL) { free(champs); return false; }
			champs = (const char**)nouvelleAdresse;
			*car = 0;
			champs[nombreChamps] = (const char*)(car + 1);
			nombreChamps++;
		}
	}
	bool resultat = ctx.TraiterChamps(nombreChamps, champs, ctx.Contexte);
	free(champs);
	return resultat;
}

// Fonction qui permet de charger des données lues à partir d'un fichier texte, ligne par ligne, et utilisant une fonction de "callback" pour traiter chaque ligne lue comme un tableau de champs dont le séparateur est le caractère de tabulation ; le premier paramètre de cette fonction de "callback" correspond au nombre de champs récupérés de la ligne lue (>= 1), le second est un tableau de pointeurs vers les différents champs composant la ligne lue, et le troisième correspond au contexte d'appel
bool Fichier_ChargerChamps(const char* nomFichier, bool(*traiterChamps)(long,const char**,void*), void* contexte)
{
	TFichier_ChargerChamps_TraiterLigne_Contexte ctx;
	ctx.TraiterChamps = traiterChamps;
	ctx.Contexte = contexte;
	return Fichier_ChargerLigne(nomFichier, Fichier_ChargerChamps_TraiterLigne, &ctx);
}

// Fonction qui permet de créer un fichier HTML pour exporter des résultats
bool Fichier_ExporterHtml(const char* nomFichier, const char* titre, void(*genererContenu)(FILE*,void*), void* contexte, const char* styleComplementaire)
{
	if (styleComplementaire == NULL) styleComplementaire = "";
	// Vérification de validité du nom du fichier
	if ((nomFichier == NULL) || (*nomFichier == 0)) return false;
	// Tentative d'ouverture du fichier texte en lecture seule
	FILE* fichier = fopen(nomFichier, "w+t");
	if (fichier == NULL) return false;
	fprintf(fichier, "<!doctype html><html><head><meta charset=\"iso-8859-1\"/><meta http-equiv=\"content-type\" content=\"text/html;charset=iso-8859-1\"/><title>%s</title></head><style>html,body{width:100%%;height:100%%;margin:0px}body{display:table}body>*{display:table-row;background-color:rgba(0,0,0,0.35)}main{height:100%%;background-color:rgba(255,255,255,0.5)}header{text-align:center}main>*{margin:0.5em}table,th,td{border-style:solid;border-width:1px;border-color:black;border-collapse:collapse}%s</style><body><header><h1>%s</h1></header><main>\n", titre, styleComplementaire, titre);
	genererContenu(fichier, contexte);
	fprintf(fichier, "\n</main><footer><p>Fichier généré</p></footer></body></html>");
	fclose(fichier);
	return true;
}

// Fonction qui tente d'ouvrir le "document" spécifié avec l'application dédiée
bool Fichier_Ouvrir(const char* nomFichier)
{
	// Vérification de validité du nom du fichier
	if ((nomFichier == NULL) || (*nomFichier == 0)) return false;
	// Création d'une copie du nom de fichier
	const char* debutCommande = "explorer.exe "; // le début de la commande pour exécuter l'explorateur de fichier de Windows suivi de quelque chose
	long longueurCommande = (long)strlen(debutCommande);
	TChaine commande;
	Chaine_Initialiser(commande);
	Chaine_Definir(commande, "", longueurCommande + (long)strlen(nomFichier)); // réservation d'une chaîne d'une longueur suffisante que pour y stocker le début de la commande suivi du nom de fichier
	sprintf(commande, "%s%s", debutCommande, nomFichier);
	// Remplacement dans la copie du nom de fichier des / par des \.
	for (char* c = commande + longueurCommande; *c != 0; c++)
	{
		if (*c == '/') *c = '\\';
	}
	// Tentative d'ouverture par exécution de la commande demandant à l'explorateur de fichier de Windows de trouver l'application associée au type du fichier spécifié (selon son extension)
	__pragma(warning(push))
	__pragma(warning(disable:28159))
	WinExec(commande, SW_NORMAL);
	__pragma(warning(pop))
	// Destruction de la copie du nom de fichier
	Chaine_Detruire(commande);
	return true;
}
