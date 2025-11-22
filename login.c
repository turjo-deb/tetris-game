#include <stdio.h>
#include <string.h>
#include "login.h"

char currentUser[50];
// define the global variable
User name;
User pass;

int login()
{
    char u[50],p[50];

    FILE *fp = fopen("users.txt", "r");

    if (!fp)
    {
        printf("No users registered yet.\n");
        return 0;
    }
    printf("Enter username: ");
    scanf("%s",name.text);
    printf("Enter password: ");
    scanf("%s",pass.text);

    while (fscanf(fp,"%s %s",u,p)!=EOF)
    {
        if (strcmp(name.text,u)==0 && strcmp(pass.text,p)==0)
        {
            strcpy(currentUser,name.text);
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

void reguser()
{
    FILE *fp = fopen("users.txt", "a");
    if (!fp) return;

    char *username=malloc(50);
    char *password=malloc(50);

    printf("Choose a username: ");
    scanf("%s",username);
    printf("Choose a password: ");
    scanf("%s",password);

    fprintf(fp,"%s %s\n",username, password);
    fclose(fp);

    free(username);
    free(password);

    printf("Registration successful!\n");
}

int logmenu()
{
    int choice;

    while (1)
    {
        printf("\n=== LOGIN SYSTEM ===\n");
        printf("1. Login\n");
        printf("2. Register\n");
        printf("3. Exit\n");
        printf("Choose: ");
        scanf("%d",&choice);
        switch (choice)
        {
        case 1:
            if (login())
            {
                printf("Login successful!\n");
                return 1;
            }
            else  printf("Wrong username or password!\n");
            break;
        case 2:
            reguser();
            break;
        case 3:
            return 0;
        default:
            printf("Invalid choice.\n");
        }
    }
}

