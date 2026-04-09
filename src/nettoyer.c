#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define TAILLE 5


int est_valide(const char *mot) {
    if (strlen(mot) != TAILLE) return 0;
    for (int i = 0; i < TAILLE; i++) {
        if (!islower(mot[i])) return 0;
    }
    return 1;
}

int main(int argc, char *argv[]) {
    const char *fichier_entree = "../ressource/bdd_wordle_brut.txt";
    const char *fichier_sortie = "../ressource/bdd_wordle.txt";

    if (argc >= 2) fichier_entree = argv[1];
    if (argc >= 3) fichier_sortie = argv[2];

    FILE *entree = fopen(fichier_entree, "r");
    if (!entree) {
        printf("Erreur : impossible d'ouvrir %s\n", fichier_entree);
        return 1;
    }

    FILE *sortie = fopen(fichier_sortie, "w");
    if (!sortie) {
        printf("Erreur : impossible de créer %s\n", fichier_sortie);
        fclose(entree);
        return 1;
    }

    int nb = 0;
    char mot[64];

    while (fscanf(entree, "%63s", mot) == 1) {

        /* Mettre en minuscules */
        for (int i = 0; mot[i]; i++) mot[i] = tolower(mot[i]);

        /* Garder uniquement les mots de 5 lettres */
        if (est_valide(mot)) {
            fprintf(sortie, "%s\n", mot);
            nb++;
        }
    }

    fclose(entree);
    fclose(sortie);

    printf("%d mots extraits dans %s\n", nb, fichier_sortie);
    return 0;
}
