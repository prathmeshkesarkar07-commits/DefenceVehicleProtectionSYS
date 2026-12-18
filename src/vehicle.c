#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "vehicle.h"
#include "storage.h"

static Vehicle vehicles[MAX_VEHICLES];
static int vehicleCount = 0;

static int findVehicle(int id)
{
    for (int i = 0; i < vehicleCount; ++i)
        if (vehicles[i].id == id) return i;
    return -1;
}

static int calculateRisk(const Vehicle *v)
{
    int risk = 0;
    if (v->temperature > 90) risk += 30;
    else if (v->temperature > 80) risk += 20;
    else if (v->temperature > 70) risk += 10;

    if (v->vibration >= 8) risk += 25;
    else if (v->vibration >= 6) risk += 15;
    else if (v->vibration >= 4) risk += 8;

    if (v->battery < 20) risk += 20;
    else if (v->battery < 40) risk += 12;
    else if (v->battery < 60) risk += 5;

    if (v->smoke) risk += 25;
    return risk > 100 ? 100 : risk;
}

static void showRiskLabel(int score)
{
    if (score < 30) printf("NORMAL");
    else if (score < 60) printf("WARNING");
    else printf("CRITICAL");
}

void initializeVehicles(void)
{
    loadVehicles(vehicles, &vehicleCount);
}

void registerVehicle(void)
{
    if (vehicleCount >= MAX_VEHICLES) {
        printf("\nFleet capacity reached.\n");
        return;
    }

    Vehicle v = {0};
    int maxId = 1000;
    for (int i = 0; i < vehicleCount; ++i)
        if (vehicles[i].id > maxId) maxId = vehicles[i].id;
    v.id = maxId + 1;

    printf("\n===== VEHICLE REGISTRATION =====\n");
    printf("Vehicle name: ");
    if (scanf(" %49[^\n]", v.name) != 1) { printf("Invalid name.\n"); return; }
    printf("Vehicle model: ");
    if (scanf(" %49[^\n]", v.model) != 1) { printf("Invalid model.\n"); return; }
    printf("Manufacturing year: ");
    if (scanf("%d", &v.year) != 1 || v.year < 1900 || v.year > 2100) {
        printf("Invalid year.\n"); return;
    }

    v.battery = 100.0f;
    v.temperature = 25.0f;
    v.vibration = 0.0f;
    v.smoke = 0;
    v.operatingHours = 0.0f;
    v.riskScore = 0;

    vehicles[vehicleCount++] = v;
    saveVehicles(vehicles, vehicleCount);
    logEvent("New vehicle registered.");
    printf("\nVehicle registered. Assigned ID: %d\n", v.id);
}

void displayVehicles(void)
{
    if (!vehicleCount) { printf("\nNo vehicles registered.\n"); return; }
    printf("\n========== FLEET VEHICLES ==========\n");
    for (int i = 0; i < vehicleCount; ++i) {
        Vehicle *v = &vehicles[i];
        printf("\nID: %d | Name: %s | Model: %s | Year: %d\n",
            v->id, v->name, v->model, v->year);
        printf("Battery: %.1f%% | Temp: %.1f C | Vibration: %.1f | Smoke: %s\n",
            v->battery, v->temperature, v->vibration, v->smoke ? "YES" : "NO");
        printf("Operating hours: %.1f | Risk: %d/100 (", v->operatingHours, v->riskScore);
        showRiskLabel(v->riskScore);
        printf(")\n");
    }
}

void updateVehicleHealth(void)
{
    int id, index;
    float battery, temp, vibration, hours;
    int smoke;

    if (!vehicleCount) { printf("\nRegister a vehicle first.\n"); return; }
    printf("Enter vehicle ID: ");
    if (scanf("%d", &id) != 1) { printf("Invalid ID.\n"); return; }
    index = findVehicle(id);
    if (index < 0) { printf("Vehicle not found.\n"); return; }

    printf("Battery (0-100): ");
    if (scanf("%f", &battery) != 1 || battery < 0 || battery > 100) { printf("Invalid battery.\n"); return; }
    printf("Temperature (Celsius, >=0): ");
    if (scanf("%f", &temp) != 1 || temp < 0) { printf("Invalid temperature.\n"); return; }
    printf("Vibration (0-10): ");
    if (scanf("%f", &vibration) != 1 || vibration < 0 || vibration > 10) { printf("Invalid vibration.\n"); return; }
    printf("Smoke detected? (1=yes, 0=no): ");
    if (scanf("%d", &smoke) != 1 || (smoke != 0 && smoke != 1)) { printf("Invalid smoke value.\n"); return; }
    printf("Cumulative operating hours (>=0): ");
    if (scanf("%f", &hours) != 1 || hours < 0) { printf("Invalid hours.\n"); return; }

    vehicles[index].battery = battery;
    vehicles[index].temperature = temp;
    vehicles[index].vibration = vibration;
    vehicles[index].smoke = smoke;
    vehicles[index].operatingHours = hours;
    vehicles[index].riskScore = calculateRisk(&vehicles[index]);

    saveVehicles(vehicles, vehicleCount);
    saveHealthHistory(&vehicles[index]);
    logEvent("Vehicle health readings updated and saved.");
    printf("\nHealth readings updated and history saved. Risk score: %d/100\n",
        vehicles[index].riskScore);
}

