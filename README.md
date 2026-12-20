# Movie Tracker (C)

A simple menu-driven C program that tracks movies you have watched or plan to watch, stores their genre, runtime and rating, and recommends unwatched movies.

## Features

- Add movies (title, genre, runtime in minutes)
- Mark a movie as watched and give it a rating
- Update the rating of any movie
- Recommend unwatched movies by preferred genre and/or maximum runtime
- Compute the average rating across all rated movies

## Validation

- Ratings must be between 0.0 and 10.0, otherwise you are asked again
- Runtime must be positive, otherwise the movie is not added
- Invalid menu or movie numbers are rejected

## Compile and Run

```
gcc movie_tracker.c -o movie_tracker
./movie_tracker
```

On Windows (MinGW): `gcc movie_tracker.c -o movie_tracker.exe` then `movie_tracker.exe`

## Sample Input

```
1
Inception
SciFi
148
1
Up
Animation
96
2
1
9.0
5
Animation
100
6
0
```

(Add two movies, mark movie 1 as watched with rating 9.0, get Animation recommendations under 100 minutes, show the average rating, exit.)

## Sample Output

```
No  Title        Genre        Runtime  Rating  Watched
1   Inception    SciFi        148      9.0     Yes
2   Up           Animation    96       N/A     No

Recommended movies:
Up (Animation, 96 min)

Average rating: 9.00 (over 1 movies)

Goodbye!
```

(Table columns are shortened here for readability; the program prints wider columns.)

## Notes

- Holds up to 100 movies (`MAX` in the code)
- A rating of `N/A` means the movie has not been rated yet and is ignored in the average
