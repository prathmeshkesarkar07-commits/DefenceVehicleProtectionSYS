
#ifndef STORAGE_H
#define STORAGE_H

#ifdef __cplusplus
extern "C" {
#endif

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

int loadRecentHealthHistory(
    int vehicleId,
    HealthReading readings[],
    int maxRecords
);

void logEvent(const char *event);
void appendSafetyReport(const char *report);

#ifdef __cplusplus
}
#endif

#endif
