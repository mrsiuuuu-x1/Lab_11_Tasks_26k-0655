#include <math.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int hour;
    int minute;
    float temperature;
} Reading;

static int toMinutes(int h, int m) {
    return h * 60 + m;
}

static void printSummary(const Reading *arr, int n, float highAlert, float lowAlert) {
    if (n == 0) {
        printf("\nNo readings recorded.\n");
        return;
    }

    int maxIdx = 0, minIdx = 0;
    float sum = 0.0f;
    int highCount = 0, lowCount = 0;
    int streak = 0, maxStreak = 0;

    printf("\n=== All Recorded Readings ===\n");
    for (int i = 0; i < n; i++) {
        printf("%2d. Time %02d:%02d -> %.2f C\n",
               i + 1, arr[i].hour, arr[i].minute, arr[i].temperature);

        sum += arr[i].temperature;
        if (arr[i].temperature > arr[maxIdx].temperature) maxIdx = i;
        if (arr[i].temperature < arr[minIdx].temperature) minIdx = i;

        if (arr[i].temperature > highAlert) {
            highCount++;
            streak++;
            if (streak > maxStreak) maxStreak = streak;
        } else {
            streak = 0;
        }

        if (arr[i].temperature < lowAlert) {
            lowCount++;
        }
    }

    float avg = sum / n;
    float range = arr[maxIdx].temperature - arr[minIdx].temperature;

    printf("\n=== Daily Temperature Summary ===\n");
    printf("Highest Temp : %.2f C at %02d:%02d\n",
           arr[maxIdx].temperature, arr[maxIdx].hour, arr[maxIdx].minute);
    printf("Lowest Temp  : %.2f C at %02d:%02d\n",
           arr[minIdx].temperature, arr[minIdx].hour, arr[minIdx].minute);
    printf("Average Temp : %.2f C\n", avg);
    printf("Temp Range   : %.2f C\n", range);
    printf("High Alerts (> %.1f C) : %d\n", highAlert, highCount);
    printf("Low Alerts  (< %.1f C) : %d\n", lowAlert, lowCount);
    printf("Longest Continuous High Alert Streak: %d reading(s)\n", maxStreak);

    printf("\n--- Sudden Changes (> 5.0 C) ---\n");
    int anySudden = 0;
    for (int i = 1; i < n; i++) {
        float diff = fabsf(arr[i].temperature - arr[i - 1].temperature);
        if (diff > 5.0f) {
            printf("Between %02d:%02d (%.2f C) and %02d:%02d (%.2f C): change of %.2f C\n",
                   arr[i - 1].hour, arr[i - 1].minute, arr[i - 1].temperature,
                   arr[i].hour, arr[i].minute, arr[i].temperature, diff);
            anySudden = 1;
        }
    }
    if (!anySudden) {
        printf("None detected.\n");
    }
}

int main(void) {
    float highAlert, lowAlert;
    printf("Enter High Alert threshold (C): ");
    scanf("%f", &highAlert);
    printf("Enter Low Alert threshold (C): ");
    scanf("%f", &lowAlert);

    int count = 0;
    Reading *readings = (Reading *)malloc(0);

    int choice;
    do {
        printf("\n1. Add Reading\n2. Delete Reading\n3. View Summary Report\n4. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            int h, m;
            float temp;
            printf("Enter time (HH MM): ");
            scanf("%d %d", &h, &m);
            printf("Enter temperature (C): ");
            scanf("%f", &temp);

            if (h < 0 || h > 23 || m < 0 || m > 59) {
                printf("Invalid time values.\n");
                continue;
            }

            if (count > 0 && toMinutes(h, m) < toMinutes(readings[count - 1].hour, readings[count - 1].minute)) {
                printf("Rejected: time %02d:%02d is earlier than previous reading %02d:%02d.\n",
                       h, m, readings[count - 1].hour, readings[count - 1].minute);
                continue;
            }

            Reading *resized = (Reading *)realloc(readings, (size_t)(count + 1) * sizeof(Reading));
            if (resized == NULL) {
                printf("Memory allocation failed.\n");
                break;
            }
            readings = resized;
            readings[count].hour = h;
            readings[count].minute = m;
            readings[count].temperature = temp;
            count++;
            printf("Reading added.\n");

        } else if (choice == 2) {
            if (count == 0) {
                printf("No readings to delete.\n");
                continue;
            }
            int delIdx;
            printf("Enter reading number to delete (1 to %d): ", count);
            scanf("%d", &delIdx);
            if (delIdx < 1 || delIdx > count) {
                printf("Invalid index.\n");
                continue;
            }
            for (int i = delIdx - 1; i < count - 1; i++) {
                readings[i] = readings[i + 1];
            }
            count--;
            if (count > 0) {
                Reading *shrunk = (Reading *)realloc(readings, (size_t)count * sizeof(Reading));
                if (shrunk != NULL) readings = shrunk;
            } else {
                free(readings);
                readings = (Reading *)malloc(0);
            }
            printf("Reading deleted.\n");

        } else if (choice == 3) {
            printSummary(readings, count, highAlert, lowAlert);
        }

    } while (choice != 4);

    printSummary(readings, count, highAlert, lowAlert);
    free(readings);
    return 0;
}
