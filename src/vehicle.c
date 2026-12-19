
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#include <math.h>

#include "vehicle.h"
#include "storage.h"

/* Maximum number of vehicles supported by the system. */
static Vehicle vehicles[MAX_VEHICLES];
static int vehicleCount = 0;

/* ---------------------------------------------------------
   INPUT VALIDATION FUNCTIONS
   --------------------------------------------------------- */

static int readLine(char *buffer, size_t size)
{
    if (buffer == NULL || size < 2)
        return 0;

    if (fgets(buffer, (int)size, stdin) == NULL)
        return 0;

    size_t len = strlen(buffer);

    if (len > 0 && buffer[len - 1] == '\n')
    {
        buffer[len - 1] = '\0';
    }
    else
    {
        int ch;

        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }

        printf("ERROR: Input is too long.\n");
        return 0;
    }

    len = strlen(buffer);

    if (len > 0 && buffer[len - 1] == '\r')
        buffer[len - 1] = '\0';

    return 1;
}

static int readInteger(const char *prompt, int *value)
{
    char input[128];
    char *end;

    printf("%s", prompt);

    if (!readLine(input, sizeof(input)))
        return 0;

    errno = 0;
    long number = strtol(input, &end, 10);

    if (end == input || errno == ERANGE ||
        number < -2147483647L - 1 || number > 2147483647L)
    {
        printf("ERROR: Please enter a valid integer.\n");
        return 0;
    }

    while (isspace((unsigned char)*end))
        end++;

    if (*end != '\0')
    {
        printf("ERROR: Invalid characters in integer input.\n");
        return 0;
    }

    *value = (int)number;
    return 1;
}

static int readFloat(const char *prompt, float *value)
{
    char input[128];
    char *end;

    printf("%s", prompt);

    if (!readLine(input, sizeof(input)))
        return 0;

    errno = 0;
    float number = strtof(input, &end);

    if (end == input || errno == ERANGE || !isfinite(number))
    {
        printf("ERROR: Please enter a valid finite number.\n");
        return 0;
    }

    while (isspace((unsigned char)*end))
        end++;

    if (*end != '\0')
    {
        printf("ERROR: Invalid characters in numerical input.\n");
        return 0;
    }

    *value = number;
    return 1;
}

static int readText(const char *prompt, char *destination, size_t size)
{
    char input[128];
    size_t start = 0;
    size_t end;

    printf("%s", prompt);

    if (!readLine(input, sizeof(input)))
        return 0;

    while (isspace((unsigned char)input[start]))
        start++;

    end = strlen(input);

    while (end > start && isspace((unsigned char)input[end - 1]))
        end--;

    size_t length = end - start;

    if (length == 0)
    {
        printf("ERROR: This field cannot be empty.\n");
        return 0;
    }

    if (length >= size)
    {
        printf("ERROR: Maximum allowed length is %zu characters.\n",
               size - 1);
        return 0;
    }

    for (size_t i = start; i < end; i++)
    {
        if (input[i] == ',')
        {
            printf("ERROR: Commas are not allowed in this field.\n");
            return 0;
        }
    }

    memcpy(destination, input + start, length);
    destination[length] = '\0';

    return 1;
}

/* ---------------------------------------------------------
   VEHICLE MANAGEMENT HELPER FUNCTIONS
   --------------------------------------------------------- */

static int findVehicle(int id)
{
    for (int i = 0; i < vehicleCount; i++)
    {
        if (vehicles[i].id == id)
            return i;
    }

    return -1;
}

/* ---------------------------------------------------------
   PUBLIC RISK CALCULATION FUNCTION
   GOOGLE TEST ACCESS ENABLED
   --------------------------------------------------------- */

int calculateRiskScore(const Vehicle *v)
{
    if (v == NULL)
        return 0;

    int risk = 0;

    /* Temperature risk assessment. */
    if (v->temperature > 90)
        risk += 30;
    else if (v->temperature > 80)
        risk += 20;
    else if (v->temperature > 70)
        risk += 10;

    /* Vibration risk assessment. */
    if (v->vibration >= 8)
        risk += 25;
    else if (v->vibration >= 6)
        risk += 15;
    else if (v->vibration >= 4)
        risk += 8;

    /* Battery risk assessment. */
    if (v->battery < 20)
        risk += 20;
    else if (v->battery < 40)
        risk += 12;
    else if (v->battery < 60)
        risk += 5;

    /* Smoke detection adds additional risk. */
    if (v->smoke == 1)
        risk += 25;

    return (risk > 100) ? 100 : risk;
}

