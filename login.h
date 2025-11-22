#ifndef LOGIN_H
#define LOGIN_H

int logmenu();
int login();
void reguser();
typedef union
{
    char text[50];
} User;


extern char currentUser[50];

#endif

