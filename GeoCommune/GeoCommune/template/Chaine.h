#ifndef CHAINE_H
#define CHAINE_H

// Définit une chaîne de caractères (dynamiquement allouée)
typedef char* TChaine;

// Constructeur permettant d'initialiser une chaîne de caractères
void Chaine_Initialiser(TChaine& chaine);

// Destructeur permettant de libérer une chaîne de caractères
void Chaine_Detruire(TChaine& chaine);

// Fonction qui permet de définir/modifier une chaîne de caractères
bool Chaine_Definir(TChaine& chaine, const char* texte, long longueurTexte = -1);

#endif//CHAINE_H