/* Displays the risk category based on the calculated score. */
static void showRiskLabel(int score)
{
    if (score < 30)
        printf("NORMAL");
    else if (score < 60)
        printf("WARNING");
    else
        printf("CRITICAL");
}

/* ---------------------------------------------------------
   PUBLIC MISSION STATUS FUNCTION
   GOOGLE TEST ACCESS ENABLED
   --------------------------------------------------------- */

const char *getMissionStatus(const Vehicle *v, int score)
{
    if (v == NULL)
        return "NOT READY";

    if (v->smoke == 1 ||
        score >= 60 ||
        v->battery < 20 ||
        v->temperature > 90)
    {
        return "NOT READY";
    }

    if (score >= 30 ||
        v->battery < 40 ||
        v->temperature > 80)
    {
        return "WARNING";
    }

    return "READY";
}

/* ---------------------------------------------------------
   INITIALIZATION
   --------------------------------------------------------- */

void initializeVehicles(void)
{
    vehicleCount = 0;
    loadVehicles(vehicles, &vehicleCount);

    printf("\nVehicle system initialized.\n");
    printf("Registered vehicles loaded: %d\n", vehicleCount);
}

/* ---------------------------------------------------------
   VEHICLE REGISTRATION
   --------------------------------------------------------- */

void registerVehicle(void)
{
    Vehicle v = {0};
    int maxId = 1000;

    if (vehicleCount >= MAX_VEHICLES)
    {
        printf("\nERROR: Fleet capacity reached.\n");
        return;
    }

    printf("\n===== VEHICLE REGISTRATION =====\n");

    if (!readText("Vehicle name: ", v.name, sizeof(v.name)))
        return;

    if (!readText("Vehicle model: ", v.model, sizeof(v.model)))
        return;

    if (!readInteger("Manufacturing year: ", &v.year))
        return;

    if (v.year < 1900 || v.year > 2100)
    {
        printf("ERROR: Manufacturing year must be between 1900 and 2100.\n");
        return;
    }

    for (int i = 0; i < vehicleCount; i++)
    {
        if (vehicles[i].id > maxId)
            maxId = vehicles[i].id;
    }

    if (maxId == 2147483647)
    {
        printf("ERROR: Cannot generate another vehicle ID.\n");
        return;
    }

    v.id = maxId + 1;

    v.battery = 100.0f;
    v.temperature = 25.0f;
    v.vibration = 0.0f;
    v.smoke = 0;
    v.operatingHours = 0.0f;
    v.riskScore = 0;

    vehicles[vehicleCount++] = v;

    saveVehicles(vehicles, vehicleCount);
    logEvent("New vehicle registered.");

    printf("\nVehicle registered successfully.\n");
    printf("Assigned Vehicle ID: %d\n", v.id);
}

/* ---------------------------------------------------------
   DISPLAY REGISTERED VEHICLES
   --------------------------------------------------------- */

void displayVehicles(void)
{
    if (vehicleCount == 0)
    {
        printf("\nNo vehicles registered.\n");
        return;
    }

    printf("\n========== FLEET VEHICLES ==========\n");

    for (int i = 0; i < vehicleCount; i++)
    {
        Vehicle *v = &vehicles[i];

        printf("\nID: %d | Name: %s | Model: %s | Year: %d\n",
               v->id, v->name, v->model, v->year);

        printf("Battery: %.1f%% | Temp: %.1f C | Vibration: %.1f | Smoke: %s\n",
               v->battery,
               v->temperature,
               v->vibration,
               v->smoke ? "YES" : "NO");

        printf("Operating hours: %.1f | Risk: %d/100 (",
               v->operatingHours, v->riskScore);

        showRiskLabel(v->riskScore);
        printf(")\n");
    }
}

/* ---------------------------------------------------------
   UPDATE VEHICLE HEALTH READINGS
   --------------------------------------------------------- */

