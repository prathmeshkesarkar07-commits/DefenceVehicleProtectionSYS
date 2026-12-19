
#include <stdio.h>
#include <time.h>
#include <string.h>
#include <math.h>

#include "vehicle.h"
#include "storage.h"

/* File paths used by the system. */
#define VEHICLE_FILE "data/vehicles.csv"
#define HISTORY_FILE "data/health_history.csv"
#define EVENT_FILE   "logs/events.log"
#define REPORT_FILE  "reports/safety_report.txt"

#define MAX_LINE_LENGTH 512

/*
 * Generates the current date and time.
 * If the system time is unavailable, stores "Unknown".
 */
static void timestampNow(char *buffer, size_t size)
{
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);

    if (buffer == NULL || size == 0)
        return;

    if (tm_info != NULL)
    {
        if (strftime(buffer, size, "%Y-%m-%d %H:%M:%S", tm_info) == 0)
            snprintf(buffer, size, "Unknown");
    }
    else
    {
        snprintf(buffer, size, "Unknown");
    }
}

/*
 * Validates vehicle data before saving or loading it.
 * Rejects invalid numerical values and non-finite floats.
 */
static int isValidVehicle(const Vehicle *v)
{
    if (v == NULL)
        return 0;

    if (v->id <= 0)
        return 0;

    if (v->name[0] == '\0' || v->model[0] == '\0')
        return 0;

    if (v->year < 1900 || v->year > 2100)
        return 0;

    if (!isfinite(v->battery) ||
        !isfinite(v->temperature) ||
        !isfinite(v->vibration) ||
        !isfinite(v->operatingHours))
        return 0;

    if (v->battery < 0 || v->battery > 100)
        return 0;

    if (v->temperature < 0)
        return 0;

    if (v->vibration < 0 || v->vibration > 10)
        return 0;

    if (v->smoke != 0 && v->smoke != 1)
        return 0;

    if (v->operatingHours < 0)
        return 0;

    if (v->riskScore < 0 || v->riskScore > 100)
        return 0;

    return 1;
}

/*
 * Saves all registered vehicles to the CSV file.
 * Invalid records are not written.
 */
void saveVehicles(const Vehicle vehicles[], int count)
{
    FILE *fp;

    if (vehicles == NULL || count < 0 || count > MAX_VEHICLES)
    {
        printf("\nERROR: Invalid vehicle data or vehicle count.\n");
        return;
    }

    fp = fopen(VEHICLE_FILE, "w");

    if (fp == NULL)
    {
        printf("\nERROR: Cannot write %s.\n", VEHICLE_FILE);
        printf("Check whether the data folder exists and is accessible.\n");
        return;
    }

    fprintf(fp,
        "id,name,model,year,battery,temperature,vibration,"
        "smoke,operatingHours,riskScore\n");

    for (int i = 0; i < count; i++)
    {
        if (!isValidVehicle(&vehicles[i]))
        {
            printf("\nWARNING: Invalid vehicle ID %d skipped while saving.\n",
                   vehicles[i].id);
            continue;
        }

        /*
         * CSV fields are comma-separated.
         * Names and models containing commas or newlines
         * should be rejected by vehicle input validation.
         */
        if (strchr(vehicles[i].name, ',') != NULL ||
            strchr(vehicles[i].model, ',') != NULL ||
            strchr(vehicles[i].name, '\n') != NULL ||
            strchr(vehicles[i].model, '\n') != NULL)
        {
            printf("\nWARNING: Invalid name/model for vehicle ID %d.\n",
                   vehicles[i].id);
            continue;
        }

        if (fprintf(fp, "%d,%s,%s,%d,%.2f,%.2f,%.2f,%d,%.2f,%d\n",
            vehicles[i].id,
            vehicles[i].name,
            vehicles[i].model,
            vehicles[i].year,
            vehicles[i].battery,
            vehicles[i].temperature,
            vehicles[i].vibration,
            vehicles[i].smoke,
            vehicles[i].operatingHours,
            vehicles[i].riskScore) < 0)
        {
            printf("\nERROR: Failed while writing vehicle data.\n");
            fclose(fp);
            return;
        }
    }

    if (fclose(fp) != 0)
    {
        printf("\nERROR: Could not properly close vehicle file.\n");
        return;
    }

    printf("\nVehicle data saved successfully.\n");
}

/*
 * Loads vehicle records from the CSV file.
 * Invalid or corrupted records are skipped.
 */
void loadVehicles(Vehicle vehicles[], int *count)
{
    FILE *fp;
    char line[MAX_LINE_LENGTH];

    if (vehicles == NULL || count == NULL)
    {
        printf("\nERROR: Invalid memory reference while loading vehicles.\n");
        return;
    }

    *count = 0;

    fp = fopen(VEHICLE_FILE, "r");

    /*
     * The file may not exist during the first program run.
     * This is not necessarily an error.
     */
    if (fp == NULL)
        return;

    /* Skip the CSV header. */
    if (fgets(line, sizeof(line), fp) == NULL)
    {
        fclose(fp);
        return;
    }

    while (*count < MAX_VEHICLES &&
           fgets(line, sizeof(line), fp) != NULL)
    {
        Vehicle v;
        char extra;

        memset(&v, 0, sizeof(v));

        /*
         * The extra character check rejects records
         * containing unexpected trailing data.
         */
        int fields = sscanf(line,
            "%d,%49[^,],%49[^,],%d,%f,%f,%f,%d,%f,%d %c",
            &v.id,
            v.name,
            v.model,
            &v.year,
            &v.battery,
            &v.temperature,
            &v.vibration,
            &v.smoke,
            &v.operatingHours,
            &v.riskScore,
            &extra);

        if (fields != 10)
        {
            printf("\nWARNING: Corrupted vehicle record skipped.\n");
            continue;
        }

        if (!isValidVehicle(&v))
        {
            printf("\nWARNING: Invalid vehicle record skipped.\n");
            continue;
        }

        /* Prevent duplicate vehicle IDs from being loaded. */
        int duplicate = 0;

        for (int i = 0; i < *count; i++)
        {
            if (vehicles[i].id == v.id)
            {
                duplicate = 1;
                break;
            }
        }

        if (!duplicate)
        {
            vehicles[*count] = v;
            (*count)++;
        }
        else
        {
            printf("\nWARNING: Duplicate vehicle ID skipped.\n");
        }
    }

    fclose(fp);
}

