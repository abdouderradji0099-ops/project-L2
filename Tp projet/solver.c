#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_WORDS 3000 // Augmenté pour couvrir tout votre dictionnaire
#define WORD_LEN 5

void read_words(char *dictionnaire, char **words, int *num_words) {
    FILE *fp = fopen(dictionnaire, "r");
    if (fp == NULL) {
        printf("Erreur lors de l'ouverture de %s\n", dictionnaire);
        exit(1);
    }
    char buffer[100];
    int i = 0;
    while (i < MAX_WORDS && fscanf(fp, "%s", buffer) == 1) {
        if (strlen(buffer) == WORD_LEN) {
            words[i] = malloc(sizeof(char) * (WORD_LEN + 1));
            strcpy(words[i], buffer);
            i++;
        }
    }
    *num_words = i;
    fclose(fp);
}

int has_char(char *word, char c) {
    for (int i = 0; i < WORD_LEN; i++) {
        if (word[i] == c) return 1;
    }
    return 0;
}

void dealwith(char *feedback, char *guess, int *num_words, char **words) {
    int i = 0;
    while (i < *num_words) {
        int keep = 1;
        
        // Supprimer systématiquement le mot qui vient d'être deviné de la liste
        if (strcmp(words[i], guess) == 0) {
            keep = 0;
        } else {
            for (int j = 0; j < WORD_LEN; j++) {
                char f = tolower(feedback[j]);
                char e = guess[j];
                if (f == 'g') {
                    if (words[i][j] != e) keep = 0;
                } else if (f == 'y') {
                    if (!has_char(words[i], e) || words[i][j] == e) keep = 0;
                } else if (f == 'b') {
                    if (has_char(words[i], e)) keep = 0;
                }
            }
        }

        if (!keep) {
            free(words[i]);
            words[i] = words[*num_words - 1];
            (*num_words)--;
        } else {
            i++;
        }
    }
}

int main() {
    char **words = malloc(sizeof(char *) * MAX_WORDS);
    int num_words = 0;

    read_words("dictionnaire.txt", words, &num_words);
    srand(time(NULL));

    char feedback[10];
    char current_guess[6];

    // PREMIER ESSAI ALÉATOIRE
    int random_idx = rand() % num_words;
    strcpy(current_guess, words[random_idx]);

    printf("=== WORDLE SOLVER ===\n");
    printf("Dictionnaire charge : %d mots\n", num_words);

    while (num_words > 0) {
        printf("\nMa proposition : [%s]\n", current_guess);
        printf("Indices (g/y/b) : ");
        if (scanf("%s", feedback) != 1) break;

        if (strcmp(feedback, "ggggg") == 0) {
            printf("Felicitations ! Trouve en utilisant le dictionnaire.\n");
            break;
        }

        dealwith(feedback, current_guess, &num_words, words);

        if (num_words == 0) {
            printf("Plus de mots possibles. Verifiez vos indices.\n");
            break;
        }

        // Choisir un nouveau mot au hasard parmi les restants pour éviter les blocages
        int next_idx = rand() % num_words;
        strcpy(current_guess, words[next_idx]);
        printf("Mots restants : %d\n", num_words);
    }

    for (int i = 0; i < num_words; i++) free(words[i]);
    free(words);
    return 0;
}