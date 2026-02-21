#include <stdio.h>

void appointmentMenu()
{
    int choice;
        printf("\n==============================\n");
        printf("     APPOINTMENT SYSTEM       \n");
        printf("==============================\n");
        printf("1. Create Appointment\n");
        printf("2. View Appointments\n");
        printf("3. Edit Appointment Status\n");
        printf("0. Back to main menu\n");
        printf("------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                createAppointment();
                break;

            case 2:
                viewAppointments();
                break;

            case 3:
                editAppointmentStatus();
                break;

            case 0:
                printf("Returning to main menu...\n");
                mainMenu();
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }
}

