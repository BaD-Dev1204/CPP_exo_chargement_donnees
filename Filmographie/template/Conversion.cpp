#include "BisConsole.h"
#include "Conversion.h"

bool ConvertirEntier(const char* chaine, long& valeur, bool ignorerEspaces, long longueurMaximale)
{
	if (chaine == NULL) return false;
	if (ignorerEspaces) while (*chaine == ' ') chaine++;
	long valeurLimite = 0x7fffffff / 10; // 2147483647 / 10 = 214748364
	long chiffreLimite = 0x7fffffff % 10; // 2147483647 % 10 = 7
	bool estNegatif = false;
	if (*chaine == '+')
	{
		chaine++;
	}
	else if (*chaine == '-')
	{
		chiffreLimite++;
		estNegatif = true;
		chaine++;
	}
	if (*chaine == 0) return false;
	// chaine
	//  V
	// +-+-+-+--+
	// |2|9|1|\0|
	// +-+-+-+--+
	valeur = 0;
	while (*chaine != 0)
	{
		if ((*chaine < '0') || (*chaine > '9'))
		{
			if ((*chaine == ' ') && ignorerEspaces)
			{
				while (*chaine == ' ') chaine++;
				if (*chaine == 0) break;
			}
			return false;
		}
		if (valeur > valeurLimite) return false;
	    long chiffre = *chaine - '0';
		if (valeur == valeurLimite)
		{
			if (chiffre == chiffreLimite)
			{
				if (estNegatif)
				{
					valeur = -valeurLimite * 10 - chiffreLimite;
					return true;
				}
			}
			else if (chiffre > chiffreLimite)
			{
				return false;
			}
		}
		valeur = (valeur * 10) + chiffre;
		chaine++;
	}
	if (estNegatif) valeur = -valeur;
	return true;
}

bool ConvertirEntier(const char* chaine, __int64& valeur, bool ignorerEspaces, long longueurMaximale)
{
	if (chaine == NULL) return false;
	if (ignorerEspaces) while (*chaine == ' ') chaine++;
	__int64 valeurLimite = 0x7fffffffffffffff / 10;
	__int64 chiffreLimite = 0x7fffffffffffffff % 10;
	bool estNegatif = false;
	if (*chaine == '+')
	{
		chaine++;
	}
	else if (*chaine == '-')
	{
		chiffreLimite++;
		estNegatif = true;
		chaine++;
	}
	if (*chaine == 0) return false;
	valeur = 0;
	while (*chaine != 0)
	{
		if ((*chaine < '0') || (*chaine > '9'))
		{
			if ((*chaine == ' ') && ignorerEspaces)
			{
				while (*chaine == ' ') chaine++;
				if (*chaine == 0) break;
			}
			return false;
		}
		if (valeur > valeurLimite) return false;
	    __int64 chiffre = *chaine - '0';
		if (valeur == valeurLimite)
		{
			if (chiffre == chiffreLimite)
			{
				if (estNegatif)
				{
					valeur = -valeurLimite * 10 - chiffreLimite;
					return true;
				}
			}
			else if (chiffre > chiffreLimite)
			{
				return false;
			}
		}
		valeur = (valeur * 10) + chiffre;
		chaine++;
	}
	if (estNegatif) valeur = -valeur;
	return true;
}

bool ConvertirEntier(const char* chaine, short& valeur, bool ignorerEspaces, long longueurMaximale)
{
	if (chaine == NULL) return false;
	if (ignorerEspaces) while (*chaine == ' ') chaine++;
	short valeurLimite = 0x7fff / 10;
	short chiffreLimite = 0x7fff % 10;
	bool estNegatif = false;
	if (*chaine == '+')
	{
		chaine++;
	}
	else if (*chaine == '-')
	{
		chiffreLimite++;
		estNegatif = true;
		chaine++;
	}
	if (*chaine == 0) return false;
	valeur = 0;
	while (*chaine != 0)
	{
		if ((*chaine < '0') || (*chaine > '9'))
		{
			if ((*chaine == ' ') && ignorerEspaces)
			{
				while (*chaine == ' ') chaine++;
				if (*chaine == 0) break;
			}
			if (estNegatif) valeur = -valeur;
			return false;
		}
		if (valeur > valeurLimite) return false;
	    short chiffre = *chaine - '0';
		if (valeur == valeurLimite)
		{
			if (chiffre == chiffreLimite)
			{
				if (estNegatif)
				{
					valeur = -valeurLimite * 10 - chiffreLimite;
					return true;
				}
			}
			else if (chiffre > chiffreLimite)
			{
				return false;
			}
		}
		valeur = (valeur * 10) + chiffre;
		chaine++;
	}
	if (estNegatif) valeur = -valeur;
	return true;
}

