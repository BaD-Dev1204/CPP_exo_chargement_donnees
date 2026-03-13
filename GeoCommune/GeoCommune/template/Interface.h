#ifndef INTERFACE_H
#define INTERFACE_H

#define TOUCHE_ESCAPE 27
#define TOUCHE_ESPACE 32
#define TOUCHE_RETURN 13

long    EncoderEntier();
long    EncoderEntier(bool accepterZero);
long    EncoderEntier(long borneMinimale, long borneMaximale);
long    EncoderEntier(long borneMinimale, long borneMaximale, bool accepterZero);

short   EncoderEntier16b();
short   EncoderEntier16b(bool accepterZero);
short   EncoderEntier16b(short borneMinimale, short borneMaximale);
short   EncoderEntier16b(short borneMinimale, short borneMaximale, bool accepterZero);

__int64 EncoderEntier64b();
__int64 EncoderEntier64b(bool accepterZero);
__int64 EncoderEntier64b(__int64 borneMinimale, __int64 borneMaximale);
__int64 EncoderEntier64b(__int64 borneMinimale, __int64 borneMaximale, bool accepterZero);

double  EncoderReel();
double	EncoderReel(bool accepterZero);
double	EncoderReel(double borneMinimale, double borneMaximale);
double	EncoderReel(double borneMinimale, double borneMaximale, bool accepterZero);
double	EncoderReel(double borneMinimale, bool accepterBorneMinimale, double borneMaximale, bool accepterBorneMaximale);
double	EncoderReel(double borneMinimale, bool accepterBorneMinimale, double borneMaximale, bool accepterBorneMaximale, bool accepterZero);

const char*	EncoderChaine();
const char*	EncoderChaine(long longueurMinimale, long longueurMaximale);
const char*	EncoderChaine(bool ignorerEspacesSuperflus);
const char*	EncoderChaine(long longueurMinimale, long longueurMaximale, bool ignorerEspacesSuperflus);
const char*	EncoderChaine(const char* caracteresAcceptables);
const char*	EncoderChaine(const char* caracteresAcceptables, long longueurMinimale, long longueurMaximale);
const char*	EncoderChaine(const char* caracteresAcceptables, bool ignorerEspacesSuperflus);
const char*	EncoderChaine(const char* caracteresAcceptables, long longueurMinimale, long longueurMaximale, bool ignorerEspacesSuperflus);

bool AppuyerSur(char codeCaractere, const char* action);

bool RepondreOuiNon(const char* question);

#endif//INTERFACE_H
