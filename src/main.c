#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "wordle.h"


void choisir_secret(char *secret) {
    srand(time(NULL));
    int index = rand() % nb_mots;
    strcpy(secret, mots[index]);
}


int verifier_mot(const char *propose, const char *secret, char *code) {
    printf("Résultat : ");
    for (int i = 0; i < TAILLE; i++) {
        if (propose[i] == secret[i]) {
            code[i] = 'v';
            printf("v");   
        } else if (strchr(secret, propose[i]) != NULL) {
            code[i] = 'o';
            printf("o");   
        } else {
            code[i] = 'x';
            printf("x");   
        }
    }
    code[TAILLE] = '\0';
    printf("\n");

 
    for (int i = 0; i < TAILLE; i++) {
        if (code[i] != 'v') return 0;
    }
    return 1;
}

int main(int argc, char *argv[]) {
    const char *fichier = "../ressource/bdd_wordle.txt";
    if (argc >= 2) {
        fichier = argv[1];
    }

    charger_mots(fichier);
    printf("=== Wordle Solver ===\n");
    printf("%d mots charges.\n\n", nb_mots);

  
    char secret[TAILLE + 1];
    choisir_secret(secret);

    char propose[TAILLE + 2];
    char code[TAILLE + 1];
    int essai = 1;

    while (nb_mots > 0) {
        printf("Essai %d - Proposer un mot : ", essai);
        fflush(stdout);
        if (!fgets(propose, sizeof(propose), stdin)) break;
        propose[strcspn(propose, "\r\n")] = '\0';

        if (strlen(propose) != TAILLE) {
            printf("Le mot doit faire exactement 5 lettres.\n\n");
            continue;
        }

        
        int gagne = verifier_mot(propose, secret, code);

        if (gagne) {
            printf("\nBravo, vous avez gagné en %d coup(s) !\n", essai);
            return 0;
        }

     
        filtre_resultat(propose, code);

 
        afficher_mots();

        essai++;
    }

    printf("\nPerdu ! Le mot était : %s\n", secret);
    return 0;
}
