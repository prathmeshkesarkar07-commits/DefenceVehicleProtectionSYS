
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "vehicle.h"

/*
 * Clears all remaining characters from the input buffer.
 * This prevents invalid input from affecting the next input.
 */
static void clearInputBuffer(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        /* Discard unwanted characters. */
    }
}

/*
 * Reads and validates the menu choice.
 * Accepts only a complete integer input.
 */
static int getMenuChoice(int *choice)
{
    char input[100];
    char extra;

    if (fgets(input, sizeof(input), stdin) == NULL)
    {
        return 0;
    }

    /*
     * %c checks whether extra non-whitespace characters
     * are present after the integer.
     */
    if (sscanf(input, " %d %c", choice, &extra) != 1)
    {
        return 0;
    }

    return 1;
}

/*
 * Displays the main menu of the
 * Smart Defence Vehicle Protection System.
 */
static void showMenu(void)
{
    printf("\n==================================================\n");
    printf("     SMART DEFENCE VEHICLE PROTECTION SYSTEM\n");
    printf("==================================================\n");

    printf("1.  Register Vehicle\n");
    printf("2.  View Registered Vehicles\n");
    printf("3.  Update Vehicle Health Readings\n");
    printf("4.  Intelligent Risk Assessment\n");
    printf("5.  Predictive Maintenance\n");
    printf("6.  Mission Readiness Check\n");
    printf("7.  Fleet Management\n");
    printf("8.  View Event Logs\n");
    printf("9.  Generate Safety Report\n");
    printf("10. Delete Vehicle\n");
    printf("11. Clear Health History\n");
    printf("0.  Exit\n");

    printf("==================================================\n");
}

/*
 * Main function:
 * Initializes the vehicle system and handles
 * user menu selections until the user exits.
 */
int main(void)
{
    int choice = -1;

    /* Load or initialize vehicle records. */
    initializeVehicles();

    do
    {
        showMenu();

        printf("Enter your choice (0-11): ");

        /* Validate menu input before processing it. */
        if (!getMenuChoice(&choice))
        {
            printf("\nERROR: Invalid input!\n");
            printf("Please enter a valid whole number from 0 to 11.\n");

            continue;
        }

        /* Process the selected menu operation. */
        switch (choice)
        {
            case 1:
                registerVehicle();
                break;

            case 2:
                displayVehicles();
                break;

            case 3:
                updateVehicleHealth();
                break;

            case 4:
                displayRiskAssessment();
                break;

            case 5:
                predictiveMaintenance();
                break;

            case 6:
                missionReadiness();
                break;

            case 7:
                fleetManagement();
                break;

            case 8:
                viewEventLogs();
                break;

            case 9:
                generateSafetyReport();
                break;

            case 10:
                deleteVehicle();
                break;

            case 11:
                clearHealthHistory();
                break;

            case 0:
                printf("\nSystem closed. Thank you.\n");
                break;

            default:
                printf("\nERROR: Invalid menu choice!\n");
                printf("Please select a number between 0 and 11.\n");
                break;
        }

    } while (choice != 0);

    return 0;
}
