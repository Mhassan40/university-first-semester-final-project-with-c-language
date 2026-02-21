#include <stdio.h>

int generateAppointmentId()
{
    FILE *file;
    int id, lastId = 0;
    char patient[50], doctor[50], date[20], status[20];

    file = fopen("appointmentRecords.txt", "r");
    if (file != NULL)
    {
        while (fscanf(file, "%d %s %s %s %s",
                      &id, patient, doctor, date, status) != EOF)
        {
            lastId = id;
        }
        fclose(file);
    }
    return lastId + 1;
}

void createAppointment()
{
    FILE *file;
    int id;
    char patient[50], doctor[50], date[20], status[20] = "SCHEDULED";

    file = fopen("appointmentRecords.txt", "a");
    if (file == NULL)
    {
        printf("\nError opening appointment file!\n");
        return;
    }

    id = generateAppointmentId();

    printf("\n===== CREATE APPOINTMENT =====\n");
    printf("Appointment ID: %d\n", id);

    printf("Enter Patient Name: ");
    scanf(" %[^\n]", patient);

    printf("Enter Doctor Name: ");
    scanf(" %[^\n]", doctor);

    printf("Enter Appointment Date (DD-MM-YYYY): ");
    scanf("%s", date);

    fprintf(file, "%d %s %s %s %s\n",
            id, patient, doctor, date, status);

    fclose(file);

    printf("\nAppointment created successfully!\n");
    appointmentMenu();
}