void updateVehicleHealth(void)
{
    int id;
    int index;

    float battery;
    float temp;
    float vibration;
    float hours;

    int smoke;

    if (vehicleCount == 0)
    {
        printf("\nRegister a vehicle first.\n");
        return;
    }

    printf("\n===== UPDATE VEHICLE HEALTH =====\n");

    if (!readInteger("Enter vehicle ID: ", &id))
        return;

    if (id <= 0)
    {
        printf("ERROR: Vehicle ID must be positive.\n");
        return;
    }

    index = findVehicle(id);

    if (index < 0)
    {
        printf("ERROR: Vehicle not found.\n");
        return;
    }

    if (!readFloat("Battery (0-100): ", &battery))
        return;

    if (battery < 0 || battery > 100)
    {
        printf("ERROR: Battery must be between 0 and 100.\n");
        return;
    }

    if (!readFloat("Temperature (Celsius, >=0): ", &temp))
        return;

    if (temp < 0)
    {
        printf("ERROR: Temperature cannot be negative.\n");
        return;
    }

    if (!readFloat("Vibration (0-10): ", &vibration))
        return;

    if (vibration < 0 || vibration > 10)
    {
        printf("ERROR: Vibration must be between 0 and 10.\n");
        return;
    }

    if (!readInteger("Smoke detected? (1=yes, 0=no): ", &smoke))
        return;

    if (smoke != 0 && smoke != 1)
    {
        printf("ERROR: Smoke value must be either 0 or 1.\n");
        return;
    }

    if (!readFloat("Cumulative operating hours (>=0): ", &hours))
        return;

    if (hours < 0)
    {
        printf("ERROR: Operating hours cannot be negative.\n");
        return;
    }

    vehicles[index].battery = battery;
    vehicles[index].temperature = temp;
    vehicles[index].vibration = vibration;
    vehicles[index].smoke = smoke;
    vehicles[index].operatingHours = hours;

    vehicles[index].riskScore = calculateRiskScore(&vehicles[index]);

    saveVehicles(vehicles, vehicleCount);
    saveHealthHistory(&vehicles[index]);

    logEvent("Vehicle health readings updated and saved.");

    printf("\nHealth readings updated successfully.\n");
    printf("Risk score: %d/100\n", vehicles[index].riskScore);
}

/* ---------------------------------------------------------
   DELETE VEHICLE
   --------------------------------------------------------- */

void deleteVehicle(void)
{
    int id;
    int index;

    if (vehicleCount == 0)
    {
        printf("\nNo vehicles to delete.\n");
        return;
    }

    if (!readInteger("Enter vehicle ID to delete: ", &id))
        return;

    if (id <= 0)
    {
        printf("ERROR: Invalid vehicle ID.\n");
        return;
    }

    index = findVehicle(id);

    if (index < 0)
    {
        printf("ERROR: Vehicle not found.\n");
        return;
    }

    for (int i = index; i < vehicleCount - 1; i++)
    {
        vehicles[i] = vehicles[i + 1];
    }

    vehicleCount--;

    saveVehicles(vehicles, vehicleCount);

    logEvent("Vehicle record deleted. Historical rows are retained in CSV.");

    printf("\nVehicle deleted successfully.\n");
    printf("Its old health-history records are retained for audit.\n");
}

/* ---------------------------------------------------------
   INTELLIGENT RISK ASSESSMENT
   --------------------------------------------------------- */

void displayRiskAssessment(void)
{
    int id;
    int index;

    if (vehicleCount == 0)
    {
        printf("\nNo vehicles registered.\n");
        return;
    }

    if (!readInteger("Enter vehicle ID: ", &id))
        return;

    index = findVehicle(id);

    if (index < 0)
    {
        printf("ERROR: Vehicle not found.\n");
        return;
    }

    vehicles[index].riskScore = calculateRiskScore(&vehicles[index]);

    printf("\n===== RISK ASSESSMENT =====\n");
    printf("Vehicle: %s (ID %d)\n", vehicles[index].name, id);

    printf("Risk score: %d/100 - ", vehicles[index].riskScore);
    showRiskLabel(vehicles[index].riskScore);

    printf("\nPrototype thresholds: 0-29 Normal, 30-59 Warning, 60-100 Critical.\n");

    saveVehicles(vehicles, vehicleCount);
    logEvent("Risk assessment generated.");
}

/* ---------------------------------------------------------
   PREDICTIVE MAINTENANCE
   --------------------------------------------------------- */

