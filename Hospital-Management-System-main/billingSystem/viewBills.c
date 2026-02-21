#include <stdio.h>

#include <stdio.h>

void viewBills()
{
    FILE *fp;
    int billId;
    char patientName[50];
    float totalAmount;
    char status[15];
    int found = 0;

    fp = fopen("billingSystem/billsRecords.txt", "r");
    if (fp == NULL)
    {
        printf("\nNo patient records found!\n");
        return;
    }

    printf("\n==============================================\n");
    printf("ID\tPatient Name\tAmount\t\tStatus\n");
    printf("==============================================\n");

    while (fscanf(fp, "%d %s %f %s",
                  &billId,
                  patientName,
                  &totalAmount,
                  status) != EOF)
    {
        printf("%d\t%-12s\t%.2f\t\t%s\n",
               billId,
               patientName,
               totalAmount,
               status);
        found = 1;
    }
	
    fclose(fp);
	billingMenu();
	
    if (!found)
    {
        printf("No patients available.\n");
        billingMenu();
    }
}

