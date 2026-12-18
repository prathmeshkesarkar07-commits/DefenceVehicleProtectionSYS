#include <stdio.h>
#include <time.h>
#include <string.h>
#include "vehicle.h"
#include "storage.h"

#define VEHICLE_FILE "data/vehicles.csv"
#define HISTORY_FILE "data/health_history.csv"
#define EVENT_FILE "logs/events.log"
#define REPORT_FILE "reports/safety_report.txt"

static void timestampNow(char *buffer, size_t size)
{
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    if (tm_info)
        strftime(buffer, size, "%Y-%m-%d %H:%M:%S", tm_info);
    else
        snprintf(buffer, size, "Unknown");
}

void saveVehicles(const Vehicle vehicles[], int count)
{
    FILE *fp = fopen(VEHICLE_FILE, "w");
    if (!fp) {
        printf("\nERROR: Cannot write %s. Check that the folder exists.\n", VEHICLE_FILE);
        return;
    }

    fprintf(fp, "id,name,model,year,battery,temperature,vibration,smoke,operatingHours,riskScore\n");
    for (int i = 0; i < count; ++i) {
        fprintf(fp, "%d,%s,%s,%d,%.2f,%.2f,%.2f,%d,%.2f,%d\n",
            vehicles[i].id, vehicles[i].name, vehicles[i].model, vehicles[i].year,
            vehicles[i].battery, vehicles[i].temperature, vehicles[i].vibration,
            vehicles[i].smoke, vehicles[i].operatingHours, vehicles[i].riskScore);
    }
    fclose(fp);
}

void loadVehicles(Vehicle vehicles[], int *count)
{
    FILE *fp = fopen(VEHICLE_FILE, "r");
    char line[512];
    *count = 0;
    if (!fp) return;

    if (!fgets(line, sizeof line, fp)) {
        fclose(fp);
        return;
    }

    while (*count < MAX_VEHICLES && fgets(line, sizeof line, fp)) {
        Vehicle v;
        if (sscanf(line, "%d,%49[^,],%49[^,],%d,%f,%f,%f,%d,%f,%d",
            &v.id, v.name, v.model, &v.year, &v.battery, &v.temperature,
            &v.vibration, &v.smoke, &v.operatingHours, &v.riskScore) == 10) {
            vehicles[(*count)++] = v;
        }
    }
    fclose(fp);
}

void saveHealthHistory(const Vehicle *v)
{
    FILE *fp = fopen(HISTORY_FILE, "a+");
    if (!fp) {
        printf("\nERROR: Cannot write health history.\n");
        return;
    }

    fseek(fp, 0, SEEK_END);
    if (ftell(fp) == 0)
        fprintf(fp, "DateTime,VehicleID,Name,Battery,Temperature,Vibration,Smoke,OperatingHours,RiskScore\n");

    char stamp[30];
    timestampNow(stamp, sizeof stamp);
    fprintf(fp, "%s,%d,%s,%.2f,%.2f,%.2f,%d,%.2f,%d\n",
        stamp, v->id, v->name, v->battery, v->temperature, v->vibration,
        v->smoke, v->operatingHours, v->riskScore);
    fclose(fp);
}

int loadRecentHealthHistory(int vehicleId, HealthReading readings[], int maxRecords)
{
    FILE *fp = fopen(HISTORY_FILE, "r");
    char line[512];
    int count = 0;
    if (!fp || maxRecords <= 0) {
        if (fp) fclose(fp);
        return 0;
    }

    if (!fgets(line, sizeof line, fp)) {
        fclose(fp);
        return 0;
    }

    while (fgets(line, sizeof line, fp)) {
        char stamp[30], name[50];
        int id, smoke, risk;
        HealthReading r;
        if (sscanf(line, "%29[^,],%d,%49[^,],%f,%f,%f,%d,%f,%d",
            stamp, &id, name, &r.battery, &r.temperature, &r.vibration,
            &smoke, &r.operatingHours, &risk) != 9 || id != vehicleId)
            continue;
        r.smoke = smoke;
        if (count < maxRecords) {
            readings[count++] = r;
        } else {
            for (int i = 1; i < maxRecords; ++i)
                readings[i - 1] = readings[i];
            readings[maxRecords - 1] = r;
        }
    }
    fclose(fp);
    return count;
}

void logEvent(const char *event)
{
    FILE *fp = fopen(EVENT_FILE, "a");
    if (!fp) {
        printf("\nWARNING: Could not write event log.\n");
        return;
    }
    char stamp[30];
    timestampNow(stamp, sizeof stamp);
    fprintf(fp, "[%s] %s\n", stamp, event);
    fclose(fp);
}

void appendSafetyReport(const char *report)
{
    FILE *fp = fopen(REPORT_FILE, "a");
    if (!fp) {
        printf("\nERROR: Could not write safety report.\n");
        return;
    }
    fprintf(fp, "%s\n", report);
    fclose(fp);
}