void predictiveMaintenance(void)
{
    int id;
    int index;

    HealthReading readings[3];

    if (vehicleCount == 0)
    {
        printf("\nNo vehicles registered.\n");
        return;
    }

    if (!readInteger("Enter vehicle ID: ", &id))
        return;

    index = findVehicle(id);

    if (index < 0)
    {
        printf("ERROR: Vehicle not found.\n");
        return;
    }

    int n = loadRecentHealthHistory(id, readings, 3);

    printf("\n===== PREDICTIVE MAINTENANCE =====\n");
    printf("Vehicle: %s | ID: %d\n", vehicles[index].name, id);

    if (n < 2)
    {
        printf("Not enough history.\n");
        printf("Record at least 2 readings; 3 are recommended.\n");
        return;
    }

    int flags = 0;

    HealthReading first = readings[0];
    HealthReading last = readings[n - 1];

    printf("Readings analysed: %d (oldest to latest)\n", n);

    printf("\nTemperature: %.1f -> %.1f C: ",
           first.temperature, last.temperature);

    if (last.temperature > first.temperature)
    {
        printf("INCREASING\n");
        flags++;
    }
    else
    {
        printf("Stable/decreasing\n");
    }

    printf("Vibration: %.1f -> %.1f: ",
           first.vibration, last.vibration);

    if (last.vibration > first.vibration)
    {
        printf("INCREASING\n");
        flags++;
    }
    else
    {
        printf("Stable/decreasing\n");
    }

    printf("Battery: %.1f -> %.1f%%: ",
           first.battery, last.battery);

    if (last.battery < first.battery)
    {
        printf("DECREASING\n");
        flags++;
    }
    else
    {
        printf("Stable/increasing\n");
    }

    if (last.smoke)
    {
        printf("CRITICAL: Smoke detected in latest reading.\n");
        flags += 2;
    }

    printf("\nRecommendation: ");

    if (last.smoke || flags >= 3)
    {
        printf("HIGH PRIORITY - arrange immediate technical inspection.\n");
    }
    else if (flags > 0)
    {
        printf("ATTENTION - schedule maintenance inspection and monitor trends.\n");
    }
    else
    {
        printf("NORMAL - continue routine monitoring.\n");
    }

    printf("\nNote: This is rule-based trend analysis, not a trained AI prediction.\n");

    logEvent("Predictive maintenance analysis generated.");
}

/* ---------------------------------------------------------
   MISSION READINESS CHECK
   --------------------------------------------------------- */

void missionReadiness(void)
{
    int id;
    int index;
    int score;

    if (vehicleCount == 0)
    {
        printf("\nNo vehicles registered.\n");
        return;
    }

    if (!readInteger("Enter vehicle ID: ", &id))
        return;

    index = findVehicle(id);

    if (index < 0)
    {
        printf("ERROR: Vehicle not found.\n");
        return;
    }

    score = calculateRiskScore(&vehicles[index]);
    vehicles[index].riskScore = score;

    printf("\n===== MISSION READINESS =====\n");

    printf("Vehicle: %s (ID %d)\n", vehicles[index].name, id);
    printf("Risk score: %d/100\n", score);

    const char *status = getMissionStatus(&vehicles[index], score);

    if (strcmp(status, "NOT READY") == 0)
    {
        printf("Status: NOT READY - technical inspection required.\n");
    }
    else if (strcmp(status, "WARNING") == 0)
    {
        printf("Status: READY WITH MAINTENANCE WARNING - inspect before deployment.\n");
    }
    else
    {
        printf("Status: READY (based on this academic simulation's rules).\n");
    }

    saveVehicles(vehicles, vehicleCount);
    logEvent("Mission readiness check performed.");
}

/* ---------------------------------------------------------
   FLEET MANAGEMENT
   --------------------------------------------------------- */

void fleetManagement(void)
{
    int ready = 0;
    int warning = 0;
    int notReady = 0;

    if (vehicleCount == 0)
    {
        printf("\nNo vehicles registered.\n");
        return;
    }

    printf("\n===== FLEET MANAGEMENT =====\n");

    for (int i = 0; i < vehicleCount; i++)
    {
        Vehicle *v = &vehicles[i];

        int score = calculateRiskScore(v);
        const char *status = getMissionStatus(v, score);

        if (strcmp(status, "NOT READY") == 0)
            notReady++;
        else if (strcmp(status, "WARNING") == 0)
            warning++;
        else
            ready++;

        v->riskScore = score;

        printf("ID %d | %-20s | Risk %3d | %s\n",
               v->id, v->name, score, status);
    }

    printf("\nTotal: %d | Ready: %d | Warning: %d | Not ready: %d\n",
           vehicleCount, ready, warning, notReady);

    printf("Ready fleet percentage: %.1f%%\n",
           100.0f * ready / vehicleCount);

    saveVehicles(vehicles, vehicleCount);
    logEvent("Fleet management summary generated.");
}

