#include <stdio.h>
#include <string.h>

#define MAX 100

struct Movie {
    char  title[45];
    char  genre[20];
    int   runtimeMin;
    float rating;     /* -1 means not rated yet */
    int   watched;    /* 1 = watched, 0 = not watched */
};

struct Movie movies[MAX];
int count = 0;

/* Reads a rating until it is valid (0.0 - 10.0) */
float readRating(void) {
    float r;
    while (1) {
        printf("Enter rating (0.0 - 10.0): ");
        scanf("%f", &r);
        if (r >= 0.0 && r <= 10.0)
            return r;
        printf("Invalid rating! Must be between 0.0 and 10.0.\n");
    }
}

void showMovies(void) {
    int i;
    printf("\n%-3s %-45s %-20s %-8s %-7s %s\n",
           "No", "Title", "Genre", "Runtime", "Rating", "Watched");
    for (i = 0; i < count; i++) {
        printf("%-3d %-45s %-20s %-8d ", i + 1, movies[i].title,
               movies[i].genre, movies[i].runtimeMin);
        if (movies[i].rating < 0)
            printf("%-7s ", "N/A");
        else
            printf("%-7.1f ", movies[i].rating);
        printf("%s\n", movies[i].watched ? "Yes" : "No");
    }
}

void addMovie(void) {
    struct Movie m;
    if (count >= MAX) {
        printf("Movie list is full!\n");
        return;
    }
    printf("Enter title: ");
    scanf(" %44[^\n]", m.title);
    printf("Enter genre: ");
    scanf(" %19[^\n]", m.genre);
    printf("Enter runtime (minutes): ");
    scanf("%d", &m.runtimeMin);
    if (m.runtimeMin <= 0) {
        printf("Invalid runtime! Movie not added.\n");
        return;
    }
    m.rating = -1;   /* not rated yet */
    m.watched = 0;   /* planned, not watched */
    movies[count++] = m;
    printf("Movie added.\n");
}

void markWatched(void) {
    int n;
    showMovies();
    printf("Enter movie number: ");
    scanf("%d", &n);
    if (n < 1 || n > count) {
        printf("Invalid movie number!\n");
        return;
    }
    movies[n - 1].watched = 1;
    movies[n - 1].rating = readRating();
    printf("Marked as watched.\n");
}

void updateRating(void) {
    int n;
    showMovies();
    printf("Enter movie number: ");
    scanf("%d", &n);
    if (n < 1 || n > count) {
        printf("Invalid movie number!\n");
        return;
    }
    movies[n - 1].rating = readRating();
    printf("Rating updated.\n");
}

void recommend(void) {
    char genre[20];
    int maxTime, i, found = 0;

    printf("Preferred genre (type - to skip): ");
    scanf(" %19[^\n]", genre);
    printf("Maximum runtime in minutes (0 to skip): ");
    scanf("%d", &maxTime);

    printf("\nRecommended movies:\n");
    for (i = 0; i < count; i++) {
        if (movies[i].watched)
            continue;
        if (strcmp(genre, "-") != 0 && strcmp(genre, movies[i].genre) != 0)
            continue;
        if (maxTime > 0 && movies[i].runtimeMin > maxTime)
            continue;
        printf("%s (%s, %d min)\n", movies[i].title,
               movies[i].genre, movies[i].runtimeMin);
        found = 1;
    }
    if (!found)
        printf("No matching unwatched movies.\n");
}

void averageRating(void) {
    float sum = 0;
    int i, n = 0;
    for (i = 0; i < count; i++) {
        if (movies[i].rating >= 0) {
            sum += movies[i].rating;
            n++;
        }
    }
    if (n == 0)
        printf("No rated movies yet.\n");
    else
        printf("Average rating: %.2f (over %d movies)\n", sum / n, n);
}

int main(void) {
    int choice;
    do {
        printf("\n--- Movie Tracker ---\n");
        printf("1. Add movie\n2. Mark as watched\n3. Update rating\n");
        printf("4. Show all movies\n5. Recommend movies\n");
        printf("6. Average rating\n0. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: addMovie();      break;
            case 2: markWatched();   break;
            case 3: updateRating();  break;
            case 4: showMovies();    break;
            case 5: recommend();     break;
            case 6: averageRating(); break;
            case 0: printf("Goodbye!\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 0);
    return 0;
}