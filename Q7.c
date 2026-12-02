#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char bookTitle[60];
    char memberID[10];
    Date checkoutTime;
    int returnDueDays;
    Date dueDate;
} Checkout;

static void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static int isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

static int daysInMonth(int month, int year) {
    int days[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    return days[month];
}

void calculateDueDate(Checkout *c) {
    if (c == NULL) return;
    Date d = c->checkoutTime;
    int remaining = c->returnDueDays;

    while (remaining > 0) {
        d.day += 1;
        int dim = daysInMonth(d.month, d.year);
        if (d.day > dim) {
            d.day = 1;
            d.month += 1;
            if (d.month > 12) {
                d.month = 1;
                d.year += 1;
            }
        }
        remaining--;
    }
    c->dueDate = d;
}

static long dateToDays(Date d) {
    long total = 0;
    for (int y = 1; y < d.year; y++) {
        total += isLeapYear(y) ? 366L : 365L;
    }
    for (int m = 1; m < d.month; m++) {
        total += daysInMonth(m, d.year);
    }
    total += d.day;
    return total;
}

static int countMemberCheckouts(const Checkout *records, int n, const char *memberID) {
    int cnt = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(records[i].memberID, memberID) == 0) {
            cnt++;
        }
    }
    return cnt;
}

static void printTable(const Checkout *records, int n) {
    printf("\n%-30s | %-10s | %-10s | %-10s\n",
           "Book Title", "Member ID", "Checkout", "Due Date");
    printf("-------------------------------+------------+------------+-----------\n");
    for (int i = 0; i < n; i++) {
        printf("%-30s | %-10s | %02d/%02d/%04d | %02d/%02d/%04d\n",
               records[i].bookTitle, records[i].memberID,
               records[i].checkoutTime.day, records[i].checkoutTime.month, records[i].checkoutTime.year,
               records[i].dueDate.day, records[i].dueDate.month, records[i].dueDate.year);
    }
}

static void printMemberCounts(const Checkout *records, int n) {
    printf("\n--- Active Checkouts Per Member ---\n");
    for (int i = 0; i < n; i++) {
        int alreadyPrinted = 0;
        for (int j = 0; j < i; j++) {
            if (strcmp(records[j].memberID, records[i].memberID) == 0) {
                alreadyPrinted = 1;
                break;
            }
        }
        if (!alreadyPrinted) {
            printf("Member %-10s : %d book(s)\n",
                   records[i].memberID, countMemberCheckouts(records, n, records[i].memberID));
        }
    }
}

int main(void) {
    int count = 0;
    Checkout *records = (Checkout *)malloc(0);

    int choice;
    do {
        printf("\n1. Checkout Book\n2. Return Book\n3. Check Overdue & Fines\n");
        printf("4. View All Checkouts\n5. Exit\nChoice: ");
        scanf("%d", &choice);
        clearInputBuffer();

        if (choice == 1) {
            char memberBuf[10];
            printf("Member ID: ");
            fgets(memberBuf, sizeof(memberBuf), stdin);
            memberBuf[strcspn(memberBuf, "\n")] = '\0';

            if (countMemberCheckouts(records, count, memberBuf) >= 3) {
                printf("Error: Member '%s' already has 3 books checked out!\n", memberBuf);
                continue;
            }

            Checkout *temp = (Checkout *)realloc(records, (size_t)(count + 1) * sizeof(Checkout));
            if (temp == NULL) {
                printf("Memory error.\n");
                break;
            }
            records = temp;

            strcpy(records[count].memberID, memberBuf);
            printf("Book Title: ");
            fgets(records[count].bookTitle, sizeof(records[count].bookTitle), stdin);
            records[count].bookTitle[strcspn(records[count].bookTitle, "\n")] = '\0';

            printf("Checkout Date (DD MM YYYY): ");
            scanf("%d %d %d", &records[count].checkoutTime.day,
                  &records[count].checkoutTime.month, &records[count].checkoutTime.year);
            printf("Borrow Duration (days): ");
            scanf("%d", &records[count].returnDueDays);
            clearInputBuffer();

            calculateDueDate(&records[count]);
            count++;
            printf("Book checked out. Due date: %02d/%02d/%04d\n",
                   records[count - 1].dueDate.day,
                   records[count - 1].dueDate.month,
                   records[count - 1].dueDate.year);

        } else if (choice == 2) {
            char mID[10], title[60];
            printf("Member ID: ");
            fgets(mID, sizeof(mID), stdin);
            mID[strcspn(mID, "\n")] = '\0';
            printf("Book Title: ");
            fgets(title, sizeof(title), stdin);
            title[strcspn(title, "\n")] = '\0';

            int idx = -1;
            for (int i = 0; i < count; i++) {
                if (strcmp(records[i].memberID, mID) == 0 &&
                    strcmp(records[i].bookTitle, title) == 0) {
                    idx = i;
                    break;
                }
            }
            if (idx == -1) {
                printf("Checkout record not found.\n");
            } else {
                for (int i = idx; i < count - 1; i++) {
                    records[i] = records[i + 1];
                }
                count--;
                if (count > 0) {
                    Checkout *shrunk = (Checkout *)realloc(records, (size_t)count * sizeof(Checkout));
                    if (shrunk != NULL) records = shrunk;
                } else {
                    free(records);
                    records = (Checkout *)malloc(0);
                }
                printf("Book returned and record removed.\n");
            }

        } else if (choice == 3) {
            Date today;
            printf("Enter Today's Date (DD MM YYYY): ");
            scanf("%d %d %d", &today.day, &today.month, &today.year);
            clearInputBuffer();

            long todayDays = dateToDays(today);
            int anyOverdue = 0;
            printf("\n--- Overdue Books ---\n");
            for (int i = 0; i < count; i++) {
                long dueDays = dateToDays(records[i].dueDate);
                if (todayDays > dueDays) {
                    long lateDays = todayDays - dueDays;
                    long fine = lateDays * 20L;
                    printf("'%s' (Member %s): %ld day(s) late -> Fine: Rs. %ld\n",
                           records[i].bookTitle, records[i].memberID, lateDays, fine);
                    anyOverdue = 1;
                }
            }
            if (!anyOverdue) {
                printf("No overdue books.\n");
            }

        } else if (choice == 4) {
            printTable(records, count);
            printMemberCounts(records, count);
        }

    } while (choice != 5);

    printTable(records, count);
    printMemberCounts(records, count);
    free(records);
    return 0;
}
