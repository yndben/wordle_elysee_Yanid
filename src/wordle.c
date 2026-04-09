#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "wordle.h"


char mots[MAX_MOTS][TAILLE + 1];
int  nb_mots = 0;



void charger_mots(const char *fichier) {
    FILE *f = fopen(fichier, "r");
    if (!f) {
        printf("Erreur : impossible d'ouvrir %s\n", fichier);
        return;
    }

    char ligne[32];
    while (fgets(ligne, sizeof(ligne), f)) {
        ligne[strcspn(ligne, "\r\n")] = '\0';
        if (strlen(ligne) == TAILLE) {
            strcpy(mots[nb_mots], ligne);
            nb_mots++;
        }
    }

    fclose(f);
}



void afficher_mots() {
    printf("\n%d mot(s) possible(s) :\n", nb_mots);
    for (int i = 0; i < nb_mots; i++) {
        printf("  %s\n", mots[i]);
    }
    printf("\n");
}




static void supprimer(int i) {
    nb_mots--;
    strcpy(mots[i], mots[nb_mots]);
}



void filtre_inclure(char lettre) {
    lettre = tolower(lettre);
    int i = 0;
    while (i < nb_mots) {
        if (strchr(mots[i], lettre) == NULL) {
            supprimer(i);
        } else {
            i++;
        }
    }
}



void filtre_exclure(char lettre) {
    lettre = tolower(lettre);
    int i = 0;
    while (i < nb_mots) {
        if (strchr(mots[i], lettre) != NULL) {
            supprimer(i);
        } else {
            i++;
        }
    }
}



void filtre_substring(const char *texte) {
    int i = 0;
    while (i < nb_mots) {
        if (strstr(mots[i], texte) == NULL) {
            supprimer(i);
        } else {
            i++;
        }
    }
}



static void filtre_position(char lettre, int position) {
    lettre = tolower(lettre);
    int i = 0;
    while (i < nb_mots) {
        if (mots[i][position] != lettre) {
            supprimer(i);
        } else {
            i++;
        }
    }
}



void filtre_resultat(const char *mot, const char *code) {
    for (int k = 0; k < TAILLE; k++) {
        char lettre = tolower(mot[k]);

        if (code[k] == 'v') {
  
            filtre_position(lettre, k);

        } else if (code[k] == 'o') {

            filtre_inclure(lettre);
            int i = 0;
            while (i < nb_mots) {
                if (mots[i][k] == lettre) {
                    supprimer(i);
                } else {
                    i++;
                }
            }

        } else {

            int aussi_presente = 0;
            for (int j = 0; j < TAILLE; j++) {
                if (j != k && tolower(mot[j]) == lettre && code[j] != 'x') {
                    aussi_presente = 1;
                    break;
                }
            }
            if (!aussi_presente) {
                filtre_exclure(lettre);
            }
        }
    }
}