bool ConvertirReel(const char* chaine, double& valeur, bool ignorerEspaces, long longueurMaximale)
{
	if (chaine == NULL) return false;
	if (longueurMaximale <= 0) longueurMaximale = 0x7fffffff; // Si on a pas défini de longueur maximale valide, on la définit à une longueur tellement grande que c'est comme s'il n'y avait pas de limitation sur le nombre de caractères à prendre en compte ; la valeur 0x7fffffff est la valeur la plus grande possible pour un long
	if (ignorerEspaces)
	{
		while (*chaine == ' ')
		{
			chaine++;
			longueurMaximale--;
		}
	}
	bool estNegatif = false;
	if (*chaine == '+')
	{
		chaine++;
		longueurMaximale--;
	}
	else if (*chaine == '-')
	{
		estNegatif = true;
		chaine++;
		longueurMaximale--;
	}
	if ((*chaine == 0) || (longueurMaximale <= 0)) return false;
	bool apresSeparateurDecimal = false;
	valeur = 0.0;
	double denominateur = 1.0;
	while ((*chaine != 0) && (longueurMaximale > 0))
	{
		if ((*chaine == '.') || (*chaine == ','))
		{
			if (apresSeparateurDecimal)
			{
				if (denominateur > 1.0) valeur /= denominateur;
				if (estNegatif) valeur = -valeur;
				return false;
			}
			apresSeparateurDecimal = true;
		}
		else if ((*chaine >= '0') && (*chaine <= '9'))
		{
			double chiffre = (double)(*chaine - '0');
			valeur = (valeur * 10.0) + chiffre;
			if (apresSeparateurDecimal) denominateur *= 10.0;
		}
		else
		{
			if ((*chaine == ' ') && ignorerEspaces)
			{
				while (*chaine == ' ')
				{
					chaine++;
					longueurMaximale--;
				}
				if ((*chaine == 0) || (longueurMaximale <= 0)) break;
			}
			if (denominateur > 1.0) valeur /= denominateur;
			if (estNegatif) valeur = -valeur;
			return false;
		}
		chaine++;
		longueurMaximale--;
	}
	if (denominateur > 1.0) valeur /= denominateur;
	if (estNegatif) valeur = -valeur;
	return true;
}

bool ConvertirReel(const char* chaine, double& valeur, const char*& positionArret, bool ignorerEspaces)
{
	bool estNegatif, auMoinsUnChiffre;
	return ConvertirReel(chaine, valeur, positionArret, estNegatif, auMoinsUnChiffre, ignorerEspaces);
}

bool ConvertirReel(const char* chaine, double& valeur, const char*& positionArret, bool& estNegatif, bool& auMoinsUnChiffre, bool ignorerEspaces)
{
	valeur = 0.0;
	estNegatif = false;
	auMoinsUnChiffre = false;
	if (chaine == NULL)
	{
		positionArret = NULL;
		return false;
	}
	if (ignorerEspaces)
	{
		while (*chaine == ' ')
		{
			chaine++;
		}
	}
	if (*chaine == '+')
	{
		chaine++;
	}
	else if (*chaine == '-')
	{
		estNegatif = true;
		chaine++;
	}
	if (*chaine == 0)
	{
		positionArret = chaine;
		return false;
	}
	bool apresSeparateurDecimal = false;
	valeur = 0.0;
	double denominateur = 1.0;
	while (*chaine != 0)
	{
		if ((*chaine == '.') || (*chaine == ','))
		{
			if (apresSeparateurDecimal)
			{
				if (denominateur > 1.0) valeur /= denominateur;
				if (estNegatif) valeur = -valeur;
				positionArret = chaine;
				return false;
			}
			apresSeparateurDecimal = true;
		}
		else if ((*chaine >= '0') && (*chaine <= '9'))
		{
			auMoinsUnChiffre = true;
			double chiffre = (double)(*chaine - '0');
			valeur = (valeur * 10.0) + chiffre;
			if (apresSeparateurDecimal) denominateur *= 10.0;
		}
		else
		{
			if ((*chaine == ' ') && ignorerEspaces)
			{
				while (*chaine == ' ')
				{
					chaine++;
				}
				if (*chaine == 0) break;
			}
			if (denominateur > 1.0) valeur /= denominateur;
			if (estNegatif) valeur = -valeur;
			positionArret = chaine;
			return false;
		}
		chaine++;
	}
	if (!auMoinsUnChiffre)
	{
		positionArret = chaine;
		return false;
	}
	if (denominateur > 1.0) valeur /= denominateur;
	if (estNegatif) valeur = -valeur;
	positionArret = chaine;
	return true;
}
