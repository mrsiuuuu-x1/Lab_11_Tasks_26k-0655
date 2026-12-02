#include <ctype.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    char deviceName[30];
    char deviceType;
    float powerRating;
    int isOn;
    int level;
    float hoursUsed;
} Device;

static void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

void toggleDevice(Device *d) {
    if (d == NULL) return;
    if (d->isOn) {
        d->isOn = 0;
        d->level = 0;
    } else {
        d->isOn = 1;
        d->level = 3;
    }
}

void setLevel(Device *d, int newLevel) {
    if (d == NULL) return;
    if (newLevel < 0 || newLevel > 5) {
        printf("Level %d rejected: must be between 0 and 5.\n", newLevel);
        return;
    }
    if (!d->isOn) {
        printf("Cannot set level on '%s' while OFF. Turn it ON first.\n", d->deviceName);
        return;
    }
    d->level = newLevel;
}

float calculatePowerUsage(Device *d, float hours) {
    if (d == NULL || !d->isOn || hours <= 0.0f) {
        return 0.0f;
    }
    return d->powerRating * hours * (d->level / 5.0f);
}

void updateHours(Device *d, float hours) {
    if (d == NULL || hours <= 0.0f) return;
    if (d->isOn) {
        d->hoursUsed += hours;
    } else {
        printf("'%s' is OFF; hours not added.\n", d->deviceName);
    }
}

void printDeviceStatus(Device *d) {
    const char *typeLabel = "Device";
    if (d->deviceType == 'L') typeLabel = "Light";
    else if (d->deviceType == 'F') typeLabel = "Fan";
    else if (d->deviceType == 'C') typeLabel = "AC";

    printf("%s [%s] : %s (Level %d) : %.0fW : %.1f hrs\n",
           d->deviceName,
           typeLabel,
           d->isOn ? "ON" : "OFF",
           d->level,
           d->powerRating,
           d->hoursUsed);
}

void masterOff(Device *devices, int n) {
    for (int i = 0; i < n; i++) {
        Device *cur = devices + i;
        cur->isOn = 0;
        cur->level = 0;
    }
}

int main(void) {
    int n;
    printf("Enter number of smart devices: ");
    scanf("%d", &n);
    clearInputBuffer();

    if (n <= 0) return 0;

    Device devices[n];

    for (int i = 0; i < n; i++) {
        Device *ptr = &devices[i];
        printf("\nDevice %d Name: ", i + 1);
        fgets(ptr->deviceName, sizeof(ptr->deviceName), stdin);
        ptr->deviceName[strcspn(ptr->deviceName, "\n")] = '\0';

        printf("Type (L = Light, F = Fan, C = AC): ");
        scanf(" %c", &ptr->deviceType);
        ptr->deviceType = (char)toupper((unsigned char)ptr->deviceType);

        printf("Power Rating (Watts): ");
        scanf("%f", &ptr->powerRating);

        printf("Initial State (1 = ON, 0 = OFF): ");
        scanf("%d", &ptr->isOn);
        ptr->isOn = ptr->isOn ? 1 : 0;

        if (ptr->isOn) {
            printf("Level (0-5): ");
            scanf("%d", &ptr->level);
            if (ptr->level < 0) ptr->level = 0;
            if (ptr->level > 5) ptr->level = 5;
        } else {
            ptr->level = 0;
        }

        printf("Hours Used Today: ");
        scanf("%f", &ptr->hoursUsed);
        clearInputBuffer();
    }

    if (n >= 1) {
        toggleDevice(&devices[0]);
        setLevel(&devices[0], 4);
        updateHours(&devices[0], 1.5f);
    }

    int onCount = 0;
    float totalWattsNow = 0.0f;
    float maxWatts = -1.0f;
    Device *maxPowerDev = NULL;
    Device *maxHoursDev = &devices[0];

    for (int i = 0; i < n; i++) {
        Device *ptr = &devices[i];
        if (ptr->isOn) {
            onCount++;
        }
        float currentDraw = calculatePowerUsage(ptr, 1.0f);
        totalWattsNow += currentDraw;
        if (currentDraw > maxWatts) {
            maxWatts = currentDraw;
            maxPowerDev = ptr;
        }
        if (ptr->hoursUsed > maxHoursDev->hoursUsed) {
            maxHoursDev = ptr;
        }
    }

    printf("\n--- Device Status ---\n");
    for (int i = 0; i < n; i++) {
        printDeviceStatus(&devices[i]);
    }

    printf("\nDevices currently ON: %d\n", onCount);
    printf("Total current power draw: %.2f W\n", totalWattsNow);
    if (maxPowerDev != NULL) {
        printf("Highest current power consumer: %s (%.2f W)\n", maxPowerDev->deviceName, maxWatts);
    }

    if (maxHoursDev->hoursUsed > 8.0f) {
        printf("WARNING: '%s' has been used for %.1f hours (> 8 hours)!\n",
               maxHoursDev->deviceName, maxHoursDev->hoursUsed);
    }

    float totalWhToday = 0.0f;
    for (int i = 0; i < n; i++) {
        Device *ptr = &devices[i];
        float factor = ptr->isOn ? (ptr->level / 5.0f) : 0.4f;
        totalWhToday += ptr->powerRating * ptr->hoursUsed * factor;
    }
    float totalKwh = totalWhToday / 1000.0f;
    float cost = totalKwh * 15.0f;
    printf("Estimated Daily Energy: %.3f kWh | Cost @ Rs.15/kWh: Rs. %.2f\n", totalKwh, cost);

    masterOff(devices, n);
    printf("\nAll devices turned OFF via master switch.\n");
    for (int i = 0; i < n; i++) {
        printDeviceStatus(devices + i);
    }

    return 0;
}
