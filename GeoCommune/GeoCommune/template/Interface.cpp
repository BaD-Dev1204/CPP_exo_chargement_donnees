#include "BisConsole.h"
#include <limits.h>
#include <float.h>
#include "Interface.h"
#include "Conversion.h"

long EncoderEntier()
{
	return EncoderEntier(LONG_MIN, LONG_MAX, true);
}

long EncoderEntier(bool accepterZero)
{
	return EncoderEntier(LONG_MIN, LONG_MAX, accepterZero);
}

long EncoderEntier(long borneMinimale, long borneMaximale)
{
	return EncoderEntier(borneMinimale, borneMaximale, true);
}

long EncoderEntier(long borneMinimale, long borneMaximale, bool accepterZero)
{
	if (borneMinimale > borneMaximale)
	{
		long temp = borneMinimale;
		borneMinimale = borneMaximale;
		borneMaximale = temp;
	}
	long valeurEncodee;
	while (true)
	{
		char chaineEncodee[254 + 1];
		printf("\n> ");
		gets(chaineEncodee);
		if (!ConvertirEntier(chaineEncodee, valeurEncodee))
		{
			printf("Vous devez encoder une valeur entière !");
		}
		else if (!accepterZero && (valeurEncodee == 0))
		{
			printf("Vous devez encoder une valeur différente de zéro !");
		}
		else if (valeurEncodee < borneMinimale)
		{
			printf("Vous devez encoder une valeur plus grande ou égale à %ld !", borneMinimale);
		}
		else if (valeurEncodee > borneMaximale)
		{
			printf("Vous devez encoder une valeur plus petite ou égale à %ld !", borneMaximale);
		}
		else
		{
			return valeurEncodee;
		}
	}
	return valeurEncodee;
}

short EncoderEntier16b()
{
	return EncoderEntier16b(SHRT_MIN, SHRT_MAX, true);
}

short EncoderEntier16b(bool accepterZero)
{
	return EncoderEntier16b(SHRT_MIN, SHRT_MAX, accepterZero);
}

short EncoderEntier16b(short borneMinimale, short borneMaximale)
{
	return EncoderEntier16b(borneMinimale, borneMaximale, true);
}

short EncoderEntier16b(short borneMinimale, short borneMaximale, bool accepterZero)
{
	if (borneMinimale > borneMaximale)
	{
		short temp = borneMinimale;
		borneMinimale = borneMaximale;
		borneMaximale = temp;
	}
	short valeurEncodee;
	while (true)
	{
		char chaineEncodee[254 + 1];
		printf("\n> ");
		gets(chaineEncodee);
		if (!ConvertirEntier(chaineEncodee, valeurEncodee))
		{
			printf("Vous devez encoder une valeur entière !");
		}
		else if (!accepterZero && (valeurEncodee == 0))
		{
			printf("Vous devez encoder une valeur différente de zéro !");
		}
		else if (valeurEncodee < borneMinimale)
		{
			printf("Vous devez encoder une valeur plus grande ou égale à %d !", borneMinimale);
		}
		else if (valeurEncodee > borneMaximale)
		{
			printf("Vous devez encoder une valeur plus petite ou égale à %d !", borneMaximale);
		}
		else
		{
			return valeurEncodee;
		}
	}
	return valeurEncodee;
}

__int64 EncoderEntier64b()
{
	return EncoderEntier64b(LLONG_MIN, LLONG_MAX, true);
}

__int64 EncoderEntier64b(bool accepterZero)
{
	return EncoderEntier64b(LLONG_MIN, LLONG_MAX, accepterZero);
}

__int64 EncoderEntier64b(__int64 borneMinimale, __int64 borneMaximale)
{
	return EncoderEntier64b(borneMinimale, borneMaximale, true);
}

__int64 EncoderEntier64b(__int64 borneMinimale, __int64 borneMaximale, bool accepterZero)
{
	if (borneMinimale > borneMaximale)
	{
		__int64 temp = borneMinimale;
		borneMinimale = borneMaximale;
		borneMaximale = temp;
	}
	__int64 valeurEncodee;
	while (true)
	{
		char chaineEncodee[254 + 1];
		printf("\n> ");
		gets(chaineEncodee);
		if (!ConvertirEntier(chaineEncodee, valeurEncodee))
		{
			printf("Vous devez encoder une valeur entière !");
		}
		else if (!accepterZero && (valeurEncodee == 0))
		{
			printf("Vous devez encoder une valeur différente de zéro !");
		}
		else if (valeurEncodee < borneMinimale)
		{
			printf("Vous devez encoder une valeur plus grande ou égale à %I64d !", borneMinimale);
		}
		else if (valeurEncodee > borneMaximale)
		{
			printf("Vous devez encoder une valeur plus petite ou égale à %I64d !", borneMaximale);
		}
		else
		{
			return valeurEncodee;
		}
	}
	return valeurEncodee;
}

