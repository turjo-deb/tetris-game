#include<stdio.h>
#include<windows.h>
#include<time.h>
#include<string.h>
#include<conio.h>
#include<stdlib.h>
#include<math.h>
#include "login.h"
#include "menu.h"
#define Rows 20
#define Cols 16

//int board[Rows][Cols];  //makes the whole grid
int score = 0;
int shape;

typedef struct
{
    unsigned int idx : 1;

} cell;
cell board[Rows][Cols];

int shapes[7][4][4] =
{

    // 0: O
    {
        {0,0,0,0},
        {0,1,1,0},
        {0,1,1,0},
        {0,0,0,0}
    },

    // 1: I
    {
        {0,0,0,0},
        {1,1,1,1},
        {0,0,0,0},
        {0,0,0,0}
    },

    // 2: L
    {
        {0,1,0,0},
        {0,1,0,0},
        {0,1,1,0},
        {0,0,0,0}
    },

    // 3: J
    {
        {0,0,1,0},
        {0,0,1,0},
        {0,1,1,0},
        {0,0,0,0}
    },

    // 4: T
    {
        {0,0,0,0},
        {0,1,0,0},
        {1,1,1,0},
        {0,0,0,0}
    },

    // 5: S
    {
        {0,0,0,0},
        {0,1,1,0},
        {1,1,0,0},
        {0,0,0,0}
    },

    // 6: Z
    {
        {0,0,0,0},
        {0,1,1,0},
        {0,0,1,1},
        {0,0,0,0}
    }
};

void draw(int x,int y)   //Box draw function
{
    printf("\x1b[H");
    //system("cls");
    printf("Score : %d\n",score);
    printf("+----------------+\n");
    for(int st=0; st<Rows; st++)
    {
        printf("|");
        for(int s=0; s<Cols; s++)
        {
            int fall = 0;
            for(int i=0; i<4; i++)
            {
                for(int j=0; j<4; j++)
                {
                    if(shapes[shape][i][j]==1)
                    {
                        if(st==x+i && s==y+j) fall=1;
                    }
                }
            }
            if(fall) printf("X");
            else if(board[st][s].idx) printf("X");
            else printf(" ");
        }
        printf("|\n");
    }
    printf("+----------------+\n");
}

void placeblock(int x,int y)
{
    for(int st=0; st<4; st++)
    {
        for(int s=0; s<4; s++)
        {
            if(shapes[shape][st][s]) board[x+st][y+s].idx=1;
        }
    }
}

void clearlines()
{
    for(int st=0; st<Rows; st++)
    {
        int flag = 1;
        for(int s=0; s<Cols; s++)
        {
            if(board[st][s].idx==0)
            {
                flag=0;
                break;
            }
        }
        if(flag)
        {
            score+=100;
            for(int sp=st; sp>0; sp--)
            {
                for(int sb=0; sb<Cols; sb++)
                {
                    board[sp][sb].idx=board[sp-1][sb].idx;
                }
            }
        }
    }
}

int collide(int *x,int *y,int grid[4][4])
{
    for(int st=0; st<4; st++)
    {
        for(int s=0; s<4; s++)
        {
            if(grid[st][s] == 1)
            {
                int nx = *(x)+st;
                int ny = *(y)+s;
                if(nx<0 || nx>=Rows) return 1;
                if(ny<0 || ny>=Cols) return 1;
                if(board[nx][ny].idx==1) return 1;
            }
        }
    }
    return 0;
}

int rotate(int in[4][4],int out[4][4])
{
    for(int st=0; st<4; st++)
    {
        for(int s=0; s<4; s++)
        {
            out[s][3-st] = in[st][s];
        }
    }
}
int main(int argc, char *argv[])
{
    if(strcmp(argv[1],"tetra") != 0)        //Checking licence of user
    {
        printf("\n Incorrect license !\nRedirected...\n");
        exit(0);
    }
    system("cls");
    system("color 0C");  // black background, light red text
    printf("Welcome to the World of LineCraze");
    Sleep(2000);
    system("cls");


    if(!logmenu())
    {
        printf("Exiting...\n");
        return 0;
    }
A:
    for(int i=0; i<Rows; i++) for(int j=0; j<Cols; j++) board[i][j].idx=0;
    int res=mmenu();
    if(res==0)
    {
        system("cls");
        return logmenu();
    }

    system("cls");
    printf("Welcome %s!\nStarting The Game in ",currentUser);
    printf("3..");
    Sleep(1000);
    printf("2..");
    Sleep(1000);
    printf("1..");
    Sleep(1000);
    printf("Go...\n");
    Sleep(1000);
    printf("All the best champ!!!");
    Sleep(3000);
    system("cls");

    int grid[4][4];
    int x = 0, y = Cols/2-2;
    int tempo;
    shape=rand()%7;
    while(1)
    {
        if(_kbhit())
        {
            char ch = getch();
            if(ch == 'd' || ch == 'D' || ch==77)
            {
                tempo = y+1;
                if(!collide(&x,&(tempo),shapes[shape])) y++;
            }
            if(ch == 'a' || ch == 'A' || ch==75)
            {
                tempo = y-1;
                if(!collide(&x,&(tempo),shapes[shape])) y--;
            }
            if(ch == 's' || ch == 'S' || ch==80)
            {
                tempo = x+1;
                if(!collide(&(tempo),&(y),shapes[shape])) x++;
            }
            if(ch == 'w' || ch == 'W')
            {

                rotate(shapes[shape],grid);
                int can_rotate = 1;
                if(collide(&x,&y,grid))
                {
                    can_rotate = 0;
                }
                if(can_rotate)
                {
                    for(int st=0; st<4; st++)
                    {
                        for(int s=0; s<4; s++)
                        {
                            shapes[shape][st][s] = grid[st][s];
                        }
                    }
                }
            }
        }
        draw(x,y);
        Sleep(100);
        //if(y>=Rows-1) break;
        tempo = x+1;
        if(!collide(&(tempo),&y,shapes[shape])) x++;
        else
        {
            placeblock(x,y);
            clearlines();
            shape = rand() % 7;
            x = 0;
            y = Cols / 2 - 2;
            if(collide(&x,&y,shapes[shape]))
            {
                system("cls");
                printf("---GAME OVER---\n");
                printf("%s YOUR FINAL SCORE : %d\n",currentUser,score);
                FILE *fp=fopen("scoreboard.txt", "a");
                fprintf(fp,"%s %d\n",currentUser,score);
                fclose(fp);
                Sleep(3000);
                system("cls");
                goto A;

            }
        }
    }
    return 0;

}

