#include <stdio.h>
#include <string.h>

void editBillStatus()
{
    FILE *file, *tempFile;
    char line[200];
    int searchId;
    int found = 0;

    file = fopen("billingSystem/billsRecords.txt", "r");
    if (file == NULL)
    {
        printf("\nNo bills found!\n");
        return;
    }

    tempFile = fopen("temp.txt", "w");
    if (tempFile == NULL)
    {
        fclose(file);
        printf("\nUnable to open temporary file!\n");
        return;
    }

    printf("\nEnter Bill ID to edit status: ");
    scanf("%d", &searchId);

    while (fgets(line, sizeof(line), file) != NULL)
    {
        int id;
        char name[50], status[20];
        float amount;

        if (sscanf(line, "%d %49s %f %19s",
                   &id, name, &amount, status) == 4)
        {
            if (id == searchId)
            {
                printf("\nCurrent Status: %s\n", status);
                printf("Enter New Status : ");
                scanf("%19s", status);
				Format(status);
				
                fprintf(tempFile, "%d %s %.2f %s\n",
                        id, name, amount, status);

                found = 1;
            }
            else
            {
                fputs(line, tempFile);
            }
        }
        else
        {
            fputs(line, tempFile);
        }
    }

    fclose(file);
    fclose(tempFile);

    if (found)
    {
        remove("billingSystem/billsRecords.txt");
        rename("temp.txt", "billingSystem/billsRecords.txt");
        printf("\nBill status updated successfully!\n");
        billingMenu();
    }
    else
    {
        remove("temp.txt");
        printf("\nBill ID not found!\n");
        billingMenu();
    }
}

