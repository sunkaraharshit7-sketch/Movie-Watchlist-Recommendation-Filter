#include <stdio.h>
#include <string.h>

struct Movie {
    char title[45];
    char genre[20];
    int runtimeMin;
    float rating;
    int watched;
};

int main() {
    struct Movie m[100];
    int n = 0;
    int choice, i, found;
    char t[45], g[20];
    int maxTime;
    float r, sum;
    int rated;

    while (1) {
        printf("\n1. Add movie\n");
        printf("2. Mark as watched\n");
        printf("3. Update rating\n");
        printf("4. Recommend by genre\n");
        printf("5. Recommend by max runtime\n");
        printf("6. Average rating\n");
        printf("7. Show all\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        }

        if (choice == 1) {
            if (n == 100) {
                printf("List is full\n");
                continue;
            }
            printf("Title: ");
            scanf(" %[^\n]", m[n].title);
            printf("Genre: ");
            scanf("%s", m[n].genre);
            printf("Runtime in minutes: ");
            scanf("%d", &m[n].runtimeMin);
            if (m[n].runtimeMin <= 0) {
                printf("Runtime must be positive\n");
                continue;
            }
            m[n].rating = -1;
            m[n].watched = 0;
            n++;
            printf("Movie added\n");
        }

        else if (choice == 2) {
            printf("Title: ");
            scanf(" %[^\n]", t);
            found = 0;
            for (i = 0; i < n; i++) {
                if (strcmp(m[i].title, t) == 0) {
                    m[i].watched = 1;
                    found = 1;
                    printf("Marked as watched\n");
                    printf("Enter rating (0 to 10): ");
                    scanf("%f", &r);
                    if (r < 0 || r > 10) {
                        printf("Invalid rating, not saved\n");
                    } else {
                        m[i].rating = r;
                    }
                }
            }
            if (found == 0) {
                printf("Movie not found\n");
            }
        }

        else if (choice == 3) {
            printf("Title: ");
            scanf(" %[^\n]", t);
            found = 0;
            for (i = 0; i < n; i++) {
                if (strcmp(m[i].title, t) == 0) {
                    found = 1;
                    if (m[i].watched == 0) {
                        printf("Watch the movie first\n");
                    } else {
                        printf("New rating (0 to 10): ");
                        scanf("%f", &r);
                        if (r < 0 || r > 10) {
                            printf("Invalid rating\n");
                        } else {
                            m[i].rating = r;
                            printf("Rating updated\n");
                        }
                    }
                }
            }
            if (found == 0) {
                printf("Movie not found\n");
            }
        }

        else if (choice == 4) {
            printf("Enter genre: ");
            scanf("%s", g);
            found = 0;
            for (i = 0; i < n; i++) {
                if (m[i].watched == 0 && strcmp(m[i].genre, g) == 0) {
                    printf("%s (%s, %d min)\n", m[i].title, m[i].genre, m[i].runtimeMin);
                    found = 1;
                }
            }
            if (found == 0) {
                printf("No movies found\n");
            }
        }

        else if (choice == 5) {
            printf("Enter max runtime: ");
            scanf("%d", &maxTime);
            if (maxTime <= 0) {
                printf("Runtime must be positive\n");
                continue;
            }
            found = 0;
            for (i = 0; i < n; i++) {
                if (m[i].watched == 0 && m[i].runtimeMin <= maxTime) {
                    printf("%s (%s, %d min)\n", m[i].title, m[i].genre, m[i].runtimeMin);
                    found = 1;
                }
            }
            if (found == 0) {
                printf("No movies found\n");
            }
        }

        else if (choice == 6) {
            sum = 0;
            rated = 0;
            for (i = 0; i < n; i++) {
                if (m[i].rating >= 0) {
                    sum = sum + m[i].rating;
                    rated++;
                }
            }
            if (rated == 0) {
                printf("No rated movies\n");
            } else {
                printf("Average rating = %.2f\n", sum / rated);
            }
        }

        else if (choice == 7) {
            if (n == 0) {
                printf("No movies yet\n");
            }
            for (i = 0; i < n; i++) {
                printf("%s | %s | %d min | ", m[i].title, m[i].genre, m[i].runtimeMin);
                if (m[i].rating < 0) {
                    printf("not rated | ");
                } else {
                    printf("%.1f | ", m[i].rating);
                }
                if (m[i].watched == 1) {
                    printf("watched\n");
                } else {
                    printf("not watched\n");
                }
            }
        }

        else {
            printf("Wrong choice\n");
        }
    }

    return 0;
}
