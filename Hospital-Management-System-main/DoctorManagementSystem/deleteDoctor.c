//
// Created by Hasnain Raza on 17/12/2025.
//

#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>

bool ContinueChecker();
void doctorMenu();


void deleteDoctor() {

    FILE* file = fopen("DoctorManagementSystem/DoctorRecords.txt", "r");

    if (file == NULL) {
        printf("Error: Cannot open doctor records file\n");
        return;
    }

    int deleteDoctorID;
    char choice;
    char tempFileName[] = "temp_doctor_records.txt";

    printf("Enter Doctor ID: ");
    scanf("%d", &deleteDoctorID);
    getchar(); 

    printf("Are you sure you want to delete doctor with ID %d? [n/y]: ", deleteDoctorID);
    scanf("%c", &choice);

    if (!ContinueChecker(&choice)) {
        fclose(file);
        doctorMenu();
        return;
    }

    FILE* tempFile = fopen(tempFileName, "w");
    if (tempFile == NULL) {
        printf("Error: Cannot create temporary file\n");
        fclose(file);
        return;
    }

    char line[1024];
    int doctorID;
    int doctorFound = 0;

    while (fgets(line, sizeof(line), file)) {

        
        if (sscanf(line, "%d", &doctorID) == 1) {

            if (doctorID == deleteDoctorID) {
                doctorFound = 1;
                continue;   
            }
        }

        
        fprintf(tempFile, "%s", line);
    }

    fclose(file);
    fclose(tempFile);

    if (doctorFound) {

        remove("DoctorManagementSystem/DoctorRecords.txt");

        if (rename(tempFileName, "DoctorManagementSystem/DoctorRecords.txt") != 0) {
            printf("Error: Failed to update doctor records\n");
            remove(tempFileName);
        } else {
            printf("Doctor with ID %d has been successfully deleted.\n", deleteDoctorID);
            doctorMenu();
        }

    } else {
        printf("Doctor with ID %d not found.\n", deleteDoctorID);
        remove(tempFileName);
    }
}