void deleteVehicle(void)
{
    int id, index;
    if (!vehicleCount) { printf("\nNo vehicles to delete.\n"); return; }
    printf("Enter vehicle ID to delete: ");
    if (scanf("%d", &id) != 1) { printf("Invalid ID.\n"); return; }
    index = findVehicle(id);
    if (index < 0) { printf("Vehicle not found.\n"); return; }

    for (int i = index; i < vehicleCount - 1; ++i)
        vehicles[i] = vehicles[i + 1];
    --vehicleCount;
    saveVehicles(vehicles, vehicleCount);
    logEvent("Vehicle record deleted. Historical rows are retained in CSV.");
    printf("Vehicle deleted. Its old health-history rows are retained for audit.\n");
}

void displayRiskAssessment(void)
{
    int id, index;
    if (!vehicleCount) { printf("\nNo vehicles registered.\n"); return; }
    printf("Enter vehicle ID: ");
    if (scanf("%d", &id) != 1) { printf("Invalid ID.\n"); return; }
    index = findVehicle(id);
    if (index < 0) { printf("Vehicle not found.\n"); return; }

    vehicles[index].riskScore = calculateRisk(&vehicles[index]);
    printf("\n===== RISK ASSESSMENT =====\n");
    printf("Vehicle: %s (ID %d)\n", vehicles[index].name, id);
    printf("Risk score: %d/100 - ", vehicles[index].riskScore);
    showRiskLabel(vehicles[index].riskScore);
    printf("\nPrototype thresholds: 0-29 Normal, 30-59 Warning, 60-100 Critical.\n");
    saveVehicles(vehicles, vehicleCount);
    logEvent("Risk assessment generated.");
}

void predictiveMaintenance(void)
{
    int id, index;
    HealthReading r[3];
    if (!vehicleCount) { printf("\nNo vehicles registered.\n"); return; }
    printf("Enter vehicle ID: ");
    if (scanf("%d", &id) != 1) { printf("Invalid ID.\n"); return; }
    index = findVehicle(id);
    if (index < 0) { printf("Vehicle not found.\n"); return; }

    int n = loadRecentHealthHistory(id, r, 3);
    printf("\n===== PREDICTIVE MAINTENANCE =====\nVehicle: %s | ID: %d\n", vehicles[index].name, id);
    if (n < 2) {
        printf("Not enough history. Record at least 2 readings; 3 are recommended.\n");
        return;
    }

    int flags = 0;
    HealthReading first = r[0], last = r[n - 1];
    printf("Readings analysed: %d (oldest to latest)\n", n);

    printf("\nTemperature: %.1f -> %.1f C: ", first.temperature, last.temperature);
    if (last.temperature > first.temperature) { printf("INCREASING\n"); ++flags; }
    else printf("Stable/decreasing\n");

    printf("Vibration: %.1f -> %.1f: ", first.vibration, last.vibration);
    if (last.vibration > first.vibration) { printf("INCREASING\n"); ++flags; }
    else printf("Stable/decreasing\n");

    printf("Battery: %.1f -> %.1f%%: ", first.battery, last.battery);
    if (last.battery < first.battery) { printf("DECREASING\n"); ++flags; }
    else printf("Stable/increasing\n");

    if (last.smoke) { printf("CRITICAL: Smoke detected in latest reading.\n"); flags += 2; }

    printf("\nRecommendation: ");
    if (last.smoke || flags >= 3) printf("HIGH PRIORITY - arrange immediate technical inspection.\n");
    else if (flags > 0) printf("ATTENTION - schedule maintenance inspection and monitor trends.\n");
    else printf("NORMAL - continue routine monitoring.\n");

    printf("Note: This is rule-based trend analysis, not a trained AI prediction.\n");
    logEvent("Predictive maintenance analysis generated.");
}