/*
 * Saves the latest health reading of a vehicle
 * by appending a new record to the history CSV file.
 */
void saveHealthHistory(const Vehicle *v)
{
    FILE *fp;
    char stamp[30];

    if (!isValidVehicle(v))
    {
        printf("\nERROR: Invalid vehicle health data. History not saved.\n");
        return;
    }

    fp = fopen(HISTORY_FILE, "a+");

    if (fp == NULL)
    {
        printf("\nERROR: Cannot write health history file.\n");
        return;
    }

    /* Add the CSV header when the file is empty. */
    if (fseek(fp, 0, SEEK_END) != 0)
    {
        printf("\nERROR: Could not access health history file.\n");
        fclose(fp);
        return;
    }

    if (ftell(fp) == 0)
    {
        fprintf(fp,
            "DateTime,VehicleID,Name,Battery,Temperature,"
            "Vibration,Smoke,OperatingHours,RiskScore\n");
    }

    timestampNow(stamp, sizeof(stamp));

    if (fprintf(fp, "%s,%d,%s,%.2f,%.2f,%.2f,%d,%.2f,%d\n",
        stamp,
        v->id,
        v->name,
        v->battery,
        v->temperature,
        v->vibration,
        v->smoke,
        v->operatingHours,
        v->riskScore) < 0)
    {
        printf("\nERROR: Failed to save health history.\n");
    }
    else
    {
        printf("\nHealth history saved successfully.\n");
    }

    fclose(fp);
}

/*
 * Loads the most recent health readings of a particular vehicle.
 * Only valid readings are returned.
 */
int loadRecentHealthHistory(
    int vehicleId,
    HealthReading readings[],
    int maxRecords)
{
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    int count = 0;

    if (vehicleId <= 0 || readings == NULL || maxRecords <= 0)
        return 0;

    fp = fopen(HISTORY_FILE, "r");

    if (fp == NULL)
        return 0;

    /* Skip CSV header. */
    if (fgets(line, sizeof(line), fp) == NULL)
    {
        fclose(fp);
        return 0;
    }

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        char stamp[30];
        char name[50];
        char extra;

        int id, smoke, risk;
        HealthReading r;

        memset(&r, 0, sizeof(r));

        int fields = sscanf(line,
            "%29[^,],%d,%49[^,],%f,%f,%f,%d,%f,%d %c",
            stamp,
            &id,
            name,
            &r.battery,
            &r.temperature,
            &r.vibration,
            &smoke,
            &r.operatingHours,
            &risk,
            &extra);

        if (fields != 9 || id != vehicleId)
            continue;

        r.smoke = smoke;

        /* Validate health values before adding the reading. */
        if (!isfinite(r.battery) ||
            !isfinite(r.temperature) ||
            !isfinite(r.vibration) ||
            !isfinite(r.operatingHours))
            continue;

        if (r.battery < 0 || r.battery > 100 ||
            r.temperature < 0 ||
            r.vibration < 0 || r.vibration > 10 ||
            (r.smoke != 0 && r.smoke != 1) ||
            r.operatingHours < 0 ||
            risk < 0 || risk > 100)
            continue;

        /*
         * Maintain only the latest maxRecords readings.
         * When full, discard the oldest reading.
         */
        if (count < maxRecords)
        {
            readings[count++] = r;
        }
        else
        {
            for (int i = 1; i < maxRecords; i++)
            {
                readings[i - 1] = readings[i];
            }

            readings[maxRecords - 1] = r;
        }
    }

    fclose(fp);

    return count;
}

/*
 * Appends an event with a timestamp to the event log file.
 */
void logEvent(const char *event)
{
    FILE *fp;
    char stamp[30];

    if (event == NULL || event[0] == '\0')
    {
        printf("\nWARNING: Empty event cannot be logged.\n");
        return;
    }

    fp = fopen(EVENT_FILE, "a");

    if (fp == NULL)
    {
        printf("\nWARNING: Could not write event log.\n");
        return;
    }

    timestampNow(stamp, sizeof(stamp));

    if (fprintf(fp, "[%s] %s\n", stamp, event) < 0)
    {
        printf("\nWARNING: Failed to write event log.\n");
    }

    fclose(fp);
}

/*
 * Appends a generated safety report to the report file.
 */
void appendSafetyReport(const char *report)
{
    FILE *fp;

    if (report == NULL || report[0] == '\0')
    {
        printf("\nERROR: Empty safety report cannot be saved.\n");
        return;
    }

    fp = fopen(REPORT_FILE, "a");

    if (fp == NULL)
    {
        printf("\nERROR: Could not write safety report.\n");
        printf("Check whether the reports folder exists.\n");
        return;
    }

    if (fprintf(fp, "%s\n", report) < 0)
    {
        printf("\nERROR: Failed while writing safety report.\n");
    }
    else
    {
        printf("\nSafety report saved successfully.\n");
    }

    fclose(fp);
}
