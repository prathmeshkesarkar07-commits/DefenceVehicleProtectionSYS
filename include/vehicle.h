#ifndef VEHICLE_H
#define VEHICLE_H

#define MAX_VEHICLES 50
#define NAME_LEN 50
#define MODEL_LEN 50

typedef struct {
    int id;
    char name[NAME_LEN];
    char model[MODEL_LEN];
    int year;
    float battery;
    float temperature;
    float vibration;
    int smoke;
    float operatingHours;
    int riskScore;
} Vehicle;

void initializeVehicles(void);
void registerVehicle(void);
void displayVehicles(void);
void updateVehicleHealth(void);
void deleteVehicle(void);
void displayRiskAssessment(void);
void predictiveMaintenance(void);
void missionReadiness(void);
void fleetManagement(void);
void viewEventLogs(void);
void generateSafetyReport(void);
void clearHealthHistory(void);

#endif