void missionReadiness(void)
{
    int id, index, score;
    if (!vehicleCount) { printf("\nNo vehicles registered.\n"); return; }
    printf("Enter vehicle ID: ");
    if (scanf("%d", &id) != 1) { printf("Invalid ID.\n"); return; }
    index = findVehicle(id);
    if (index < 0) { printf("Vehicle not found.\n"); return; }

    score = calculateRisk(&vehicles[index]);
    vehicles[index].riskScore = score;
    printf("\n===== MISSION READINESS =====\n");
    printf("Vehicle: %s (ID %d)\nRisk score: %d/100\n", vehicles[index].name, id, score);
    if (vehicles[index].smoke || score >= 60 || vehicles[index].battery < 20 || vehicles[index].temperature > 90)
        printf("Status: NOT READY - technical inspection required.\n");
    else if (score >= 30 || vehicles[index].battery < 40 || vehicles[index].temperature > 80)
        printf("Status: READY WITH MAINTENANCE WARNING - inspect before deployment.\n");
    else
        printf("Status: READY (based on this academic simulation's rules).\n");
    saveVehicles(vehicles, vehicleCount);
    logEvent("Mission readiness check performed.");
}

void fleetManagement(void)
{
    int ready = 0, warning = 0, notReady = 0;
    if (!vehicleCount) { printf("\nNo vehicles registered.\n"); return; }

    printf("\n===== FLEET MANAGEMENT =====\n");
    for (int i = 0; i < vehicleCount; ++i) {
        Vehicle *v = &vehicles[i];
        int score = calculateRisk(v);
        const char *status;
        if (v->smoke || score >= 60 || v->battery < 20 || v->temperature > 90) {
            status = "NOT READY"; ++notReady;
        } else if (score >= 30 || v->battery < 40 || v->temperature > 80) {
            status = "WARNING"; ++warning;
        } else {
            status = "READY"; ++ready;
        }
        v->riskScore = score;
        printf("ID %d | %-20s | Risk %3d | %s\n", v->id, v->name, score, status);
    }
    printf("\nTotal: %d | Ready: %d | Warning: %d | Not ready: %d\n",
        vehicleCount, ready, warning, notReady);
    printf("Ready fleet percentage: %.1f%%\n", 100.0f * ready / vehicleCount);
    saveVehicles(vehicles, vehicleCount);
    logEvent("Fleet management summary generated.");
}

void viewEventLogs(void)
{
    FILE *fp = fopen("logs/events.log", "r");
    char line[512];
    if (!fp) { printf("\nNo event logs found yet.\n"); return; }
    printf("\n===== EVENT LOGS =====\n");
    while (fgets(line, sizeof line, fp)) printf("%s", line);
    fclose(fp);
}

void generateSafetyReport(void)
{
    int ready = 0, warning = 0, notReady = 0;
    char report[2048];
    size_t used = 0;

    used += (size_t)snprintf(report + used, sizeof report - used,
        "SMART DEFENCE VEHICLE PROTECTION SYSTEM - SAFETY REPORT\n"
        "=======================================================\n");

    for (int i = 0; i < vehicleCount; ++i) {
        Vehicle *v = &vehicles[i];
        int score = calculateRisk(v);
        const char *status;
        if (v->smoke || score >= 60 || v->battery < 20 || v->temperature > 90) {
            status = "NOT READY"; ++notReady;
        } else if (score >= 30 || v->battery < 40 || v->temperature > 80) {
            status = "WARNING"; ++warning;
        } else { status = "READY"; ++ready; }

        if (used < sizeof report)
            used += (size_t)snprintf(report + used, sizeof report - used,
                "\nID: %d | Name: %s | Model: %s\nRisk: %d/100 | Battery: %.1f%% | Temperature: %.1f C | Vibration: %.1f | Smoke: %s\nMission status: %s\n",
                v->id, v->name, v->model, score, v->battery, v->temperature,
                v->vibration, v->smoke ? "YES" : "NO", status);
    }

    if (used < sizeof report)
        snprintf(report + used, sizeof report - used,
            "\nFleet total: %d | Ready: %d | Warning: %d | Not ready: %d\n"
            "This report is generated from user-entered/simulated readings.\n"
            "Risk/readiness thresholds are prototype rules, not military standards.\n",
            vehicleCount, ready, warning, notReady);

    printf("\n%s\n", report);
    appendSafetyReport(report);
    logEvent("Safety report generated and appended to reports/safety_report.txt.");
    printf("Report appended to reports/safety_report.txt\n");
}

void clearHealthHistory(void)
{
    char confirm;
    printf("Delete ALL historical health readings? Vehicle registrations will remain. (y/n): ");
    if (scanf(" %c", &confirm) != 1 || (confirm != 'y' && confirm != 'Y')) {
        printf("Cancelled.\n");
        return;
    }
    FILE *fp = fopen("data/health_history.csv", "w");
    if (!fp) { printf("Could not clear health history.\n"); return; }
    fprintf(fp, "DateTime,VehicleID,Name,Battery,Temperature,Vibration,Smoke,OperatingHours,RiskScore\n");
    fclose(fp);
    logEvent("All health history cleared by user.");
    printf("Health history cleared. Vehicle registrations are unchanged.\n");
}
