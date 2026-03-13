#include "BisConsole.h"
#include "Chaine.h"

// Constructeur permettant d'initialiser une chaîne de caractères
void Chaine_Initialiser(TChaine& chaine)
{
	chaine = NULL;
}


// Destructeur permettant de libérer une chaîne de caractères
void Chaine_Detruire(TChaine& chaine)
{
	if (chaine != NULL)
	{
		free(chaine);
		chaine = NULL;
	}
}


// Fonction qui permet de définir/modifier une chaîne de caractères
bool Chaine_Definir(TChaine& chaine, const char* texte, long longueurTexte)
{
	if (texte == NULL) return false;
	if (longueurTexte < 0) longueurTexte = (long)strlen(texte);
	void* nouvelleAdresse = (chaine == NULL)
		? malloc((longueurTexte + 1) * sizeof(char)) // le + 1 est nécessaire pour comptabiliser le marqueur de fin de chaîne (\0)
		: realloc(chaine, (longueurTexte + 1) * sizeof(char));
	if (nouvelleAdresse == NULL) return false;
	chaine = (char*)nouvelleAdresse;
	strcpy(chaine, texte);
	return true;
}
