//
// Created by Hasnain Raza on 14/12/2025.
//
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void patientMenu();

void viewPatientDetails() {
    FILE* file = fopen("PatientManagement/patientRecordHolder.txt", "r");
    if (file == NULL) {
        printf("Error: File opening failed\n");
        return;
    }

    char line[1024];
    int patientCount = 0;

    printf("\n");
    printf("+----+---------------------+-----+--------+------------------+\n");
    printf("| ID |        NAME         | AGE | GENDER |     DISEASE      |\n");
    printf("+----+---------------------+-----+--------+------------------+\n");

    while (fgets(line, sizeof(line), file) != NULL) {
        patientCount++;

        line[strcspn(line, "\n")] = '\0';

        if (strlen(line) == 0) {
            continue;  // Skip empty lines
        }


        int id, age;
        char name[100], gender[10], disease[100];
        char pipeChar;


        if (sscanf(line, "%d %99[^|]| %1s %d %99[^\n]",
                   &id, name, gender, &age, disease) == 5) {


            int nameLen = strlen(name);
            if (nameLen > 0 && isspace(name[nameLen-1])) {
                name[nameLen-1] = '\0';
            }

            printf("| %-2d | %-19s | %-3d | %-6s | %-16s |\n",
                   id, name, age, gender, disease);
        }

        else if (sscanf(line, "%d %99[^|]| %9s %d %99[^\n]",
                       &id, name, gender, &age, disease) == 5) {


            int nameLen = strlen(name);
            if (nameLen > 0 && isspace(name[nameLen-1])) {
                name[nameLen-1] = '\0';
            }

            printf("| %-2d | %-19s | %-3d | %-6s | %-16s |\n",
                   id, name, age, gender, disease);
        }
        else {
            printf("| %-2d | %-19s |     |        |                  |\n",
                   patientCount, "Invalid Format");
        }
    }

    printf("+----+---------------------+-----+--------+------------------+\n");
    printf("Total Patients: %d\n\n", patientCount);

    fclose(file);
    patientMenu();
}
