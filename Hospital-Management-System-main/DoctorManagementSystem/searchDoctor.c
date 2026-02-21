#include <stdio.h>
#include <string.h>

void doctorMenu();

void searchDoctor()
{
    FILE* file = fopen("DoctorManagementSystem/DoctorRecords.txt", "r");

    if (file == NULL)
    {
        printf("Error: File path is incorrect\n");
        return;
    }

    int searchID;
    printf("Enter Doctor ID: ");
    scanf("%d", &searchID);

    
    while (getchar() != '\n');

    char line[1024];
    int found = 0;

    
    int id, age, experience;
    char name[50], phone[20], email[50];
    char qualification[50], specialization[50], status[20];
    char gender;

    while (fgets(line, sizeof(line), file))
    {
        line[strcspn(line, "\n")] = '\0';

        if (sscanf(line,
                   "%d|%49[^|]|%d|%c|%19[^|]|%49[^|]|%49[^|]|%49[^|]|%d|%19[^\n]",
                   &id, name, &age, &gender,
                   phone, email, qualification,
                   specialization, &experience, status) == 10)
        {
            if (id == searchID)
            {
                found = 1;

                printf("\n========= DOCTOR FOUND =========\n");
                printf("ID            : %d\n", id);
                printf("Name          : %s\n", name);
                printf("Age           : %d\n", age);
                printf("Gender        : %c\n", gender);
                printf("Phone         : %s\n", phone);
                printf("Email         : %s\n", email);
                printf("Qualification : %s\n", qualification);
                printf("Specialization: %s\n", specialization);
                printf("Experience    : %d Years\n", experience);
                printf("Status        : %s\n", status);
                printf("================================\n");
				doctorMenu();
                break;
            }
        }
    }

    if (!found)
    {
        printf("\n[ERROR] Doctor with ID %d not found.\n", searchID);
        doctorMenu();
    }

    fclose(file);
}

