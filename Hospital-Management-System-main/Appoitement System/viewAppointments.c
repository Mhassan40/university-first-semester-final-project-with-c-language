#include <string.h>
#include <stdio.h>

void viewAppointments()
{
    FILE *file;
    char line[200];
    int count = 0;

    file = fopen("appointmentRecords.txt", "r");
    if (file == NULL)
    {
        printf("\nNo appointment records found!\n");
        return;
        billingMenu();
    }

    printf("\n");
    printf("+----+---------------------+---------------------+------------+------------+\n");
    printf("| ID |     PATIENT NAME    |     DOCTOR NAME     |    DATE    |   STATUS   |\n");
    printf("+----+---------------------+---------------------+------------+------------+\n");

    while (fgets(line, sizeof(line), file))
    {
        int id;
        char patient[50], doctor[50], date[20], status[20];

        if (sscanf(line, "%d %49s %49s %19s %19s",
                   &id, patient, doctor, date, status) == 5)
        {
            printf("| %-2d | %-19s | %-19s | %-10s | %-10s |\n",
                   id, patient, doctor, date, status);
            count++;
        }
    }

    printf("+----+---------------------+---------------------+------------+------------+\n");
    printf("Total Appointments: %d\n\n", count);

    fclose(file);
    appointmentMenu();
}

