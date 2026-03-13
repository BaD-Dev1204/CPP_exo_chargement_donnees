#ifndef CONVERSION_H
#define CONVERSION_H

bool ConvertirEntier(const char* chaine, short& valeur, bool ignorerEspaces = false, long longueurMaximale = -1);
bool ConvertirEntier(const char* chaine, long& valeur, bool ignorerEspaces = false, long longueurMaximale = -1);
bool ConvertirEntier(const char* chaine, __int64& valeur, bool ignorerEspaces = false, long longueurMaximale = -1);

bool ConvertirReel(const char* chaine, double& valeur, bool ignorerEspaces = false, long longueurMaximale = -1);
bool ConvertirReel(const char* chaine, double& valeur, const char*& positionArret, bool ignorerEspaces = false);
bool ConvertirReel(const char* chaine, double& valeur, const char*& positionArret, bool& estNegatif, bool& auMoinsUnChiffre, bool ignorerEspaces = false);

#endif//CONVERSION_H
