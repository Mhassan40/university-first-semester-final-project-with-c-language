//
// Created by Hasnain Raza on 14/12/2025.
//
#include <stdio.h>
#include <string.h>
#include <ctype.h>


void viewDoctors()
{
    FILE* file = fopen("DoctorManagementSystem/DoctorRecords.txt", "r");
    if (file == NULL)
    {
        printf("Error: File opening failed!\n");
        return;
    }

    char line[1024];
    int doctorCount = 0;

   
    printf("\n");
    printf("+----+----------------------+-----+--------+--------------+----------------------+----------------------+------------------------+-----+-----------+\n");
    printf("| ID |        NAME          | AGE | GENDER |    PHONE     |        EMAIL         |    QUALIFICATION    |     SPECIALIZATION    | EXP |  STATUS   |\n");
    printf("+----+----------------------+-----+--------+--------------+----------------------+----------------------+------------------------+-----+-----------+\n");

    while (fgets(line, sizeof(line), file) != NULL)
    {
        line[strcspn(line, "\n")] = '\0';   // remove newline

        if (strlen(line) == 0)
            continue;

        int id, age, experience;
        char gender;
        char name[50], phone[20], email[50];
        char qualification[50], specialization[50], status[15];

        int fields = sscanf(
            line,
            "%d|%49[^|]|%d|%c|%19[^|]|%49[^|]|%49[^|]|%49[^|]|%d|%14[^|\n]",
            &id,
            name,
            &age,
            &gender,
            phone,
            email,
            qualification,
            specialization,
            &experience,
            status
        );

        if (fields == 10)
        {
            doctorCount++;

            printf("| %-2d | %-20.20s | %-3d | %-6c | %-12s | %-20.20s | %-20.20s | %-22.22s | %-3d | %-9s |\n",
                   id,
                   name,
                   age,
                   toupper(gender),
                   phone,
                   email,
                   qualification,
                   specialization,
                   experience,
                   status);
        }
        else
        {
            doctorCount++;
            printf("| %-2d | %-20s |     |        |              |                      |                      |                        |     |           |\n",
                   doctorCount, "Invalid Format");
        }
    }

    
    printf("+----+----------------------+-----+--------+--------------+----------------------+----------------------+------------------------+-----+-----------+\n");
    printf("Total Doctors: %d\n\n", doctorCount);

    fclose(file);
    doctorMenu();
}

