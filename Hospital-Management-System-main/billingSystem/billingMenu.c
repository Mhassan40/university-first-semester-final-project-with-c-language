#include <stdio.h>

void createBill();
void viewBills();
void editBillStatus();
void mainMenu();

void billingMenu()
{
    int choice;
    
        printf("\n==============================\n");
        printf("   HOSPITAL BILLING SYSTEM    \n");
        printf("==============================\n");
        printf("1. Create Bill\n");
        printf("2. View Bills\n");
        printf("3. Edit Bill Status\n");
        printf("0. Back to Main Menu\n");
        printf("------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                 createBill();
                break;

            case 2:
                 viewBills();
                break;

            case 3:
                 editBillStatus();
                break;

            case 0:
            	printf("Returning to main menu...\n");
                mainMenu();
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

}

