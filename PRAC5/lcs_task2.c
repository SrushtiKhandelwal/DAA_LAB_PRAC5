
#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct 
{
    int val;
    char dir;
} cell;

void lrs(const char *s, cell c[MAX][MAX]) 
{
    int n = strlen(s);
    int i, j;
    for (i = 0; i <= n; i++) 
    {
        c[i][0].val = 0;
        c[i][0].dir = '0';
    }
    for (j = 0; j <= n; j++) 
    {
        c[0][j].val = 0;
        c[0][j].dir = '0';
    }
    for (i = 1; i <= n; i++) 
    {
        for (j = 1; j <= n; j++) 
        {
            if (s[i-1] == s[j-1] && i != j) 
            {
                c[i][j].val = c[i-1][j-1].val + 1;
                c[i][j].dir = 'd';
            } 
            else if (c[i-1][j].val >= c[i][j-1].val) 
            {
                c[i][j].val = c[i-1][j].val;
                c[i][j].dir = 'u';
            } 
            else 
            {
                c[i][j].val = c[i][j-1].val;
                c[i][j].dir = 'l';
            }
        }
    }
}

void printLRS(const char *s, cell c[MAX][MAX], int i, int j) {
    if (i == 0 || j == 0) return;
    if (c[i][j].dir == 'd') 
    {
        printLRS(s, c, i-1, j-1);
        printf("%c", s[i-1]);
    } 
    else if (c[i][j].dir == 'u') 
    {
        printLRS(s, c, i-1, j);
    } 
    else 
    {
        printLRS(s, c, i, j-1);
    }
}

int main() 
{
    char s[MAX] = "AABCBDC";
    cell c[MAX][MAX];
    lrs(s, c);
    int n = strlen(s);

    printf("Cost matrix (val,dir):\n");
    for (int i = 0; i <= n; i++) {
        for (int j = 0; j <= n; j++) 
        {
            printf("(%2d,%c) ", c[i][j].val, c[i][j].dir);
        }
        printf("\n");
    }

    printf("\nLength of LRS: %d\n", c[n][n].val);
    printf("LRS is: ");
    printLRS(s, c, n, n);
    printf("\n");
    return 0;
}
