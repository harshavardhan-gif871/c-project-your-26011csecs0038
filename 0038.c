
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_BOOKS 100

typedef struct {
    char title[50];
    char author[35];
    char genre[20];
    int year;
    float rating;
} BookDetail;

BookDetail books[MAX_BOOKS];
int count = 0;

// Case-insensitive string comparison
int compareText(char a[], char b[]) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) !=
            tolower((unsigned char)*b))
            return 0;
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

// Read a string
void readString(char str[], int size) {
    fgets(str, size, stdin);
    str[strcspn(str, "\n")] = '\0';
}

// Read an integer within a range
int readInt(int min, int max) {
    char input[100], *end;
    long value;

    while (1) {
        if (!fgets(input, sizeof(input), stdin))
            exit(0);

        value = strtol(input, &end, 10);

        while (isspace((unsigned char)*end))
            end++;

        if (end != input && *end == '\0' &&
            value >= min && value <= max)
            return (int)value;

        printf("Invalid input! Enter a value between %d and %d: ",
               min, max);
    }
}

// Read a rating
float readRating() {
    char input[100], *end;
    float value;

    while (1) {
        if (!fgets(input, sizeof(input), stdin))
            exit(0);

        value = strtof(input, &end);

        while (isspace((unsigned char)*end))
            end++;

        if (end != input && *end == '\0' &&
            value >= 0.0f && value <= 5.0f)
            return value;

        printf("Invalid rating! Enter a value between 0 and 5: ");
    }
}

// Add a new book
void addBook() {
    if (count >= MAX_BOOKS) {
        printf("\nBook collection is full!\n");
        return;
    }

    printf("\nEnter book title: ");
    readString(books[count].title, 50);

    printf("Enter author name: ");
    readString(books[count].author, 35);

    printf("Enter genre: ");
    readString(books[count].genre, 20);

    printf("Enter publication year (1000-2026): ");
    books[count].year = readInt(1000, 2026);

    printf("Enter rating (0-5): ");
    books[count].rating = readRating();

    count++;

    printf("\nBook added successfully!\n");
}

// Display all books
void displayBooks() {
    int i;

    if (count == 0) {
        printf("\nNo books available!\n");
        return;
    }

    printf("\n%-25s %-20s %-15s %-8s %-8s\n",
           "TITLE", "AUTHOR", "GENRE", "YEAR", "RATING");

    printf("--------------------------------------------------------------------------\n");

    for (i = 0; i < count; i++) {
        printf("%-25s %-20s %-15s %-8d %-8.1f\n",
               books[i].title,
               books[i].author,
               books[i].genre,
               books[i].year,
               books[i].rating);
    }
}

// Filter books by genre
void filterGenre() {
    char genre[20];
    int i, found = 0;

    printf("\nEnter genre: ");
    readString(genre, 20);

    for (i = 0; i < count; i++) {
        if (compareText(books[i].genre, genre)) {
            printf("\nTitle: %s | Author: %s | Year: %d | Rating: %.1f\n",
                   books[i].title, books[i].author,
                   books[i].year, books[i].rating);
            found++;
        }
    }

    printf("\nTotal books in genre '%s': %d\n", genre, found);
}

// Filter books by author
void filterAuthor() {
    char author[35];
    int i, found = 0;

    printf("\nEnter author name: ");
    readString(author, 35);

    for (i = 0; i < count; i++) {
        if (compareText(books[i].author, author)) {
            printf("\nTitle: %s | Genre: %s | Year: %d | Rating: %.1f\n",
                   books[i].title, books[i].genre,
                   books[i].year, books[i].rating);
            found++;
        }
    }

    printf("\nTotal books by '%s': %d\n", author, found);
}

// Filter books by minimum rating
void filterRating() {
    float rating;
    int i, found = 0;

    printf("\nEnter minimum rating (0-5): ");
    rating = readRating();

    for (i = 0; i < count; i++) {
        if (books[i].rating >= rating) {
            printf("\n%s | %s | Rating: %.1f\n",
                   books[i].title, books[i].author,
                   books[i].rating);
            found++;
        }
    }

    printf("\nBooks matching rating: %d\n", found);
}

// Filter books by year range
void filterYear() {
    int start, end, i, found = 0;

    printf("\nEnter starting year (1000-2026): ");
    start = readInt(1000, 2026);

    printf("Enter ending year (%d-2026): ", start);
    end = readInt(start, 2026);

    for (i = 0; i < count; i++) {
        if (books[i].year >= start && books[i].year <= end) {
            printf("\n%s | %s | Year: %d\n",
                   books[i].title, books[i].author,
                   books[i].year);
            found++;
        }
    }

    printf("\nBooks published in this range: %d\n", found);
}

// Sort books by rating
void sortRating() {
    int i, j;
    BookDetail temp;

    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - i - 1; j++) {
            if (books[j].rating < books[j + 1].rating) {
                temp = books[j];
                books[j] = books[j + 1];
                books[j + 1] = temp;
            }
        }
    }

    printf("\nBooks sorted by rating (highest to lowest):\n");
    displayBooks();
}

// Sort books by publication year
void sortYear() {
    int i, j;
    BookDetail temp;

    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - i - 1; j++) {
            if (books[j].year < books[j + 1].year) {
                temp = books[j];
                books[j] = books[j + 1];
                books[j + 1] = temp;
            }
        }
    }

    printf("\nBooks sorted by publication year (newest to oldest):\n");
    displayBooks();
}

// Main function
int main() {
    int choice;

    do {
        printf("\n========== BOOK MANAGEMENT SYSTEM ==========\n");
        printf("1. Add Book\n");
        printf("2. Display All Books\n");
        printf("3. Filter by Genre\n");
        printf("4. Filter by Author\n");
        printf("5. Filter by Minimum Rating\n");
        printf("6. Filter by Publication Year Range\n");
        printf("7. Sort by Rating\n");
        printf("8. Sort by Publication Year\n");
        printf("9. Exit\n");

        printf("\nEnter your choice: ");
        choice = readInt(1, 9);

        switch (choice) {
            case 1:
                addBook();
                break;

            case 2:
                displayBooks();
                break;

            case 3:
                filterGenre();
                break;

            case 4:
                filterAuthor();
                break;

            case 5:
                filterRating();
                break;

            case 6:
                filterYear();
                break;

            case 7:
                sortRating();
                break;

            case 8:
                sortYear();
                break;

            case 9:
                printf("\nThank you for using Book Management System!\n");
                break;
        }

    } while (choice != 9);

    return 0;
}
