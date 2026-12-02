#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char customerName[50];
    char carType;
    int duration;
    char unit;
    float totalCost;
} Rental;

static void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static float getRate(char carType, char unit) {
    if (carType == 'E') {
        return (unit == 'D') ? 8000.0f : 500.0f;
    } else if (carType == 'S') {
        return (unit == 'D') ? 12000.0f : 800.0f;
    } else {
        return (unit == 'D') ? 22000.0f : 1500.0f;
    }
}

static void printInvoice(const Rental *r) {
    int hours = (r->unit == 'D') ? r->duration * 24 : r->duration;
    float rate = getRate(r->carType, r->unit);
    float subtotal = r->duration * rate;

    float discountPct = 0.0f;
    if (hours > 7 * 24) {
        discountPct = 10.0f;
    } else if (hours > 3 * 24) {
        discountPct = 5.0f;
    }

    float afterDiscount = subtotal * (1.0f - discountPct / 100.0f);
    float tax = afterDiscount * 0.16f;

    printf("\n--- Invoice: %s ---\n", r->customerName);
    printf("Car Type : %c | Duration: %d %c (%d hrs)\n",
           r->carType, r->duration, r->unit, hours);
    printf("Rate     : Rs. %.2f / %c\n", rate, r->unit);
    printf("Discount : %.0f%%\n", discountPct);
    printf("Tax (16%%): Rs. %.2f\n", tax);
    printf("Total    : Rs. %.2f\n", r->totalCost);
}

int main(void) {
    int fleetE = 3, fleetS = 3, fleetL = 2;
    int count = 0;
    Rental *rentals = (Rental *)malloc(0);

    int choice;
    do {
        printf("\n1. New Car Rental\n2. End of Day Summary\n3. Exit\nChoice: ");
        scanf("%d", &choice);
        clearInputBuffer();

        if (choice == 1) {
            char nameBuf[50];
            char typeCh, unitCh;
            int dur;

            printf("Customer Name: ");
            fgets(nameBuf, sizeof(nameBuf), stdin);
            nameBuf[strcspn(nameBuf, "\n")] = '\0';

            printf("Car Type (E = Economy, S = Sedan, L = Luxury): ");
            scanf(" %c", &typeCh);
            typeCh = (char)toupper((unsigned char)typeCh);

            if (typeCh == 'E' && fleetE <= 0) {
                printf("No Economy cars available.\n");
                continue;
            } else if (typeCh == 'S' && fleetS <= 0) {
                printf("No Sedan cars available.\n");
                continue;
            } else if (typeCh == 'L' && fleetL <= 0) {
                printf("No Luxury cars available.\n");
                continue;
            } else if (typeCh != 'E' && typeCh != 'S' && typeCh != 'L') {
                printf("Invalid car type.\n");
                continue;
            }

            printf("Duration: ");
            scanf("%d", &dur);
            printf("Unit (H = hours, D = days): ");
            scanf(" %c", &unitCh);
            unitCh = (char)toupper((unsigned char)unitCh);
            clearInputBuffer();

            if (dur <= 0 || (unitCh != 'H' && unitCh != 'D')) {
                printf("Invalid duration or unit.\n");
                continue;
            }

            Rental *temp = (Rental *)realloc(rentals, (size_t)(count + 1) * sizeof(Rental));
            if (temp == NULL) {
                printf("Memory error.\n");
                break;
            }
            rentals = temp;

            Rental *cur = &rentals[count];
            strcpy(cur->customerName, nameBuf);
            cur->carType = typeCh;
            cur->duration = dur;
            cur->unit = unitCh;

            int hours = (unitCh == 'D') ? dur * 24 : dur;
            float rate = getRate(typeCh, unitCh);
            float base = dur * rate;
            float discRate = (hours > 168) ? 0.10f : ((hours > 72) ? 0.05f : 0.0f);
            float net = base * (1.0f - discRate);
            cur->totalCost = net * 1.16f;

            if (typeCh == 'E') fleetE--;
            else if (typeCh == 'S') fleetS--;
            else fleetL--;

            printInvoice(cur);
            count++;

        } else if (choice == 2) {
            if (count == 0) {
                printf("No rentals recorded today.\n");
                continue;
            }

            int totalHours = 0;
            int maxHours = -1;
            const Rental *longestRental = rentals;
            float totalRevenue = 0.0f;
            float revE = 0.0f, revS = 0.0f, revL = 0.0f;

            for (int i = 0; i < count; i++) {
                Rental *p = rentals + i;
                int h = (p->unit == 'D') ? p->duration * 24 : p->duration;
                totalHours += h;
                totalRevenue += p->totalCost;

                if (h > maxHours) {
                    maxHours = h;
                    longestRental = p;
                }
                if (p->carType == 'E') revE += p->totalCost;
                else if (p->carType == 'S') revS += p->totalCost;
                else revL += p->totalCost;

                printf("Customer: %-20s | Cost: Rs. %.2f\n", p->customerName, p->totalCost);
            }

            printf("\n=== End of Day Summary ===\n");
            printf("Total Rental Time : %d hours (Avg: %.2f hrs)\n",
                   totalHours, (float)totalHours / count);
            printf("Longest Rental    : %s (%d hours)\n",
                   longestRental->customerName, maxHours);
            printf("Revenue Economy   : Rs. %.2f\n", revE);
            printf("Revenue Sedan     : Rs. %.2f\n", revS);
            printf("Revenue Luxury    : Rs. %.2f\n", revL);
            printf("Total Revenue     : Rs. %.2f\n", totalRevenue);
        }

    } while (choice != 3);

    free(rentals);
    return 0;
}
