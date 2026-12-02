#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int gateID;
    int entries;
    int exits;
    int isOpen;
} Gate;

static int findGateIndex(const Gate *gates, int n, int id) {
    for (int i = 0; i < n; i++) {
        if (gates[i].gateID == id) {
            return i;
        }
    }
    return -1;
}

static void displayReport(const Gate *gates, int n, int maxCapacity) {
    int totalEntries = 0;
    int totalExits = 0;
    int topIdx = 0;

    for (int i = 0; i < n; i++) {
        totalEntries += gates[i].entries;
        totalExits += gates[i].exits;
        if (gates[i].entries > gates[topIdx].entries) {
            topIdx = i;
        }
    }

    int inside = totalEntries - totalExits;

    Gate *sorted = (Gate *)malloc((size_t)n * sizeof(Gate));
    if (sorted != NULL) {
        for (int i = 0; i < n; i++) sorted[i] = gates[i];
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - i - 1; j++) {
                if (sorted[j].entries < sorted[j + 1].entries) {
                    Gate tmp = sorted[j];
                    sorted[j] = sorted[j + 1];
                    sorted[j + 1] = tmp;
                }
            }
        }
    }

    printf("\n=== Event Attendance Report ===\n");
    printf("Total Attendees (Entries): %d\n", totalEntries);
    printf("Currently Inside Venue   : %d / %d\n", inside, maxCapacity);
    if (maxCapacity > 0 && inside >= (int)(0.9 * maxCapacity)) {
        printf("WARNING: Venue has reached 90%% or more of capacity!\n");
    }
    if (n > 0) {
        printf("Highest Attendance Gate  : Gate #%d (%d entries)\n",
               gates[topIdx].gateID, gates[topIdx].entries);
    }

    printf("\n%-8s | %-8s | %-8s | %-8s | %-10s\n",
           "Gate ID", "Status", "Entries", "Exits", "Share (%)");
    printf("---------+----------+----------+----------+-----------\n");
    for (int i = 0; i < n; i++) {
        const Gate *g = sorted ? &sorted[i] : &gates[i];
        float share = (totalEntries > 0) ? (g->entries * 100.0f) / totalEntries : 0.0f;
        printf("%-8d | %-8s | %-8d | %-8d | %9.1f%%\n",
               g->gateID, g->isOpen ? "OPEN" : "CLOSED", g->entries, g->exits, share);
    }

    free(sorted);
}

int main(void) {
    int maxCapacity, initialGates;
    printf("Enter Venue Maximum Capacity: ");
    scanf("%d", &maxCapacity);
    printf("Enter Initial Number of Gates: ");
    scanf("%d", &initialGates);

    if (initialGates <= 0) initialGates = 1;
    int count = initialGates;
    Gate *gates = (Gate *)malloc((size_t)count * sizeof(Gate));

    for (int i = 0; i < count; i++) {
        gates[i].gateID = i + 1;
        gates[i].entries = 0;
        gates[i].exits = 0;
        gates[i].isOpen = 1;
    }

    int choice;
    do {
        printf("\n1. Record Entries\n2. Record Exits\n3. Toggle Gate Open/Close\n");
        printf("4. Add New Gate\n5. View Report\n6. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            int id, people;
            printf("Gate ID: ");
            scanf("%d", &id);
            int idx = findGateIndex(gates, count, id);
            if (idx == -1) {
                printf("Gate not found.\n");
                continue;
            }
            if (!gates[idx].isOpen) {
                printf("Gate #%d is CLOSED and cannot record entries.\n", id);
                continue;
            }
            printf("Number of people entering: ");
            scanf("%d", &people);
            if (people <= 0) continue;

            int totIn = 0, totOut = 0;
            for (int i = 0; i < count; i++) {
                totIn += gates[i].entries;
                totOut += gates[i].exits;
            }
            int inside = totIn - totOut;

            if (inside + people > maxCapacity) {
                printf("Entry rejected: would exceed max capacity (%d).\n", maxCapacity);
                continue;
            }

            gates[idx].entries += people;
            inside += people;
            if (maxCapacity > 0 && inside >= (int)(0.9 * maxCapacity)) {
                printf("WARNING: Venue is at %.1f%% capacity!\n", (inside * 100.0f) / maxCapacity);
            }

        } else if (choice == 2) {
            int id, people;
            printf("Gate ID: ");
            scanf("%d", &id);
            int idx = findGateIndex(gates, count, id);
            if (idx == -1) {
                printf("Gate not found.\n");
                continue;
            }
            printf("Number of people exiting: ");
            scanf("%d", &people);
            if (people <= 0) continue;

            int totIn = 0, totOut = 0;
            for (int i = 0; i < count; i++) {
                totIn += gates[i].entries;
                totOut += gates[i].exits;
            }
            int inside = totIn - totOut;

            if (gates[idx].exits + people > gates[idx].entries || people > inside) {
                printf("Exit rejected: invalid exit count.\n");
                continue;
            }
            gates[idx].exits += people;

        } else if (choice == 3) {
            int id;
            printf("Gate ID to open/close: ");
            scanf("%d", &id);
            int idx = findGateIndex(gates, count, id);
            if (idx == -1) {
                printf("Gate not found.\n");
            } else {
                gates[idx].isOpen = !gates[idx].isOpen;
                printf("Gate #%d is now %s.\n", id, gates[idx].isOpen ? "OPEN" : "CLOSED");
            }

        } else if (choice == 4) {
            Gate *temp = (Gate *)realloc(gates, (size_t)(count + 1) * sizeof(Gate));
            if (temp == NULL) {
                printf("Memory error.\n");
                break;
            }
            gates = temp;
            gates[count].gateID = count + 1;
            gates[count].entries = 0;
            gates[count].exits = 0;
            gates[count].isOpen = 1;
            count++;
            printf("Added Gate #%d.\n", gates[count - 1].gateID);

        } else if (choice == 5) {
            displayReport(gates, count, maxCapacity);
        }

    } while (choice != 6);

    displayReport(gates, count, maxCapacity);
    free(gates);
    return 0;
}
