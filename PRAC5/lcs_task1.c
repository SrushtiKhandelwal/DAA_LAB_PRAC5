
#include <stdio.h>
#include <string.h>
#define MAX 100

typedef struct 
{
    int val;
    char dir;
} cell;

void lcs(const char *a, const char *b, cell c[MAX][MAX]) 
{
    int m = strlen(a);
    int n = strlen(b);
    int i, j;
    for (i = 0; i <= m; i++) 
    {
        c[i][0].val = 0;
        c[i][0].dir = '0';
    }
    for (j = 0; j <= n; j++) 
    {
        c[0][j].val = 0;
        c[0][j].dir = '0';
    }
    for (i = 1; i <= m; i++) 
    {
        for (j = 1; j <= n; j++) 
        {
            if (a[i-1] == b[j-1]) 
            {
                c[i][j].val = c[i-1][j-1].val + 1;
                c[i][j].dir = 'd';
            } 
            else if (c[i-1][j].val >= c[i][j-1].val) 
            {
                c[i][j].val = c[i-1][j].val;
                c[i][j].dir = 'u';
            } else {
                c[i][j].val = c[i][j-1].val;
                c[i][j].dir = 'l';
            }
        }
    }
}

void printLCS(const char *a, cell c[MAX][MAX], int i, int j) 
{
    if (i == 0 || j == 0) return;
    if (c[i][j].dir == 'd') {
        printLCS(a, c, i-1, j-1);
        printf("%c", a[i-1]);
    } 
    else if (c[i][j].dir == 'u') 
    {
        printLCS(a, c, i-1, j);
    } 
    else 
    {
        printLCS(a, c, i, j-1);
    }
}

int main() 
{
    char a[MAX] = "AGCCCTAAGGGCTACCTAGCTT";
    char b[MAX] = "GACAGCCTACAAGCGTTAGCTTG";
    cell c[MAX][MAX];
    lcs(a, b, c);
    int m = strlen(a);
    int n = strlen(b);

    printf("Cost matrix (val,dir):\n");
for (int i = 0; i <= m; i++) 
{
    for (int j = 0; j <= n; j++) 
    {
        printf("(%2d,%c) ", c[i][j].val, c[i][j].dir);
    }
    printf("\n");
}


    printf("\nFinal cost (length of LCS): %d\n", c[m][n].val);
    printf("LCS is: ");
    printLCS(a, c, m, n);
    printf("\n");
    return 0;
}
