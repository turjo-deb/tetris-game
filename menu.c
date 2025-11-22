#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <conio.h>
#include "menu.h"

typedef struct
{
    char username[100];
    int score;
} User;

void Scoreboard()
{
    system("cls");
    printf("==== HALL OF FAME ====\n");
    FILE *fp=fopen("scoreboard.txt","r");
    if(!fp)
    {
        printf("No scores available yet.\n");
        printf("\nPress any key to return...");
        getch();
        return;
    }

    User users[1000];
    int count = 0;

    while(fscanf(fp, "%s %d", users[count].username, &users[count].score) == 2)
    {
        count++;
        if(count >= 1000) break;
    }
    fclose(fp);

    // Manual sorting (descending by score)
    for(int i=0; i<count-1; i++)
    {
        for(int j=i+1; j<count; j++)
        {
            if(users[j].score<users[i].score)
            {
                User temp=users[i];
                users[i]=users[j];
                users[j]=temp;
            }
        }
    }
    if(count>5) count=5;
    for(int i = 0; i < count; i++)
    {
        printf("%d. %s   \t= %d\n", i+1, users[i].username, users[i].score);
    }

    printf("======================\n");
    printf("\nPress any key to return...");
    getch();
}

void About()
{
    system("cls");
    printf("==== ABOUT TETRIS ====\n\n");
    printf("Get ready to twist, turn, and stack your way to victory!\n");
    printf("Console Tetris brings the classic block-dropping action to your screen.\n");
    printf("Arrange falling shapes, rotate them to fit perfectly, and clear lines\n");
    printf("to score points. Watch the challenge ramp up as the speed increases!\n");
    printf("Can you reach the top of the leaderboard and claim the high score?\n\n");

    printf("---- DEVELOPERS ----\n");
    printf("Mohammad Kamrul Hasan    - ID: 2407066\n");
    printf("Turjo Deb                - ID: 2407084\n");
    printf("Ahmad Taki Tahmid Milhan - ID: 2407090\n\n");

    printf("---- INSTRUCTORS ----\n");
    printf("Md. Repon Islam - Lecturer(Dept. CSE)\n");
    printf("Md. Tajmilur Rahman - Lecturer(Dept. CSE)\n\n");

    printf("Enjoy the game and stack smart!\n\n");
    printf("Press any key to back...\n");
    getch();
}

int Exit()
{
    system("cls");
    printf("Are you sure you want to logout?\n");
    printf("1. Yes\n");
    printf("2. No\n");
    printf("Choice: ");

    int c;
    scanf("%d", &c);

    if (c == 1) return 1;  // exit to login
    return 0;              // go back to menu
}

int mmenu()
{
    while (1)
    {
        system("cls");
        printf("==== MAIN MENU ====\n");
        printf("1. Enter the Game\n");
        printf("2. Scoreboard\n");
        printf("3. About\n");
        printf("4. Exit to Login\n");
        printf("===================\n");
        printf("Enter your choice: ");

        int choice;
        scanf("%d",&choice);
        switch (choice)
        {
        case start:
            return 1;     // start game from main.c

        case scoreboard:
            Scoreboard();
            break;

        case about:
            About();
            break;

        case exit_game:
            if (Exit()) return 0;   // go back to login
            break;

        default:
            printf("Invalid choice! Try again.\n");
            Sleep(800);
        }
    }
}