double EncoderReel()
{
	return EncoderReel(-DBL_MAX, true, DBL_MAX, true, true);
}

double EncoderReel(bool accepterZero)
{
	return EncoderReel(-DBL_MAX, true, DBL_MAX, true, accepterZero);
}

double EncoderReel(double borneMinimale, double borneMaximale)
{
	return EncoderReel(borneMinimale, true, borneMaximale, true, true);
}

double EncoderReel(double borneMinimale, double borneMaximale, bool accepterZero)
{
	return EncoderReel(borneMinimale, true, borneMaximale, true, accepterZero);
}

double EncoderReel(double borneMinimale, bool accepterBorneMinimale, double borneMaximale, bool accepterBorneMaximale)
{
	return EncoderReel(borneMinimale, accepterBorneMinimale, borneMaximale, accepterBorneMaximale, true);
}

double EncoderReel(double borneMinimale, bool accepterBorneMinimale, double borneMaximale, bool accepterBorneMaximale, bool accepterZero)
{
	if (borneMinimale > borneMaximale)
	{
		double temp = borneMinimale;
		borneMinimale = borneMaximale;
		borneMaximale = temp;
	}
	double valeurEncodee;
	while (true)
	{
		char chaineEncodee[254 + 1];
		printf("\n> ");
		gets(chaineEncodee);
		if (!ConvertirReel(chaineEncodee, valeurEncodee))
		{
			printf("Vous devez encoder une valeur réelle !");
		}
		else if (!accepterZero && (valeurEncodee == 0.0))
		{
			printf("Vous devez encoder une valeur différente de zéro !");
		}
		else if (accepterBorneMinimale && (valeurEncodee < borneMinimale))
		{
			printf("Vous devez encoder une valeur plus grande ou égale à %lg !", borneMinimale);
		}
		else if (!accepterBorneMinimale && (valeurEncodee <= borneMinimale))
		{
			printf("Vous devez encoder une valeur strictement plus grande que %lg !", borneMinimale);
		}
		else if (accepterBorneMaximale && (valeurEncodee > borneMaximale))
		{
			printf("Vous devez encoder une valeur plus petite ou égale à %lg !", borneMaximale);
		}
		else if (!accepterBorneMaximale && (valeurEncodee >= borneMaximale))
		{
			printf("Vous devez encoder une valeur strictement plus petite que %lg !", borneMaximale);
		}
		else
		{
			return valeurEncodee;
		}
	}
}

const char*	EncoderChaine()
{
	return EncoderChaine(NULL, 0, 254, false);
}

const char*	EncoderChaine(long longueurMinimale, long longueurMaximale)
{
	return EncoderChaine(NULL, longueurMinimale, longueurMaximale, false);
}

const char*	EncoderChaine(bool ignorerEspacesSuperflus)
{
	return EncoderChaine(NULL, 0, 254, ignorerEspacesSuperflus);
}

const char*	EncoderChaine(long longueurMinimale, long longueurMaximale, bool ignorerEspacesSuperflus)
{
	return EncoderChaine(NULL, longueurMinimale, longueurMaximale, ignorerEspacesSuperflus);
}

const char*	EncoderChaine(const char* caracteresAcceptables)
{
	return EncoderChaine(caracteresAcceptables, 0, 254, false);
}

const char*	EncoderChaine(const char* caracteresAcceptables, long longueurMinimale, long longueurMaximale)
{
	return EncoderChaine(caracteresAcceptables, longueurMinimale, longueurMaximale, false);
}

const char*	EncoderChaine(const char* caracteresAcceptables, bool ignorerEspacesSuperflus)
{
	return EncoderChaine(caracteresAcceptables, 0, 254, ignorerEspacesSuperflus);
}

