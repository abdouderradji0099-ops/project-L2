#include <stdio.h>
#include <stdlib.h>

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int main() {
    int choice;

    while (1) {
        clearScreen();
        printf("=================================\n");
        printf("       WORD GAME HUB            \n");
        printf("=================================\n");
        printf("1. Play Word Guesser (Human plays)\n");
        printf("2. Play Word Solver  (AI plays)\n");
        printf("3. Exit\n");
        printf("---------------------------------\n");
        printf("Your choice: ");
        
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n'); // Clear buffer
            continue;
        }

        switch (choice) {
            case 1:
                printf("\nLaunching Guesser...\n");
                // Run the guesser program
                #ifdef _WIN32
                    system("guesser.exe");
                #else
                    system("./guesser");
                #endif
                break;

            case 2:
                printf("\nLaunching Solver...\n");
                // Run the solver program
                #ifdef _WIN32
                    system("solver.exe");
                #else
                    system("./solver");
                #endif
                break;

            case 3:
                printf("Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice. Press Enter to try again.");
                getchar(); getchar();
                break;
        }
        
        printf("\nProgram finished. Press Enter to return to menu...");
        getchar(); getchar(); 
    }

    return 0;
}