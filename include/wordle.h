#ifndef WORDLE_H
#define WORDLE_H

#define MAX_MOTS 3000
#define TAILLE   5


extern char mots[MAX_MOTS][TAILLE + 1];
extern int  nb_mots;


void charger_mots(const char *fichier);


void afficher_mots();


void filtre_inclure(char lettre);


void filtre_exclure(char lettre);


void filtre_substring(const char *texte);


void filtre_resultat(const char *mot, const char *code);

#endif