const char*	EncoderChaine(const char* caracteresAcceptables, long longueurMinimale, long longueurMaximale, bool ignorerEspacesSuperflus)
{
	static char chaineEncodee[254 + 1]; // Variable globale, mais connue que localement dans cette fonction
	if (longueurMinimale < 0) longueurMinimale = 0; else if (longueurMinimale > 254) longueurMinimale = 254;
	if (longueurMaximale < 0) longueurMaximale = 0; else if (longueurMaximale > 254) longueurMaximale = 254;
	if (longueurMinimale > longueurMaximale)
	{
		long temp = longueurMinimale;
		longueurMinimale = longueurMaximale;
		longueurMaximale = temp;
	}
	if ((caracteresAcceptables != NULL) && (*caracteresAcceptables == 0)) caracteresAcceptables = NULL;
	while (true)
	{
		printf("\n> ");
		gets(chaineEncodee);
		const char* debutChaine = chaineEncodee;
		if (ignorerEspacesSuperflus)
		{
			while (*debutChaine == ' ') debutChaine++;
		}
		long longueurChaine = (long)strlen(debutChaine);
		if (ignorerEspacesSuperflus && (longueurChaine > 0))
		{
			const char* finChaine = debutChaine + longueurChaine; // En partant du marqueur de fin de chaîne ...
			while (finChaine[-1] == ' ') finChaine--; // ... on recule vers le début de la chaîne tant que le caractère qui précède la position actuelle est un espace
			*((char*)finChaine) = 0; // On place le marqueur de fin de chaîne sur le caractère qui précède la série d'espaces de fin de chaîne ; ((char*)finChaine) permet d'indiquer que dans cette instruction, on considère le pointeur finChaine comme pointant vers un espace non constant, donc modifiable ; cette technique a été utilisée dans cette fonction pour cette variable, car c'est le seul endroit où il fallait modifier un caractère de la chaîne encodée par l'utilisateur
			longueurChaine = (long)(finChaine - debutChaine); // Recalcul de la longueur de la chaîne "modifiée"
		}
		if (longueurChaine < longueurMinimale)
		{
			printf("Vous devez encoder une chaîne d'au moins %ld caractère%s !", longueurMinimale, (longueurMinimale >= 2) ? "s" : "");
		}
		else if (longueurChaine > longueurMaximale)
		{
			printf("Vous devez encoder une chaîne d'au plus %ld caractère%s !", longueurMaximale, (longueurMaximale >= 2) ? "s" : "");
		}
		else
		{
			if (caracteresAcceptables != NULL)
			{
				char caracteresIllicites[254 * 3 + 1];
				long longueurIllicites = 0;
				caracteresIllicites[0] = 0;
				for (const char* car = debutChaine; *car != 0; car++)
				{
					if (strchr(caracteresAcceptables, *car) == NULL)
					{
						// Vérification si le caractère courant et non acceptable (*car) est déjà repris dans la chaîne caracteresIllicites
						bool caractereIlliciteExistant = false;
						for (const char* carIll = caracteresIllicites; (carIll - caracteresIllicites) < longueurIllicites; carIll += 3)
						{
							if (*carIll == *car)
							{
								caractereIlliciteExistant = true;
								break;
							}
						}
						if (!caractereIlliciteExistant)
						{
							// Ajout du caractère courant et non acceptable (*car) en fin de la chaîne caracteresIllicites ; avec un préfixe ", " si il est ajouté après un autre caractère illicite
							if (longueurIllicites > 0)
							{
								strcpy(caracteresIllicites + longueurIllicites, ", ");
								longueurIllicites += 2;
							}
							caracteresIllicites[longueurIllicites++] = *car;
							caracteresIllicites[longueurIllicites] = 0;
						}
					}
				}
				if (*caracteresIllicites != 0)
				{
					printf("Le ou les caractères suivants ne sont pas autorisés : %s !", caracteresIllicites);
				}
				else
				{
					return debutChaine;
				}
			}
			else
			{
				return debutChaine;
			}
		}
	}
}

bool AppuyerSur(char codeCaractere, const char* action)
{
	if ((action == NULL) || (action[0] == 0)) return false;
	char representationTouche[6 + 1]; // ESCAPE, ESPACE, RETURN, A
	if ((codeCaractere < 0) || (codeCaractere > 32))
	{
		representationTouche[0] = codeCaractere; // Ecriture en début de chaîne du caractère affichable qui est attendu
		representationTouche[1] = 0; // Ajout du marqueur de fin de chaîne après le dernier caractère utile
	}
	else
	{
		switch (codeCaractere)
		{
		case TOUCHE_ESCAPE:
			strcpy(representationTouche, "ESCAPE");
			break;
		case TOUCHE_ESPACE:
			strcpy(representationTouche, "ESPACE");
			break;
		case TOUCHE_RETURN:
			strcpy(representationTouche, "RETURN");
			break;
		default:
			return false;
		}
	}
	printf("\nVeuillez appuyer sur la touche %s pour %s", representationTouche, action);
    while (getch() != codeCaractere); // Permet d'attendre que l'utilisateur appuie sur une touche ; la fonction retourne le code du caractère à la touche enfoncée si possible, sinon 0 ; si getch retourne 0, il faut refaire appel à getch pour obtenir un autre code (~ code de touche dépendant de l'OS)
	printf("\n");
	return true;
}

bool RepondreOuiNon(const char* question)
{
	printf("%s", question);
	while (true)
	{
		switch(getch())
		{
		case 'O':
		case 'o':
			printf(" Oui\n");
			return true;
		case 'N':
		case 'n':
			printf(" Non\n");
			return false;
		}
	}
}
