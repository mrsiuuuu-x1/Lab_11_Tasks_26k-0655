#include <ctype.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    char street[40];
    char city[30];
    char postalCode[10];
} Address;

typedef struct {
    int hour;
    int minute;
    int second;
} TimeStamp;

struct PizzaOrder {
    int orderID;
    char customerName[30];
    Address address;
    TimeStamp orderTime;
    TimeStamp deliveryTime;
    char pizzaSize;
    float price;
};

static void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static void readOrder(struct PizzaOrder *ord, int index) {
    printf("\n--- Enter Order %d Details ---\n", index);
    printf("Order ID: ");
    scanf("%d", &ord->orderID);
    clearInputBuffer();

    printf("Customer Name: ");
    fgets(ord->customerName, sizeof(ord->customerName), stdin);
    ord->customerName[strcspn(ord->customerName, "\n")] = '\0';

    printf("Street: ");
    fgets(ord->address.street, sizeof(ord->address.street), stdin);
    ord->address.street[strcspn(ord->address.street, "\n")] = '\0';

    printf("City: ");
    fgets(ord->address.city, sizeof(ord->address.city), stdin);
    ord->address.city[strcspn(ord->address.city, "\n")] = '\0';

    printf("Postal Code: ");
    fgets(ord->address.postalCode, sizeof(ord->address.postalCode), stdin);
    ord->address.postalCode[strcspn(ord->address.postalCode, "\n")] = '\0';

    printf("Order Time (HH MM SS): ");
    scanf("%d %d %d", &ord->orderTime.hour, &ord->orderTime.minute, &ord->orderTime.second);
    clearInputBuffer();

    printf("Pizza Size (S/M/L): ");
    scanf(" %c", &ord->pizzaSize);
    printf("Price (Rs.): ");
    scanf("%f", &ord->price);
    clearInputBuffer();
}

void swapOrders(struct PizzaOrder *a, struct PizzaOrder *b) {
    struct PizzaOrder temp = *a;
    *a = *b;
    *b = temp;
}

void printComparison(struct PizzaOrder *a, struct PizzaOrder *b) {
    printf("\n%-18s | %-22s | %-22s\n", "Field", "Order A", "Order B");
    printf("-------------------+------------------------+------------------------\n");
    printf("%-18s | %-22d | %-22d\n", "Order ID", a->orderID, b->orderID);
    printf("%-18s | %-22s | %-22s\n", "Customer", a->customerName, b->customerName);
    printf("%-18s | %-22s | %-22s\n", "City", a->address.city, b->address.city);
    printf("%-18s | %-22s | %-22s\n", "Postal Code", a->address.postalCode, b->address.postalCode);
    printf("%-18s | %02d:%02d:%02d             | %02d:%02d:%02d\n",
           "Order Time",
           a->orderTime.hour, a->orderTime.minute, a->orderTime.second,
           b->orderTime.hour, b->orderTime.minute, b->orderTime.second);
    printf("%-18s | %02d:%02d:%02d             | %02d:%02d:%02d\n",
           "Delivery Time",
           a->deliveryTime.hour, a->deliveryTime.minute, a->deliveryTime.second,
           b->deliveryTime.hour, b->deliveryTime.minute, b->deliveryTime.second);
    printf("%-18s | %-22c | %-22c\n", "Size", a->pizzaSize, b->pizzaSize);
    printf("%-18s | Rs. %-18.2f | Rs. %-18.2f\n", "Price", a->price, b->price);
}

int main(void) {
    struct PizzaOrder order1, order2;

    readOrder(&order1, 1);
    readOrder(&order2, 2);

    int cityCmp = 0;
    int len1 = (int)strlen(order1.address.city);
    int len2 = (int)strlen(order2.address.city);
    int minLen = len1 < len2 ? len1 : len2;

    for (int i = 0; i < minLen; i++) {
        char c1 = (char)tolower((unsigned char)order1.address.city[i]);
        char c2 = (char)tolower((unsigned char)order2.address.city[i]);
        if (c1 != c2) {
            cityCmp = (c1 < c2) ? -1 : 1;
            break;
        }
    }
    if (cityCmp == 0 && len1 != len2) {
        cityCmp = (len1 < len2) ? -1 : 1;
    }

    if (cityCmp < 0) {
        printf("\nCity '%s' comes first alphabetically.\n", order1.address.city);
    } else if (cityCmp > 0) {
        printf("\nCity '%s' comes first alphabetically.\n", order2.address.city);
    } else {
        printf("\nBoth orders have the same city name.\n");
    }

    int idx = 0;
    int valid1 = (order1.address.postalCode[0] != '\0');
    while (order1.address.postalCode[idx] != '\0') {
        if (!isdigit((unsigned char)order1.address.postalCode[idx])) {
            valid1 = 0;
        }
        idx++;
    }
    if (!valid1) {
        printf("Order 1 postal code is Invalid.\n");
    }

    idx = 0;
    int valid2 = (order2.address.postalCode[0] != '\0');
    while (order2.address.postalCode[idx] != '\0') {
        if (!isdigit((unsigned char)order2.address.postalCode[idx])) {
            valid2 = 0;
        }
        idx++;
    }
    if (!valid2) {
        printf("Order 2 postal code is Invalid.\n");
    }

    long sec1 = order1.orderTime.hour * 3600L + order1.orderTime.minute * 60L + order1.orderTime.second;
    long sec2 = order2.orderTime.hour * 3600L + order2.orderTime.minute * 60L + order2.orderTime.second;

    if (sec1 < sec2) {
        printf("Order #%d (%s) was placed earlier.\n", order1.orderID, order1.customerName);
    } else if (sec2 < sec1) {
        printf("Order #%d (%s) was placed earlier.\n", order2.orderID, order2.customerName);
    } else {
        printf("Both orders were placed at the exact same time.\n");
    }

    printf("\nBefore swap: Order 1 = %s, Order 2 = %s\n", order1.customerName, order2.customerName);
    swapOrders(&order1, &order2);
    printf("After swap : Order 1 = %s, Order 2 = %s\n", order1.customerName, order2.customerName);

    int addMins;
    do {
        printf("\nEnter minutes to add for delivery (1-120): ");
        scanf("%d", &addMins);
    } while (addMins < 1 || addMins > 120);

    order1.deliveryTime = order1.orderTime;
    order1.deliveryTime.minute += addMins;
    while (order1.deliveryTime.minute >= 60) {
        order1.deliveryTime.minute -= 60;
        order1.deliveryTime.hour += 1;
        if (order1.deliveryTime.hour >= 24) {
            order1.deliveryTime.hour %= 24;
            printf("Next day delivery (Order #%d)\n", order1.orderID);
        }
    }

    order2.deliveryTime = order2.orderTime;
    order2.deliveryTime.minute += addMins;
    while (order2.deliveryTime.minute >= 60) {
        order2.deliveryTime.minute -= 60;
        order2.deliveryTime.hour += 1;
        if (order2.deliveryTime.hour >= 24) {
            order2.deliveryTime.hour %= 24;
            printf("Next day delivery (Order #%d)\n", order2.orderID);
        }
    }

    printComparison(&order1, &order2);

    for (int i = 0; i < 1; i++) {
        if (order1.price > order2.price) {
            printf("\nOrder #%d has the higher price by Rs. %.2f.\n",
                   order1.orderID, order1.price - order2.price);
        } else if (order2.price > order1.price) {
            printf("\nOrder #%d has the higher price by Rs. %.2f.\n",
                   order2.orderID, order2.price - order1.price);
        } else {
            printf("\nBoth orders have the same price.\n");
        }
    }

    return 0;
}
