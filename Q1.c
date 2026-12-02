#include <stdio.h>
#include <string.h>

typedef struct {
    char customerName[30];
    int cardNumber;
    int cupsBought;
    float totalSpent;
} LoyaltyCard;

static void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

void printCard(LoyaltyCard c) {
    printf("============================\n");
    printf("   BREW HAVEN LOYALTY CARD\n");
    printf("============================\n");
    printf("Name   : %s\n", c.customerName);
    printf("Card # : %d\n", c.cardNumber);
    printf("Cups   : %d\n", c.cupsBought);
    printf("Spent  : Rs. %.2f\n", c.totalSpent);
    printf("============================\n");
}

void addCups(LoyaltyCard *c, int cups, float pricePerCup) {
    if (c == NULL || cups < 0) {
        return;
    }
    c->cupsBought += cups;
    c->totalSpent += cups * pricePerCup;
}

int main(void) {
    LoyaltyCard card1, card2;

    printf("Enter details for Customer 1:\n");
    printf("Name: ");
    fgets(card1.customerName, sizeof(card1.customerName), stdin);
    card1.customerName[strcspn(card1.customerName, "\n")] = '\0';
    printf("Card Number: ");
    scanf("%d", &card1.cardNumber);
    printf("Cups Bought: ");
    scanf("%d", &card1.cupsBought);
    printf("Total Spent (Rs.): ");
    scanf("%f", &card1.totalSpent);
    clearInputBuffer();

    printf("\nEnter details for Customer 2:\n");
    printf("Name: ");
    fgets(card2.customerName, sizeof(card2.customerName), stdin);
    card2.customerName[strcspn(card2.customerName, "\n")] = '\0';
    printf("Card Number: ");
    scanf("%d", &card2.cardNumber);
    printf("Cups Bought: ");
    scanf("%d", &card2.cupsBought);
    printf("Total Spent (Rs.): ");
    scanf("%f", &card2.totalSpent);
    clearInputBuffer();

    printf("\n");
    printCard(card1);
    printCard(card2);

    if (card1.cupsBought > card2.cupsBought) {
        printf("\n%s has bought more cups (%d vs %d).\n",
               card1.customerName, card1.cupsBought, card2.cupsBought);
    } else if (card2.cupsBought > card1.cupsBought) {
        printf("\n%s has bought more cups (%d vs %d).\n",
               card2.customerName, card2.cupsBought, card1.cupsBought);
    } else {
        printf("\nBoth %s and %s have bought the same number of cups (%d).\n",
               card1.customerName, card2.customerName, card1.cupsBought);
    }

    if (card1.cupsBought > 0) {
        printf("Average spent per cup for %s: Rs. %.2f\n",
               card1.customerName, card1.totalSpent / card1.cupsBought);
    } else {
        printf("Average spent per cup for %s: N/A (0 cups)\n", card1.customerName);
    }

    if (card2.cupsBought > 0) {
        printf("Average spent per cup for %s: Rs. %.2f\n",
               card2.customerName, card2.totalSpent / card2.cupsBought);
    } else {
        printf("Average spent per cup for %s: N/A (0 cups)\n", card2.customerName);
    }

    int tierCode1;
    if (card1.cupsBought < 10) tierCode1 = 1;
    else if (card1.cupsBought <= 24) tierCode1 = 2;
    else if (card1.cupsBought <= 49) tierCode1 = 3;
    else tierCode1 = 4;

    printf("%s's Loyalty Tier: ", card1.customerName);
    switch (tierCode1) {
        case 1: printf("Bronze\n"); break;
        case 2: printf("Silver\n"); break;
        case 3: printf("Gold\n"); break;
        case 4: printf("Platinum\n"); break;
        default: printf("Bronze\n"); break;
    }

    int tierCode2;
    if (card2.cupsBought < 10) tierCode2 = 1;
    else if (card2.cupsBought <= 24) tierCode2 = 2;
    else if (card2.cupsBought <= 49) tierCode2 = 3;
    else tierCode2 = 4;

    printf("%s's Loyalty Tier: ", card2.customerName);
    switch (tierCode2) {
        case 1: printf("Bronze\n"); break;
        case 2: printf("Silver\n"); break;
        case 3: printf("Gold\n"); break;
        case 4: printf("Platinum\n"); break;
        default: printf("Bronze\n"); break;
    }

    int extraCups1, extraCups2;
    float price1, price2;
    printf("\nEnter extra cups and price per cup for %s: ", card1.customerName);
    scanf("%d %f", &extraCups1, &price1);
    addCups(&card1, extraCups1, price1);

    printf("Enter extra cups and price per cup for %s: ", card2.customerName);
    scanf("%d %f", &extraCups2, &price2);
    addCups(&card2, extraCups2, price2);

    int nextBonusAt1 = 10;
    while (card1.cupsBought >= nextBonusAt1) {
        card1.cupsBought += 1;
        nextBonusAt1 += 10;
    }

    int nextBonusAt2 = 10;
    while (card2.cupsBought >= nextBonusAt2) {
        card2.cupsBought += 1;
        nextBonusAt2 += 10;
    }

    printf("\n--- Updated Cards After Bonus Cups ---\n");
    printCard(card1);
    printCard(card2);

    return 0;
}
