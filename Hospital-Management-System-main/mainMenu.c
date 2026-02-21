#include <stdio.h>

void patientMenu();
void doctorMenu();
void aboutUs();
void billingMenu();


void mainMenu()
{
	int choice;

        printf("\n"
               "=====================================\n");
        printf("     HOSPITAL MANAGEMENT SYSTEM\n");
        printf("=====================================\n");
        printf("1. Patient Management\n");
        printf("2. Doctor Management\n");
        printf("3. Appointment Management\n");
        printf("4. Billing System\n");
        printf("5. About Us\n");
        printf("6. Exit\n");
        printf("=====================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
            	patientMenu();
                break;
            case 2:
            	doctorMenu();
                break;
            case 3:
            	appointmentMenu();
            	break;
            case 4:
            	billingMenu();
            	break;
            case 5:
            	aboutUs();
            	break;
            case 6:
                printf("Exiting system...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

}
