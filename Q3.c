#include <ctype.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    char name[30];
    char classType;
    int health;
    int attack;
    int defense;
    int speed;
    float powerScore;
} Character;

static void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static int equalsIgnoreCase(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

void printRoster(Character *arr, int n) {
    printf("\n%-20s | %-6s | %-4s | %-4s | %-4s | %-4s | %-11s\n",
           "Name", "Class", "HP", "ATK", "DEF", "SPD", "Power Score");
    printf("---------------------+--------+------+------+------+------+------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-20s | %-6c | %-4d | %-4d | %-4d | %-4d | %-11.2f\n",
               arr[i].name, arr[i].classType, arr[i].health,
               arr[i].attack, arr[i].defense, arr[i].speed, arr[i].powerScore);
    }
}

void printCharacterCard(Character *c) {
    const char *className = "Unknown";
    if (c->classType == 'W' || c->classType == 'w') className = "Warrior";
    else if (c->classType == 'M' || c->classType == 'm') className = "Mage";
    else if (c->classType == 'A' || c->classType == 'a') className = "Archer";

    printf("\n******************************\n");
    printf("   TOP CHARACTER STAT CARD\n");
    printf("******************************\n");
    printf("Name       : %s\n", c->name);
    printf("Class      : %s (%c)\n", className, c->classType);
    printf("Health     : %d\n", c->health);
    printf("Attack     : %d\n", c->attack);
    printf("Defense    : %d\n", c->defense);
    printf("Speed      : %d\n", c->speed);
    printf("Power Score: %.2f\n", c->powerScore);
    printf("******************************\n");
}

int main(void) {
    int n;
    printf("Enter number of characters: ");
    scanf("%d", &n);
    clearInputBuffer();

    if (n <= 0) {
        printf("No characters to process.\n");
        return 0;
    }

    Character roster[n];

    for (int i = 0; i < n; i++) {
        int duplicate;
        do {
            duplicate = 0;
            printf("\nEnter Character %d Name: ", i + 1);
            fgets(roster[i].name, sizeof(roster[i].name), stdin);
            roster[i].name[strcspn(roster[i].name, "\n")] = '\0';

            for (int j = 0; j < i; j++) {
                if (equalsIgnoreCase(roster[i].name, roster[j].name)) {
                    printf("Name already taken! Please enter a unique name.\n");
                    duplicate = 1;
                    break;
                }
            }
        } while (duplicate);

        do {
            printf("Enter Class (W = Warrior, M = Mage, A = Archer): ");
            scanf(" %c", &roster[i].classType);
            roster[i].classType = (char)toupper((unsigned char)roster[i].classType);
        } while (roster[i].classType != 'W' && roster[i].classType != 'M' && roster[i].classType != 'A');

        while (1) {
            printf("Enter Health (100-1000): ");
            scanf("%d", &roster[i].health);
            if (roster[i].health >= 100 && roster[i].health <= 1000) break;
            printf("Invalid health.\n");
        }

        while (1) {
            printf("Enter Attack (10-100): ");
            scanf("%d", &roster[i].attack);
            if (roster[i].attack >= 10 && roster[i].attack <= 100) break;
            printf("Invalid attack.\n");
        }

        while (1) {
            printf("Enter Defense (10-100): ");
            scanf("%d", &roster[i].defense);
            if (roster[i].defense >= 10 && roster[i].defense <= 100) break;
            printf("Invalid defense.\n");
        }

        while (1) {
            printf("Enter Speed (10-100): ");
            scanf("%d", &roster[i].speed);
            if (roster[i].speed >= 10 && roster[i].speed <= 100) break;
            printf("Invalid speed.\n");
        }
        clearInputBuffer();
    }

    for (int i = 0; i < n; i++) {
        roster[i].powerScore = (roster[i].health * 0.3f) +
                               (roster[i].attack * 0.3f) +
                               (roster[i].defense * 0.2f) +
                               (roster[i].speed * 0.2f);
    }

    int topIdx = 0;
    int k = 1;
    while (k < n) {
        if (roster[k].powerScore > roster[topIdx].powerScore) {
            topIdx = k;
        }
        k++;
    }
    printf("\nHighest Power Score: %s with %.2f\n",
           roster[topIdx].name, roster[topIdx].powerScore);

    int warriors = 0, mages = 0, archers = 0;
    for (int i = 0; i < n; i++) {
        if (roster[i].classType == 'W') {
            warriors++;
        } else if (roster[i].classType == 'M') {
            mages++;
        } else {
            archers++;
        }
    }
    printf("\nClass Counts -> Warriors: %d | Mages: %d | Archers: %d\n",
           warriors, mages, archers);

    for (int i = 0; i < n; i++) {
        if (roster[i].powerScore > 700.0f && roster[i].attack > 80) {
            printf("WARNING: %s is overpowered (Power Score: %.2f, Attack: %d)!\n",
                   roster[i].name, roster[i].powerScore, roster[i].attack);
        }
    }

    printRoster(roster, n);
    printCharacterCard(&roster[topIdx]);

    return 0;
}
