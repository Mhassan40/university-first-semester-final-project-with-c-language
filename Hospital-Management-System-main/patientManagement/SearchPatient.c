//
// Created by Hasnain Raza on 16/12/2025.
//

#include <stdio.h>
#include <string.h>


void patientMenu();

void searchPatient()
{
    FILE* file = fopen("PatientManagement/patientRecordHolder.txt", "r");

    if (file == NULL)
    {
        printf("Error: Cannot open patient records file\n");
        return;
    }

    int searchID;
    printf("Enter Patient ID: ");
    scanf("%d", &searchID);

    
    while (getchar() != '\n');

    char line[1024];
    int found = 0;

    int id, age;
    char name[50], disease[50];
    char gender;

    while (fgets(line, sizeof(line), file))
    {
        line[strcspn(line, "\n")] = '\0';

        if (sscanf(line,
                   "%d %49[^|]| %c %d %49[^\n]",
                   &id, name, &gender, &age, disease) == 5)
        {
            if (id == searchID)
            {
                found = 1;

                printf("\n======= PATIENT FOUND =======\n");
                printf("ID      : %d\n", id);
                printf("Name    : %s\n", name);
                printf("Gender  : %c\n", gender);
                printf("Age     : %d\n", age);
                printf("Disease : %s\n", disease);
                printf("============================\n");
				patientMenu();
                break;
            }
        }
    }

    if (!found)
    {
        printf("\n[ERROR] Patient with ID %d not found.\n", searchID);
        patientMenu();
    }

    fclose(file);
}
