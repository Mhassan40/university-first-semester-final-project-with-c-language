#include <stdio.h>
#include <string.h>

void editAppointmentStatus()
{
    FILE *file, *temp;
    char line[200];
    int searchId, found = 0;

    file = fopen("appointmentRecords.txt", "r");
    temp = fopen("temp.txt", "w");

    if (file == NULL || temp == NULL)
    {
        printf("\nError opening appointment files!\n");
        return;
    }

    printf("\nEnter Appointment ID to update status: ");
    scanf("%d", &searchId);

    while (fgets(line, sizeof(line), file))
    {
        int id;
        char patient[50], doctor[50], date[20], status[20];

        if (sscanf(line, "%d %49s %49s %19s %19s",
                   &id, patient, doctor, date, status) == 5)
        {
            if (id == searchId)
            {
                printf("Current Status: %s\n", status);
                printf("Enter New Status (Scheduled/Completed/Cancelled): ");
                scanf("%19s", status);
				Format(status);
				
				if(strcmp(status,"Scheduled") != 0 && strcmp(status,"COMPLETED") != 0  && strcmp(status,"CANCELLED") != 0 )
				{
					printf("Error: Invalid Status.\n");
					return;	
				}
				
                fprintf(temp, "%d %s %s %s %s\n",
                        id, patient, doctor, date, status);

                found = 1;
            }
            else
            {
                fputs(line, temp);
            }
        }
    }

    fclose(file);
    fclose(temp);

    if (found)
    {
        remove("appointmentRecords.txt");
        rename("temp.txt",
               "appointmentRecords.txt");
        printf("\nAppointment status updated successfully!\n");
        appointmentMenu();
    }
    else
    {
        remove("temp.txt");
        printf("\nAppointment ID not found!\n");
        appointmentMenu();
    }
}

