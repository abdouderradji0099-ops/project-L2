#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORDS 1000
#define WORD_LEN 5

int main() {
    FILE *file = fopen("dictionnaire.txt", "r");
    if (!file) {
        printf("Erreur : impossible d�ouvrir le fichier dictionnaire.txt\n");
        return 1;
    }

    char words[MAX_WORDS][WORD_LEN + 1];
    int count = 0;

    // Lire tous les mots du dictionnaire
    while (count < MAX_WORDS && fscanf(file, "%5s", words[count]) == 1) {
        if (strlen(words[count]) == WORD_LEN)
            count++;
    }
    fclose(file);

    if (count == 0) {
        printf("Dictionnaire vide ou invalide.\n");
        return 1;
    }

    srand(time(NULL));

    printf("=== WORD SOLVER ===\n");
    printf("Pense a un mot de 5 lettres present dans dictionnaire.txt.\n");
    printf("Appuie sur Entr�e quand tu es pret...\n");
    getchar();

    int tries = 0;
    char response[10];

    while (1) {
        // Choisir un mot au hasard
        char *guess = words[rand() % count];
        tries++;

        printf("\nEst-ce que ton mot est � %s � ? (o/n) : ", guess);
        scanf("%s", response);

        if (response[0] == 'o' || response[0] == 'O') {
            printf("\nJ�ai trouve ton mot en %d essais !\n", tries);
            return 0;
        }

        // Pas trouv�, l�ordinateur r�essaie
        printf("Je reessaie...\n");
    }

    return 0;
}
