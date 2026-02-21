//
// Created by Hasnain Raza on 13/12/2025.
//
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

bool genderChecker();
bool ageChecker();
int getNextId();
void patientMenu();

struct Patient {
    int id;
    char name[50];
    char gender;
    int age;
    char disease[200];
};

bool genderChecker(char* g) {
    if (toupper(*g) == 'F' || toupper(*g) =='M' || toupper(*g) == 'O') {
        return true;
    }else {
        return false;
    }
}

bool ageChecker(int* age) {
    if (*age >= 1 && *age < 120) {
        return true;
    }else {
        return false;
    }
}

int getNextId() {
    FILE* file = fopen("PatientManagement/patientRecordHolder.txt", "r");

    if (file == NULL) {
        return 1;
    }

    char line[256];
    int id;
    int maxID = 0;
    int ids[1000] = {0};


    while (fgets(line, sizeof(line), file)) {
        if (sscanf(line, "%d", &id) == 1) {
            if (id > 0 && id < 1000) {
                ids[id] = 1;
                if (id > maxID) {
                    maxID = id;
                }
            }
        }
    }

    fclose(file);

	int i;
    for (i = 1; i <= maxID + 1; i++) {
        if (ids[i] == 0) {
            return i;
        }
    }

    return maxID + 1;
}


void addPatient() {
    struct Patient p;
    FILE *file;

    char choice; //TO add new patient

    p.id = getNextId();
	
    printf("\n=== ADD NEW PATIENT ===\n");
    printf("Patient ID will be auto-generated: %d\n", p.id);

    printf("Enter patient name: ");
    scanf(" %[^\n]", p.name);

    printf("Enter gender (F/M/O): ");
    scanf(" %c", &p.gender);

    if (genderChecker(&p.gender) == 0) {
        printf("Error: Gender");
        return;
    }

    printf("Enter age of patient: ");
    scanf("%d", &p.age);

    if (ageChecker(&p.age) == 0) {
        printf("Error: Age");
        return;
    }

    printf("Enter disease of patient: ");
    getchar();
    fgets(p.disease, sizeof(p.disease), stdin);
    p.disease[strcspn(p.disease, "\n")] = 0;


    file = fopen("PatientManagement/patientRecordHolder.txt", "a");

    if (file == NULL) {
        printf("Error creating/opening file!\n");
        return;
    }

    fprintf(file, "%d %s| %c %d %s\n",
            p.id, p.name, toupper(p.gender), p.age, p.disease);

    fclose(file);
    printf("Patient added successfully:\n");

    printf("Do You want add another Patient[n/y]:\n");
    scanf("%c" ,&choice);

    if (ContinueChecker(&choice) == 1) {
        addPatient();
    }
    else {
        patientMenu();
    }

}
