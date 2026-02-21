#include <stdio.h>

void addNewDoctor();
void viewDoctors();
void searchDoctor();
void mainMenu();
void deleteDoctor();
void doctorMenu()
{
	int choice;
	printf("\n========================================\n");
    printf("    DOCTOR MANAGEMENT SYSTEM\n");
    printf("========================================\n");
    printf("\n1. Add New Doctor\n");
    printf("2. View All Doctors\n");
    printf("3. Search Doctor\n");
    printf("4. Delete Doctor Record\n");
    printf("0. Return to Main Menu\n");
    printf("\n========================================\n");
    printf("Enter your choice:");
    scanf("%d",&choice);
    
    switch(choice)
    {
    	case 1:
    		addNewDoctor();
    		break;
    	case 2:
    		viewDoctors();
    		break;
    	case 3:
    		searchDoctor();
    		break;
    	case 4:
    		deleteDoctor();
    		break;
    	case 0: 
    		printf("Returning to main menu...\n");
    		mainMenu() ;
    		break;
    	default:
    		break;
	}
}