/* ---------------------------------------------------------
   VIEW EVENT LOGS
   --------------------------------------------------------- */

void viewEventLogs(void)
{
    FILE *fp = fopen("logs/events.log", "r");
    char line[512];

    if (fp == NULL)
    {
        printf("\nNo event logs found yet.\n");
        return;
    }

    printf("\n===== EVENT LOGS =====\n");

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        printf("%s", line);
    }

    if (ferror(fp))
    {
        printf("\nERROR: Problem occurred while reading event logs.\n");
    }

    fclose(fp);
}

/* ---------------------------------------------------------
   SAFETY REPORT GENERATION
   --------------------------------------------------------- */

void generateSafetyReport(void)
{
    int ready = 0;
    int warning = 0;
    int notReady = 0;

    char report[4096];
    size_t used = 0;

    report[0] = '\0';

    int written = snprintf(report, sizeof(report),
        "SMART DEFENCE VEHICLE PROTECTION SYSTEM - SAFETY REPORT\n"
        "=======================================================\n");

    if (written < 0 || (size_t)written >= sizeof(report))
    {
        printf("\nERROR: Could not generate report header.\n");
        return;
    }

    used = (size_t)written;

    for (int i = 0; i < vehicleCount; i++)
    {
        Vehicle *v = &vehicles[i];

        int score = calculateRiskScore(v);
        const char *status = getMissionStatus(v, score);

        if (strcmp(status, "NOT READY") == 0)
            notReady++;
        else if (strcmp(status, "WARNING") == 0)
            warning++;
        else
            ready++;

        v->riskScore = score;

        if (used >= sizeof(report))
        {
            printf("\nERROR: Report buffer is full.\n");
            return;
        }

        written = snprintf(report + used, sizeof(report) - used,
            "\nID: %d | Name: %s | Model: %s\n"
            "Risk: %d/100 | Battery: %.1f%% | Temperature: %.1f C | "
            "Vibration: %.1f | Smoke: %s\n"
            "Mission status: %s\n",
            v->id,
            v->name,
            v->model,
            score,
            v->battery,
            v->temperature,
            v->vibration,
            v->smoke ? "YES" : "NO",
            status);

        if (written < 0 || (size_t)written >= sizeof(report) - used)
        {
            printf("\nERROR: Safety report exceeded its maximum size.\n");
            return;
        }

        used += (size_t)written;
    }

    written = snprintf(report + used, sizeof(report) - used,
        "\nFleet total: %d | Ready: %d | Warning: %d | Not ready: %d\n"
        "This report is generated from user-entered/simulated readings.\n"
        "Risk/readiness thresholds are prototype rules, not military standards.\n",
        vehicleCount, ready, warning, notReady);

    if (written < 0 || (size_t)written >= sizeof(report) - used)
    {
        printf("\nERROR: Could not complete safety report.\n");
        return;
    }

    printf("\n%s\n", report);

    appendSafetyReport(report);
    logEvent("Safety report generated and appended to reports/safety_report.txt.");

    printf("Report appended to reports/safety_report.txt\n");
}

/* ---------------------------------------------------------
   CLEAR HEALTH HISTORY
   --------------------------------------------------------- */

void clearHealthHistory(void)
{
    char confirmation[16];

    printf("\nDelete ALL historical health readings?\n");
    printf("Vehicle registrations will remain. (y/n): ");

    if (!readLine(confirmation, sizeof(confirmation)))
    {
        printf("ERROR: Invalid confirmation input.\n");
        return;
    }

    if (strlen(confirmation) != 1 ||
        (confirmation[0] != 'y' && confirmation[0] != 'Y'))
    {
        printf("Operation cancelled.\n");
        return;
    }

    FILE *fp = fopen("data/health_history.csv", "w");

    if (fp == NULL)
    {
        printf("ERROR: Could not clear health history.\n");
        return;
    }

    if (fprintf(fp,
        "DateTime,VehicleID,Name,Battery,Temperature,Vibration,"
        "Smoke,OperatingHours,RiskScore\n") < 0)
    {
        printf("ERROR: Could not write health history header.\n");
        fclose(fp);
        return;
    }

    if (fclose(fp) != 0)
    {
        printf("ERROR: Could not properly close health history file.\n");
        return;
    }

    logEvent("All health history cleared by user.");

    printf("\nHealth history cleared successfully.\n");
    printf("Vehicle registrations are unchanged.\n");
}
