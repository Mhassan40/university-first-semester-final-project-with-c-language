//
// Created by Hasnain Raza on 13/12/2025.
//
#include <stdio.h>

void addPatient();
void viewPatientDetails();
void searchPatient();
void deletePatient();
void mainMenu();

void patientMenu(void) {
    int choice;
    printf(
    "\n"
    "=====================================\n"
    "        PATIENT MANAGEMENT\n"
    "=====================================\n"
    "1. Add Patient\n"
    "2. View All Patients\n"
    "3. Search Patient\n"
    "4. Delete Patient\n"
    "0. Back to Main Menu\n"
    "=====================================\n"
    "Enter your choice: "
    );
    scanf("%d",&choice);
    switch (choice) {
        case 1:
            addPatient();
            break;
        case 2:
            viewPatientDetails();
            break;
        case 3:
            searchPatient();
            break;
        case 4:
            deletePatient();
            break;
        case 0:
        	printf("Returning to main menu...\n");
        	mainMenu();
            break;
    }
    }
