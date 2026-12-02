#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int month;
    int year;
} Date;

typedef struct {
    char medicineName[40];
    int quantityAvailable;
    float unitPrice;
    int reorderLevel;
    Date expiry;
} Medicine;

static void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static int nameEqualsIgnoreCase(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

static int findMedicine(const Medicine *inv, int n, const char *name) {
    for (int i = 0; i < n; i++) {
        if (nameEqualsIgnoreCase(inv[i].medicineName, name)) {
            return i;
        }
    }
    return -1;
}

static void showInventory(const Medicine *inv, int n) {
    printf("\n%-24s | %-5s | %-9s | %-7s | %-7s\n",
           "Medicine", "Qty", "Price", "Reorder", "Expiry");
    printf("-------------------------+-------+-----------+---------+--------\n");
    for (int i = 0; i < n; i++) {
        printf("%-24s | %-5d | Rs. %-5.2f | %-7d | %02d/%04d\n",
               inv[i].medicineName, inv[i].quantityAvailable,
               inv[i].unitPrice, inv[i].reorderLevel,
               inv[i].expiry.month, inv[i].expiry.year);
    }
}

int main(void) {
    int count = 0;
    Medicine *inv = (Medicine *)malloc(0);

    int choice;
    do {
        printf("\n1. Add Medicine\n2. Remove Medicine\n3. Sell Medicine\n4. Restock Medicine\n");
        printf("5. Search Medicine\n6. Stock Alerts & Expiry Check\n7. View Inventory & Exit\nChoice: ");
        scanf("%d", &choice);
        clearInputBuffer();

        if (choice == 1) {
            char nameBuf[40];
            printf("Medicine Name: ");
            fgets(nameBuf, sizeof(nameBuf), stdin);
            nameBuf[strcspn(nameBuf, "\n")] = '\0';

            if (findMedicine(inv, count, nameBuf) != -1) {
                printf("Duplicate medicine name rejected.\n");
                continue;
            }

            Medicine *temp = (Medicine *)realloc(inv, (size_t)(count + 1) * sizeof(Medicine));
            if (temp == NULL) {
                printf("Memory error.\n");
                break;
            }
            inv = temp;

            strcpy(inv[count].medicineName, nameBuf);
            printf("Quantity Available: ");
            scanf("%d", &inv[count].quantityAvailable);
            printf("Unit Price (Rs.): ");
            scanf("%f", &inv[count].unitPrice);
            printf("Reorder Level: ");
            scanf("%d", &inv[count].reorderLevel);
            printf("Expiry Date (MM YYYY): ");
            scanf("%d %d", &inv[count].expiry.month, &inv[count].expiry.year);
            clearInputBuffer();

            count++;
            printf("Medicine added.\n");

        } else if (choice == 2) {
            char nameBuf[40];
            printf("Enter Medicine Name to remove: ");
            fgets(nameBuf, sizeof(nameBuf), stdin);
            nameBuf[strcspn(nameBuf, "\n")] = '\0';

            int idx = findMedicine(inv, count, nameBuf);
            if (idx == -1) {
                printf("Medicine not found.\n");
            } else {
                for (int i = idx; i < count - 1; i++) {
                    inv[i] = inv[i + 1];
                }
                count--;
                if (count > 0) {
                    Medicine *shrunk = (Medicine *)realloc(inv, (size_t)count * sizeof(Medicine));
                    if (shrunk != NULL) inv = shrunk;
                } else {
                    free(inv);
                    inv = (Medicine *)malloc(0);
                }
                printf("Medicine removed.\n");
            }

        } else if (choice == 3) {
            char nameBuf[40];
            int qty;
            printf("Medicine Name to sell: ");
            fgets(nameBuf, sizeof(nameBuf), stdin);
            nameBuf[strcspn(nameBuf, "\n")] = '\0';

            int idx = findMedicine(inv, count, nameBuf);
            if (idx == -1) {
                printf("Medicine not found.\n");
                continue;
            }
            printf("Quantity to sell: ");
            scanf("%d", &qty);
            clearInputBuffer();

            if (qty <= 0 || qty > inv[idx].quantityAvailable) {
                printf("Sale rejected: insufficient stock (%d available).\n", inv[idx].quantityAvailable);
            } else {
                inv[idx].quantityAvailable -= qty;
                float bill = qty * inv[idx].unitPrice;
                printf("Sold %d unit(s) of %s. Bill Amount: Rs. %.2f\n",
                       qty, inv[idx].medicineName, bill);
            }

        } else if (choice == 4) {
            char nameBuf[40];
            int qty;
            printf("Medicine Name to restock: ");
            fgets(nameBuf, sizeof(nameBuf), stdin);
            nameBuf[strcspn(nameBuf, "\n")] = '\0';

            int idx = findMedicine(inv, count, nameBuf);
            if (idx == -1) {
                printf("Medicine not found.\n");
                continue;
            }
            printf("Quantity to add: ");
            scanf("%d", &qty);
            clearInputBuffer();

            if (qty > 0) {
                inv[idx].quantityAvailable += qty;
                printf("Restocked. New quantity: %d\n", inv[idx].quantityAvailable);
            }

        } else if (choice == 5) {
            char nameBuf[40];
            printf("Enter Medicine Name to search: ");
            fgets(nameBuf, sizeof(nameBuf), stdin);
            nameBuf[strcspn(nameBuf, "\n")] = '\0';

            int idx = findMedicine(inv, count, nameBuf);
            if (idx == -1) {
                printf("Medicine not found.\n");
            } else {
                Medicine *m = &inv[idx];
                printf("Name: %s | Qty: %d | Unit Price: Rs. %.2f | Reorder: %d | Expiry: %02d/%04d\n",
                       m->medicineName, m->quantityAvailable, m->unitPrice, m->reorderLevel,
                       m->expiry.month, m->expiry.year);
            }

        } else if (choice == 6) {
            int curM, curY;
            printf("Enter Current Month and Year (MM YYYY): ");
            scanf("%d %d", &curM, &curY);
            clearInputBuffer();

            float totalValue = 0.0f;
            float maxStockVal = -1.0f;
            int maxValIdx = -1;
            int curTotalMonths = curY * 12 + curM;

            printf("\n--- Low Stock Alerts ---\n");
            for (int i = 0; i < count; i++) {
                float stockVal = inv[i].quantityAvailable * inv[i].unitPrice;
                totalValue += stockVal;
                if (stockVal > maxStockVal) {
                    maxStockVal = stockVal;
                    maxValIdx = i;
                }
                if (inv[i].quantityAvailable < inv[i].reorderLevel) {
                    printf("LOW STOCK: %s (Qty: %d, Reorder Level: %d)\n",
                           inv[i].medicineName, inv[i].quantityAvailable, inv[i].reorderLevel);
                }
            }

            printf("\n--- Expired & Expiring Within 3 Months ---\n");
            for (int i = 0; i < count; i++) {
                int expTotalMonths = inv[i].expiry.year * 12 + inv[i].expiry.month;
                int diffMonths = expTotalMonths - curTotalMonths;
                if (diffMonths < 0) {
                    printf("EXPIRED: %s (%02d/%04d)\n",
                           inv[i].medicineName, inv[i].expiry.month, inv[i].expiry.year);
                } else if (diffMonths <= 3) {
                    printf("EXPIRING SOON (%d mo): %s (%02d/%04d)\n",
                           diffMonths, inv[i].medicineName, inv[i].expiry.month, inv[i].expiry.year);
                }
            }

            printf("\nTotal Inventory Value: Rs. %.2f\n", totalValue);
            if (maxValIdx != -1) {
                printf("Highest Stock Value  : %s (Rs. %.2f)\n",
                       inv[maxValIdx].medicineName, maxStockVal);
            }
        }

    } while (choice != 7);

    showInventory(inv, count);
    free(inv);
    return 0;
}
