#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN 1
#define MAX 100

// ANSI color codes
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"

int main() {
    int random, guess;
    int no_of_guesses = 0;

    srand((unsigned int)time(NULL));
    random = rand() % (MAX - MIN + 1) + MIN;

    printf(CYAN "Welcome to the Number Guessing Game!\n" RESET);
    printf("I'm thinking of a number between %d and %d. Try to guess it!\n", MIN, MAX);

    while (1) {
        printf(YELLOW "\nEnter your guess (%d-%d): " RESET, MIN, MAX);
        int result = scanf("%d", &guess);

        while (getchar() != '\n');

        if (result != 1) {
            printf(RED "Invalid input. Please enter a valid number.\n" RESET);
            continue;
        }

        if (guess < MIN || guess > MAX) {
            printf(RED "Please enter a number between %d and %d.\n" RESET, MIN, MAX);
            continue;
        }

        no_of_guesses++;

        if (guess < random) {
            printf(YELLOW "Too low! Try a larger number." RESET);
        } else if (guess > random) {
            printf(YELLOW "Too high! Try a smaller number." RESET);
        } else {
            printf(GREEN "\nCongratulations! You guessed the number %d in %d attempts.\n" RESET, random, no_of_guesses);
            break;
        }
    }

    printf(CYAN "\nThanks for playing. See you next time!\n" RESET);
    return 0;
}