#include <stdio.h>
#include <stdlib.h>

enum weight
{
    uniform = 1,
    vary
};
enum state
{
    visited = 1,
    not_visited
};

int size = 0;
int top = -1;
int min = 0;
char *A = NULL;
char *stack = NULL;
int *Queue = NULL;
int *visit = NULL;
void D(int (*arr)[]);

int main()
{
    int S = 0;
    char x;
    int choice;
    printf("Enter the names of locations/points and zero(0) to exit:\n");
    while (1)
    {
        scanf("%c", &x);
        getchar();

        if (x == '0')
            break;

        A = realloc(A, size + 1);
        A[size] = x;
        size++;
    }

    int array1[size][size];
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            array1[i][j] = 0;
        }
    }
    while (1)
    {
        printf("Select the state of the gragh\n(1)uniform weight/distance \n(2)varying weight/distance\n");
        scanf("%d", &choice);
        getchar();
        if (choice == 1 || choice == 2)
        {
            S = size - 1;
            break;
        }
        else
            printf("invalid inpu t\n");
    }
    char collect[S];
    int i = 0;
    while (i < size)
    {
        for (int z = 0; z < S; z++)
            collect[z] = 0;
        int z = 0;
        printf("input the vertex(s)/point(s) |%c| is connected to:,\n", A[i]);
        while ((x = getchar()) != '\n')
        {
            collect[z++] = x;
        }
        switch (choice)
        {
        case uniform:
            z = 0;
            while (z < S)
            {
                for (int j = 0; j < size; j++)
                {
                    if (collect[z] == A[j])
                    {
                        array1[i][j] = 1;
                        break;
                    }
                }
                z++;
            }
            break;

        case vary:
            z = 0;
            while (z < S)
            {
                for (int j = 0; j < size; j++)
                {
                    if (collect[z] == A[j])
                    {
                        printf("Enter weight/distance from |%c| to |%c|\n", A[i], collect[z]);
                        scanf("%d", &array1[i][j]);
                        getchar();
                    }
                }
                z++;
            }
            break;
        }
        i++;
    }
    for (int i = 0; i < size; i++)
    {
        printf("\n");
        for (int j = 0; j < size; j++)
        {
            printf("%d ", array1[i][j]);
        }
    }
    printf("\n");
    int input = 1;
    while (input != 0)
    {
        min = 0;
        D(array1);
        printf("\n");
        printf("shortest part = ");
        while (top != -1)
            printf("%c,", stack[top--]);
        printf("\nDistance = %d\n", min);

        printf("Continue?!!\n(1)yes\n(0)NO\n");
        scanf("%d", &input);
        getchar();
    }

    return 0;
}
void D(int (*arr)[size])
{
    int B[size][size];
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            B[i][j] = 0;
    Queue = realloc(Queue, size * sizeof(int));
    for (int i = 0; i < size; i++)
        Queue[i] = 0;
    visit = realloc(visit, size * sizeof(int));
    for (int i = 0; i < size; i++)
        visit[i] = 0;
    stack = realloc(stack, size * sizeof(char));

    char start;
    char end;
    printf("Enter starting point:\n");
    scanf("%c", &start);
    getchar();
    printf("Enter destination\n");
    scanf("%c", &end);
    int i = 0;
    int z = 0;
    while (i < size)
    {
        if (A[i] == start)
            break;
        i++;
    }
    while (z < size)
    {
        if (A[z] == end)
            break;
        z++;
    }
    int parent = 0;
    while (i < size)
    {
        if (i == z)
            break;
        for (int j = 0; j < size; j++) // copied to second array
        {
            if (!visit[j] && i != j && arr[i][j] != 0)
            {
                B[i][j] = arr[i][j] + min;
            }
        }
        visit[i] = visited;
        for (int j = 0; j < size; j++) // copied to queue
        {
            if (i != j)
            {
                if (!Queue[j])
                {
                    Queue[j] = B[i][j];
                    B[j][j] = i;
                }
                else if (B[i][j] < Queue[j] && B[i][j])
                {
                    Queue[j] = B[i][j];
                    B[j][j] = i;
                }
                else
                    ;
            }
        }
        min = 99999;

        for (int j = 0; j < size; j++) // get the smallest
        {
            if (Queue[j] && Queue[j] <= min && !visit[j])
            {
                min = Queue[j];
                i = j;
            }
        }
    }
    while (1)
    {
        stack[++top] = A[z];
        if (A[z] == start)
            break;
        z = B[z][z];
    }
}
