#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *studentName;
    char rollNumber[15];
    char seatNumber[12];
    int hallNumber;
} Seat;

static void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int isValidRoll(const char *roll) {
    size_t len = strlen(roll);
    if (len < 6 || len > 12) {
        return 0;
    }
    for (size_t i = 0; i < len; i++) {
        if (!isalnum((unsigned char)roll[i])) {
            return 0;
        }
    }
    return 1;
}

static int rollEqualsIgnoreCase(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

static int compareRolls(const void *p1, const void *p2) {
    const Seat *s1 = (const Seat *)p1;
    const Seat *s2 = (const Seat *)p2;
    return strcmp(s1->rollNumber, s2->rollNumber);
}

static void assignSeats(Seat *seats, int count, int hallCapacity) {
    if (hallCapacity <= 0) hallCapacity = 1;
    for (int i = 0; i < count; i++) {
        int hall = (i / hallCapacity) + 1;
        int seatInHall = (i % hallCapacity) + 1;
        seats[i].hallNumber = hall;
        snprintf(seats[i].seatNumber, sizeof(seats[i].seatNumber),
                 "H%d-S%02d", hall, seatInHall);
    }
}

static void displayByHall(const Seat *seats, int count, int hallCapacity) {
    if (count == 0) {
        printf("\nNo students currently seated.\n");
        return;
    }
    int totalHalls = ((count - 1) / hallCapacity) + 1;
    printf("\n=== Final Seating Plan (Grouped by Hall) ===\n");
    for (int h = 1; h <= totalHalls; h++) {
        printf("\n--- Hall %d ---\n", h);
        for (int i = 0; i < count; i++) {
            if (seats[i].hallNumber == h) {
                printf("Seat: %-8s | Roll: %-12s | Name: %s\n",
                       seats[i].seatNumber, seats[i].rollNumber, seats[i].studentName);
            }
        }
    }
}

static void freeAllSeats(Seat *seats, int count) {
    if (seats == NULL) return;
    for (int i = 0; i < count; i++) {
        free(seats[i].studentName);
    }
    free(seats);
}

int main(void) {
    int hallCapacity;
    printf("Enter seats per exam hall: ");
    scanf("%d", &hallCapacity);
    clearInputBuffer();
    if (hallCapacity <= 0) hallCapacity = 10;

    int count = 0;
    Seat *seats = (Seat *)malloc(0);

    int choice;
    do {
        printf("\n1. Add Student\n2. Remove Student by Roll\n3. Search by Roll\n");
        printf("4. Sort & Assign Seats\n5. View Seating Plan\n6. Exit\nChoice: ");
        scanf("%d", &choice);
        clearInputBuffer();

        if (choice == 1) {
            char nameBuf[120];
            char rollBuf[15];

            printf("Student Name: ");
            fgets(nameBuf, sizeof(nameBuf), stdin);
            nameBuf[strcspn(nameBuf, "\n")] = '\0';

            printf("Roll Number (6-12 alphanumeric): ");
            fgets(rollBuf, sizeof(rollBuf), stdin);
            rollBuf[strcspn(rollBuf, "\n")] = '\0';

            if (!isValidRoll(rollBuf)) {
                printf("Invalid roll number format.\n");
                continue;
            }

            int dup = 0;
            for (int i = 0; i < count; i++) {
                if (rollEqualsIgnoreCase(seats[i].rollNumber, rollBuf)) {
                    dup = 1;
                    break;
                }
            }
            if (dup) {
                printf("Duplicate roll number rejected.\n");
                continue;
            }

            Seat *temp = (Seat *)realloc(seats, (size_t)(count + 1) * sizeof(Seat));
            if (temp == NULL) {
                printf("Memory allocation failed.\n");
                break;
            }
            seats = temp;

            seats[count].studentName = (char *)malloc(strlen(nameBuf) + 1);
            if (seats[count].studentName == NULL) {
                printf("Name allocation failed.\n");
                break;
            }
            strcpy(seats[count].studentName, nameBuf);
            strcpy(seats[count].rollNumber, rollBuf);
            seats[count].seatNumber[0] = '\0';
            seats[count].hallNumber = 0;
            count++;

            qsort(seats, (size_t)count, sizeof(Seat), compareRolls);
            assignSeats(seats, count, hallCapacity);
            printf("Student added and seats updated.\n");

        } else if (choice == 2) {
            char targetRoll[15];
            printf("Enter Roll Number to remove: ");
            fgets(targetRoll, sizeof(targetRoll), stdin);
            targetRoll[strcspn(targetRoll, "\n")] = '\0';

            int found = -1;
            for (int i = 0; i < count; i++) {
                if (rollEqualsIgnoreCase(seats[i].rollNumber, targetRoll)) {
                    found = i;
                    break;
                }
            }
            if (found == -1) {
                printf("Roll number not found.\n");
            } else {
                free(seats[found].studentName);
                for (int i = found; i < count - 1; i++) {
                    seats[i] = seats[i + 1];
                }
                count--;
                if (count > 0) {
                    Seat *shrunk = (Seat *)realloc(seats, (size_t)count * sizeof(Seat));
                    if (shrunk != NULL) seats = shrunk;
                } else {
                    free(seats);
                    seats = (Seat *)malloc(0);
                }
                assignSeats(seats, count, hallCapacity);
                printf("Student removed and seat numbers regenerated.\n");
            }

        } else if (choice == 3) {
            char queryRoll[15];
            printf("Enter Roll Number to search: ");
            fgets(queryRoll, sizeof(queryRoll), stdin);
            queryRoll[strcspn(queryRoll, "\n")] = '\0';

            int found = -1;
            for (int i = 0; i < count; i++) {
                if (rollEqualsIgnoreCase(seats[i].rollNumber, queryRoll)) {
                    found = i;
                    break;
                }
            }
            if (found == -1) {
                printf("Student not found.\n");
            } else {
                printf("Found: %s | Roll: %s | Seat: %s (Hall %d)\n",
                       seats[found].studentName, seats[found].rollNumber,
                       seats[found].seatNumber, seats[found].hallNumber);
            }

        } else if (choice == 4) {
            qsort(seats, (size_t)count, sizeof(Seat), compareRolls);
            assignSeats(seats, count, hallCapacity);
            printf("Sorted alphabetically and seats assigned.\n");

        } else if (choice == 5) {
            displayByHall(seats, count, hallCapacity);
        }

    } while (choice != 6);

    freeAllSeats(seats, count);
    return 0;
}
