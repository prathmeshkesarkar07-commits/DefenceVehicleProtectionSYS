#include <stdio.h>
#include "vehicle.h"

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

int main(void)
{
    int choice;
    initializeVehicles();

    do {
        showMenu();
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            int ch;
            printf("Invalid input. Enter a menu number.\n");
            while ((ch = getchar()) != '\n' && ch != EOF) { }
            continue;
        }

        switch (choice) {
            case 1: registerVehicle(); break;
            case 2: displayVehicles(); break;
            case 3: updateVehicleHealth(); break;
            case 4: displayRiskAssessment(); break;
            case 5: predictiveMaintenance(); break;
            case 6: missionReadiness(); break;
            case 7: fleetManagement(); break;
            case 8: viewEventLogs(); break;
            case 9: generateSafetyReport(); break;
            case 10: deleteVehicle(); break;
            case 11: clearHealthHistory(); break;
            case 0: printf("\nSystem closed. Thank you.\n"); break;
            default: printf("\nInvalid choice. Select 0-11.\n");
        }
    } while (choice != 0);

    return 0;
}
