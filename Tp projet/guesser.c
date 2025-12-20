#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdio.h>

#define MAX_WORDS 3000
#define WORD_LEN 5

#define GREEN  "\033[1;32m"
#define YELLOW "\033[1;33m"
#define RED    "\033[1;31m"
#define RESET  "\033[0m"

#ifdef _WIN32
#include <windows.h>
void enableANSI() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= 0x0004;
    SetConsoleMode(hOut, dwMode);
}
#endif

/* ✅ NEW FUNCTION */
int is_in_dictionary(char words[MAX_WORDS][WORD_LEN + 1], int count, char *guess) {
    for (int i = 0; i < count; i++) {
        if (strcmp(words[i], guess) == 0)
            return 1;
    }
    return 0;
}

int main() {

#ifdef _WIN32
    enableANSI();
#endif

    FILE *file = fopen("dictionnaire.txt", "r");
    if (!file) {
        printf("Erreur : impossible d'ouvrir le fichier dictionnaire.txt\n");
        return 1;
    }

    char words[MAX_WORDS][WORD_LEN + 1];
    int count = 0;

    while (count < MAX_WORDS && fscanf(file, "%6s", words[count]) == 1) {
        if (strlen(words[count]) == WORD_LEN)
            count++;
    }
    fclose(file);

    srand(time(NULL));
    char secret[WORD_LEN + 1];
    strcpy(secret, words[rand() % count]);

    char guess[100];
    int attempts = 6;

    printf("=== WORD GUESSER ===\n");

    while (attempts > 0) {

        printf("Essai %d : ", 7 - attempts);
        scanf("%s", guess);

        if (strlen(guess) != WORD_LEN) {
            printf("Le mot doit faire 5 lettres.\n\n");
            continue;
        }

        /* ✅ DICTIONARY CHECK */
        if (!is_in_dictionary(words, count, guess)) {
            printf("Mot invalide (pas dans le dictionnaire).\n\n");
            continue;
        }

        if (strcmp(guess, secret) == 0) {
            printf(GREEN "Bravo ! Le mot etait %s\n" RESET, secret);
            return 0;
        }

        printf("Resultat : ");
        for (int i = 0; i < WORD_LEN; i++) {
            if (guess[i] == secret[i]) {
                printf(GREEN "%c" RESET, guess[i]);
            } else {
                int present = 0;
                for (int j = 0; j < WORD_LEN; j++) {
                    if (guess[i] == secret[j]) {
                        present = 1;
                        break;
                    }
                }
                if (present)
                    printf(YELLOW "%c" RESET, guess[i]);
                else
                    printf(RED "%c" RESET, guess[i]);
            }
        }

        printf("\n\n");
        attempts--;
    }

    printf("Perdu ! Le mot etait : %s\n", secret);
    return 0;
}
