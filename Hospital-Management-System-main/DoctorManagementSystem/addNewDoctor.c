#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

int NumberValidationChecker();
void  Format();
bool doctarageChecker();
bool emailChecker();
int getNextIdForDoctor();
void doctorMenu();

struct Doctor{
	char name[60];
	char gender;
	char specialization[50];
	char qualification[50];
	char phone[15];
	char email[30];
	int age;
	int id;
	char status[20];
	int experience;
};

int NumberValidationChecker(char p[])
{
	int n = strlen(p);
	
	if(n < 11 || n > 13)
		return 0;
	
	int i ; 
	for(i = 0 ; i < n ; i++)
	{
		if(isdigit(p[i]) == 0)
		{
			return 0;
		}
	}
	if(p[0] != '0' )
	{
		if(p[0] != '9' && p[1] != '2')
		{
				return 0;
		}
	}
	return 1;
}

void  Format(char s[])
{
	int i ;
	int n = strlen(s);
	
	for(i = 0 ; i < n ; i++)
	{
		s[i] = toupper(s[i]);	
	}
}

bool doctarageChecker(int* age) {
    if (*age >= 25 && *age <= 70) {
        return true;
    }else {
        return false;
    }
}

bool emailChecker(char email[])
{
	int i,n; 
		bool isChecker1 = false;
		bool isChecker2 = false;
	for(i = 0 , n = strlen(email) ; i < n ; i++)
	{
	
		if(email[i] == '@')
		{
			isChecker1 = true;
		}
		
		if(email[i] == '.')
		{
			isChecker2 = true;
		}
	}
	
	if(isChecker1 == 1 && isChecker2 == 1)
	{
		return true;
	}
	
	return false;
}
int getNextIdForDoctor()
{
	FILE* file = fopen("DoctorManagementSystem/DoctorRecords.txt" , "r");	
	
	if(file == NULL)
	{
		printf("Error:File Opening Error:");
		return 1;
	}
	char line[1024];
	int id;
	int ids[1000] = {0};
	int maxID = 0 ; 
	
	while (fgets(line,sizeof(line),file))
	{
		if (sscanf(line, "%d" , &id) == 1)
		{
			if(id > 0 && id < 1000)
			{
				ids[id] = 1 ; 
				if(id > maxID)
				{
					maxID = id; 
				}
			}
		}
	}
	
	fclose(file);
	
	int i; 
	for(i = 1 ; i <= maxID + 1 ; i++)
	{
		if(ids[i] == 0)
		{
			return i;
		}
	}
	
	return maxID + 1;
}
void addNewDoctor()
{
	struct Doctor d;
	FILE* file ; 
	
	char choice ; 
	
	d.id = getNextIdForDoctor();
	printf("\n=== ADD NEW DOCTOR ===\n");
	printf("DOCTOR ID will be auto-generated: %d\n", d.id);

	printf("Enter Name of Doctor: ");
	scanf(" %[^\n]", d.name);

	printf("Enter Age of Doctor: ");
	scanf("%d", &d.age);

	if (doctarageChecker(&d.age) == 0) {
        printf("Error: Age");
        return;
    }
    
	printf("Enter Gender of Doctor (M/F/O): ");
	scanf(" %c", &d.gender);
	
	if (genderChecker(&d.gender) == 0) {
        printf("Error: Gender");
        return;
    }
	
	printf("Enter Experience (Years): ");
	scanf("%d", &d.experience);
	
	if(d.experience > d.age)
	{
		printf("Error: Age is Less than Experience.");
		return;
	}
	else if(d.experience <= 0)
	{
		printf("Error: Experience must be greater than Zero.");
		return;
	}
	
	printf("Enter Qualification: ");
    scanf(" %[^\n]", d.qualification);
    
	printf("Enter Specialization: ");
	scanf(" %[^\n]", d.specialization);
	
	printf("Enter Email of Doctor: ");
	scanf(" %[^\n]", d.email);
	
	if(emailChecker(d.email) == 0)
	{
		printf("Error: Email invalid");
		return;
	}
	
	printf("Enter Phone Number:");
	scanf(" %[^\n]", d.phone);
	
	if(!NumberValidationChecker(d.phone))
	{
		printf("Error:Phone Number is incorrect.");	
		return;
	}
	
	printf("Enter Doctor Status: ");
	scanf(" %[^\n]", d.status);
	
	Format(d.status);
	
	if(strcmp(d.status,"ACTIVE") != 0 && strcmp(d.status,"INACTIVE") != 0 )
	{
		printf("Error: Status must be ACTIVE or INACTIVE\n");
		return;	
	}	
	
	file = fopen("DoctorManagementSystem/DoctorRecords.txt" , "a");
	
	if(file == NULL)
	{
		printf("Error:File path is incorrect.");
	}
	
	fprintf(file, "%d|%s|%d|%c|%s|%s|%s|%s|%d|%s\n",
        d.id, d.name, d.age, toupper(d.gender),
        d.phone, d.email, d.qualification,
        d.specialization,d.experience, d.status);
	
	fclose(file);
	
	printf("Doctor Added Succesfully:\n");
	
	printf("Do You want add another Doctor[n/y]:\n");
    scanf(" %c" ,&choice);

    if (ContinueChecker(&choice) == 1) {
        addNewDoctor();
    }
    else {
        doctorMenu();
    }
}
