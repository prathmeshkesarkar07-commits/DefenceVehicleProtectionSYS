#ifndef STORAGE_H
#define STORAGE_H

#include "vehicle.h"

typedef struct {
    float battery;
    float temperature;
    float vibration;
    int smoke;
    float operatingHours;
} HealthReading;

void saveVehicles(const Vehicle vehicles[], int count);
void loadVehicles(Vehicle vehicles[], int *count);
void saveHealthHistory(const Vehicle *vehicle);
int loadRecentHealthHistory(int vehicleId, HealthReading readings[], int maxRecords);
void logEvent(const char *event);
void appendSafetyReport(const char *report);

#endif
