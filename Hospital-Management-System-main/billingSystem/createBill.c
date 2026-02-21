#include <stdio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Bill
{
    int billId;
    char patientName[50];
    float totalAmount;
    char status[15];
};

int generateBillId()
{
    FILE *fp;
    struct Bill b;
    int lastId = 0;

    fp = fopen("billingSystem/billsRecords.txt", "r");
    if (fp != NULL)
    {
        while (fscanf(fp, "%d %s %f %s",
                      &b.billId,
                      b.patientName,
                      &b.totalAmount,
                      b.status) != EOF)
        {
            lastId = b.billId;
        }
        fclose(fp);
    }

    return lastId + 1;
}

void createBill()
{
    FILE *fp;
    struct Bill b;

    fp = fopen("billingSystem/billsRecords.txt", "a");
    if (fp == NULL)
    {
        printf("Error opening file!\n");
        return;
    }

    b.billId = generateBillId();

    printf("\n===== CREATE NEW BILL =====\n");
    printf("Bill ID: %d\n", b.billId);

    printf("Enter Patient Name: ");
    scanf(" %[^\n]", b.patientName);

    printf("Enter Total Amount: ");
    scanf("%f", &b.totalAmount);

    printf("Enter status of Bill: ");
    scanf(" %[^\n]",&b.status);
	Format(b.status);
	
	if(strcmp(b.status,"PAID") != 0 && strcmp(b.status,"UNPAID") != 0)
	{
		printf("Error: Invalid status.");
		return;
	}
    fprintf(fp, "%d %s %.2f %s\n",
            b.billId,
            b.patientName,
            b.totalAmount,
            b.status);

    fclose(fp);

    printf("\nBill Created Successfully!\n");
    billingMenu();
}


