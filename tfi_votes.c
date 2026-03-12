#include <stdio.h>
#include <string.h>

#define HERO_COUNT 6
#define MOVIE_COUNT 3

typedef struct {
    char name[50];
    int votes;
} Movie;

typedef struct {
    char heroName[50];
    Movie movies[MOVIE_COUNT];
} Hero;

void initializeHeroes(Hero heroes[]) {
    strcpy(heroes[0].heroName, "Jr. NTR");
    strcpy(heroes[0].movies[0].name, "RRR");
    strcpy(heroes[0].movies[1].name, "Temper");
    strcpy(heroes[0].movies[2].name, "Janatha Garage");

    strcpy(heroes[1].heroName, "Allu Arjun");
    strcpy(heroes[1].movies[0].name, "Pushpa");
    strcpy(heroes[1].movies[1].name, "Ala Vaikunthapurramuloo");
    strcpy(heroes[1].movies[2].name, "Arya");

    strcpy(heroes[2].heroName, "Mahesh Babu");
    strcpy(heroes[2].movies[0].name, "Srimanthudu");
    strcpy(heroes[2].movies[1].name, "Bharat Ane Nenu");
    strcpy(heroes[2].movies[2].name, "Pokiri");

    strcpy(heroes[3].heroName, "Prabhas");
    strcpy(heroes[3].movies[0].name, "Baahubali");
    strcpy(heroes[3].movies[1].name, "Mirchi");
    strcpy(heroes[3].movies[2].name, "Saaho");

    strcpy(heroes[4].heroName, "Ram Charan");
    strcpy(heroes[4].movies[0].name, "Magadheera");
    strcpy(heroes[4].movies[1].name, "Rangasthalam");
    strcpy(heroes[4].movies[2].name, "Dhruva");

    strcpy(heroes[5].heroName, "Pawan Kalyan");
    strcpy(heroes[5].movies[0].name, "Gabbar Singh");
    strcpy(heroes[5].movies[1].name, "Attarintiki Daredi");
    strcpy(heroes[5].movies[2].name, "Jalsa");

    for (int i = 0; i < HERO_COUNT; i++) {
        for (int j = 0; j < MOVIE_COUNT; j++) {
            heroes[i].movies[j].votes = 0;
        }
    }
}

// ... rest of your code remains the same ...
// (No changes needed in displayHeroes, displayMovies, voteMovie, showResults, main)

void displayHeroes(Hero heroes[]) {
    printf("\nSelect a Hero:\n");
    for (int i = 0; i < HERO_COUNT; i++) {
        printf("%d. %s\n", i + 1, heroes[i].heroName);
    }
}

void displayMovies(Hero hero) {
    printf("\nMovies of %s:\n", hero.heroName);
    for (int i = 0; i < MOVIE_COUNT; i++) {
        printf("%d. %s\n", i + 1, hero.movies[i].name);
    }
}

void voteMovie(Hero *hero) {
    int choice;
    displayMovies(*hero);
    printf("Enter your vote (1-%d): ", MOVIE_COUNT);
    scanf("%d", &choice);

    if (choice >= 1 && choice <= MOVIE_COUNT) {
        hero->movies[choice - 1].votes++;
        printf("Vote recorded for '%s'!\n", hero->movies[choice - 1].name);
    } else {
        printf("Invalid movie choice.\n");
    }
}

void showResults(Hero heroes[]) {
    printf("\nVoting Results:\n");
    for (int i = 0; i < HERO_COUNT; i++) {
        printf("\n%s:\n", heroes[i].heroName);
        int maxVotes = 0, winnerIndex = 0;
        for (int j = 0; j < MOVIE_COUNT; j++) {
            printf("   %s - %d votes\n", heroes[i].movies[j].name, heroes[i].movies[j].votes);
            if (heroes[i].movies[j].votes > maxVotes) {
                maxVotes = heroes[i].movies[j].votes;
                winnerIndex = j;
            }
        }
        printf("Most Voted: %s\n", heroes[i].movies[winnerIndex].name);
    }
}
// Add after showResults()
void compareMoviesOfHero(Hero heroes[]) {
    int heroChoice;
    printf("\nCompare movies of which hero?\n");
    displayHeroes(heroes);
    printf("Enter your choice (1-%d): ", HERO_COUNT);
    scanf("%d", &heroChoice);

    if (heroChoice < 1 || heroChoice > HERO_COUNT) {
        printf("Invalid hero choice.\n");
        return;
    }

    Hero selected = heroes[heroChoice - 1];
    int maxVotes = 0;
    // Find max votes
    for (int i = 0; i < MOVIE_COUNT; i++) {
        if (selected.movies[i].votes > maxVotes)
            maxVotes = selected.movies[i].votes;
    }
    printf("\nMost voted movie(s) of %s:\n", selected.heroName);
    for (int i = 0; i < MOVIE_COUNT; i++) {
        if (selected.movies[i].votes == maxVotes && maxVotes > 0)
            printf("  %s (%d votes)\n", selected.movies[i].name, selected.movies[i].votes);
    }
    if (maxVotes == 0)
        printf("  No votes for any movie of %s.\n", selected.heroName);
}
int main() {
    Hero heroes[HERO_COUNT];
    initializeHeroes(heroes);

    char again;
    do {
        displayHeroes(heroes);
        int heroChoice;
        printf("Enter your choice (1-%d): ", HERO_COUNT);
        scanf("%d", &heroChoice);

        if (heroChoice >= 1 && heroChoice <= HERO_COUNT) {
            voteMovie(&heroes[heroChoice - 1]);
        } else {
            printf("Invalid hero choice.\n");
        }

        printf("\nDo you want to vote again? (y/n): ");
        scanf(" %c", &again);
    } while (again == 'y' || again == 'Y');

    showResults(heroes);
    compareMoviesOfHero(heroes);
    return 0;
}
