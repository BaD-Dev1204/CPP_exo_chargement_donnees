#include "BisConsole.h"
#include "TraitementChaine.h"


//Fonction permettant de reprendre une partie de chaîne
char* substr(char* chaineSource, int pos, int len) {
	// Retourne la sous-chaine de la chaine chaineSource 
	// depuis la position pos sur la longueur len

	char* dest = NULL;
	if (len > 0) {
		/* allocation et mise à zéro */
		dest = (char*)calloc(len + 1, 1);
		/* vérification de la réussite de l'allocation*/
		if (NULL != dest) {
			strncat(dest, chaineSource + pos, len);
		}
	}
	return dest;
}

/*
Fontion permettant de supprimer des caractères dans  une chaine
Chaine est la chaine a traiter,
On initialise au début de celle ci 2 pointeurs
Un de lecture qui va parcourir la chaine.
Un d'écriture qui recevra la valeur de celui de lecture et ne sera incrémenté que si la valeur lue est différente de celle a supprimer.
*/
char* SupprimeCarChaine(char* Chaine, char Car)
{
	char* Pe; // Pointeur  d'écriture
	char* Pl;  // Pointeur de lecture

	if (Chaine != NULL)
	{
		Pe = Chaine;  // Initialise les pointeurs en début de chaine
		Pl = Chaine;
		while (*Pl)  // Parcours toute la chaine (Arrêt sur 0 terminal)
		{
			if (*Pl != Car)  // Si car lu différent de celui a supprimer, 
			{
				*Pe = *Pl;  // on le copie et incrément le pointeur d'écriture
				Pe++;
			}
			Pl++;        // incrément le pointeur de lecture
		}
		*Pe = 0;        // Termine la chaine
	}
	return(Chaine);
}
