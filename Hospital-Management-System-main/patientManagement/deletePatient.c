//
// Created by Hasnain Raza on 17/12/2025.
//

#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>

bool ContinueChecker();
void patientMenu();

bool ContinueChecker(char *c) {
    if (toupper(*c) == 'Y') {
        return true;
    } else {
        return false;
    }
}

void deletePatient() {

    FILE* file = fopen("PatientManagement/patientRecordHolder.txt", "r");

    if (file == NULL) {
        printf("Error: Cannot open patient records file\n");
        return;
    }

    int deletePatientID;
    char choice;
    char tempFileName[] = "temp_patient_records.txt";

    printf("Enter Patient ID: ");
    scanf("%d", &deletePatientID);
    getchar();

    printf("Are you sure you want to delete patient with ID %d? [n/y]: ", deletePatientID);
    scanf("%c", &choice);

    if (!ContinueChecker(&choice)) {
        fclose(file);
        main();
        return;
    }


    FILE* tempFile = fopen(tempFileName, "w");
    if (tempFile == NULL) {
        printf("Error: Cannot create temporary file\n");
        fclose(file);
        return;
    }

    char line[256];
    int patientID;
    int patientFound = 0;


    while (fgets(line, sizeof(line), file)) {

        if (sscanf(line, "%d", &patientID) == 1) {

            if (patientID == deletePatientID) {
                patientFound = 1;
                continue;
            }
        }


        fprintf(tempFile, "%s", line);
    }

    fclose(file);
    fclose(tempFile);

    if (patientFound) {

        remove("PatientManagement/patientRecordHolder.txt");


        if (rename(tempFileName, "PatientManagement/patientRecordHolder.txt") != 0) {
            printf("Error: Failed to update patient records\n");
            remove(tempFileName);
        } else {
            printf("Patient with ID %d has been successfully deleted.\n", deletePatientID);
            patientMenu();
        }
    } else {
        printf("Patient with ID %d not found.\n", deletePatientID);
        remove(tempFileName);
    }
}
