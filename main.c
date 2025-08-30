#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *StatesArray;
char *alphabets;
char *tape;
char **TransArray;
char **encodedalphabets;
char **encodedStates;
void printencoded(int sizeOFalph, int NumStates, int NumRows, int NumCol)
{
    int CurrentSize = NumStates;
    char *CurrentArray = StatesArray;
    char **CurrentEncode = encodedStates;
    int flag = 0;
    printf("\nThe encoded transition tabe ");
    for (int i = 0; i < NumRows; i++)
    {
        for (int j = 0; j < NumCol; j++)
        {
            for (int x = 0; x < CurrentSize; x++)
            {
                if (TransArray[i][j] == CurrentArray[x])
                    printf(" %s 0", CurrentEncode[x]);
            }
            if (flag == 0 && j != NumCol - 1)
            {
                CurrentSize = sizeOFalph;
                CurrentArray = alphabets;
                CurrentEncode = encodedalphabets;
                flag = 1;
            }
            else if (flag == 1 && j != NumCol - 1)
            {
                CurrentSize = NumStates;
                CurrentArray = StatesArray;
                CurrentEncode = encodedStates;
                flag = 0;
            }
            else if (j == NumCol - 1)
            {
                if (TransArray[i][j] == 'Y')
                    printf(" 1 0");
                else if (TransArray[i][j] == 'N')
                    printf(" 11 0");
                else if (TransArray[i][j] == 'R')
                    printf(" 111 0");
                else if (TransArray[i][j] == 'L')
                    printf(" 1111 0");
            }
        }
        printf("0");
    }
}
void binary(int sizeOFalph,int NumStates,int NumRows,int NumCol)
{
    encodedalphabets=(char **)malloc(sizeOFalph * sizeof(char *));
    if (encodedalphabets == NULL)
    {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }
    for(int i=0; i<sizeOFalph; i++)
    {
        encodedalphabets[i] = (char *)malloc((i + 2) * sizeof(char));
        for (int j = 0; j <= i; j++)
        {
            encodedalphabets[i][j] = '1';
        }
        encodedalphabets[i][i + 1] = '\0';
    }

    printf("\n");
    printf("\t\t\t\t\t\t_______________________\n");
    for (int i = 0; i < sizeOFalph; i++)
    {
        printf("\nEncoded Alphabet : %c --> %s ",alphabets[i], encodedalphabets[i]);
    }
    printf("\n");

    encodedStates=(char **)malloc(NumStates * sizeof(char *));
    if (encodedStates == NULL)
    {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }
    for(int i=0; i<NumStates; i++)
    {
        encodedStates[i] = (char *)malloc((i + 2) * sizeof(char));
        for (int j = 0; j <= i; j++)
        {
            encodedStates[i][j] = '1';
        }
        encodedStates[i][i + 1] = '\0';
    }

    printf("\n");
    for (int i = 0; i < NumStates; i++)
    {
        printf("Encoded States : q%d --> %s ",i, encodedStates[i]);
    }
    printf("\n");
    printf("\t\t\t\t\t\t_______________________\n");
    printencoded(sizeOFalph,NumStates,NumRows,NumCol);

    for (int i = 0; i < sizeOFalph; i++)
    {
        free(encodedalphabets[i]);
    }
    free(encodedalphabets);
    for (int i = 0; i < NumStates; i++)
    {
        free(encodedStates[i]);
    }
    free(encodedStates);
}
int resolve(int sizeOftape,int NumRows,int NumCol, int headPos, int initState)
{
    int i;
    int j = headPos;
    int flag = 0;
    char stateChar = initState + '0';
    int N=0;
    printf("\t\t\t\t\t\t_______________________\n");
    while (1)
    {
        i = 0;
        while (i < NumRows)
        {
            if (stateChar == TransArray[i][0] && TransArray[i][1] == tape[j])
            {
                printf("\n\nInput Tape is ---> ");
                for(int x=0; x<sizeOftape; x++)
                {
                    if(x==j)
                    {
                        printf("( %c )",tape[x]);
                    }
                    else
                        printf(" %c ",tape[x]);
                }
                printf("| Transition used is ---> %c,%c,%c,%c,%c\n", TransArray[i][0], TransArray[i][1], TransArray[i][2], TransArray[i][3], TransArray[i][4]);
                stateChar = TransArray[i][2];
                tape[j] = TransArray[i][3];
                if (TransArray[i][NumCol-1] == 'R' || TransArray[i][NumCol-1] == 'r')
                {
                    j++;
                    if (j >= sizeOftape)
                    {
                        tape = (char *)realloc(tape, (++sizeOftape) * sizeof(char));
                        tape[j] = '#';
                    }
                    printf("Current Tape is ");
                    for(int x=0; x<sizeOftape; x++)
                    {
                        if(x==j)
                        {
                            printf("( %c )",tape[x]);

                        }
                        else
                            printf(" %c ",tape[x]);
                    }
                }
                else if (TransArray[i][NumCol-1] == 'L' || TransArray[i][NumCol-1] == 'l')
                {
                    j--;
                    if (j < 0)
                    {
                        flag = 1;
                        break;
                    }
                    printf("Current Tape is -> ");
                    for(int x=0; x<sizeOftape; x++)
                    {
                        if(x==j)
                        {
                            printf("( %c )",tape[x]);


                        }
                        else
                            printf(" %c ",tape[x]);
                    }
                }
                else if (TransArray[i][NumCol-1] == 'Y' || TransArray[i][NumCol-1] == 'y')
                {
                    printf("Current Tape is ");
                    for(int x=0; x<sizeOftape; x++)
                    {
                        if(x==j)
                        {
                            printf("( %c )",tape[x]);

                        }
                        else
                            printf(" %c ",tape[x]);
                    }
                    flag = 2;
                    break;
                }
                else if (TransArray[i][NumCol-1] == 'N' || TransArray[i][NumCol-1] == 'n')
                {
                    printf("Current Tape is ");
                    for(int x=0; x<sizeOftape; x++)
                    {
                        if(x==j)
                        {
                            printf("( %c )",tape[x]);

                        }
                        else
                            printf(" %c ",tape[x]);
                    }
                    flag = 3;
                    break;
                }
                N=1;

            }
            i++;
        }

        if (flag || !N)
        {
            break;
        }
    }
    return flag;
}

int main()
{
    int NumStates, flag;
    int sizeOFalph = 1;

    alphabets = (char *)malloc(sizeOFalph * sizeof(char));
    if (alphabets == NULL)
    {
        printf("Memory allocation for Alphabets failed\n");
        return 1;
    }

    int initState;
    int sizeOftape = 1;

    tape = (char *)malloc(sizeOftape * sizeof(char));
    if (tape == NULL)
    {
        printf("Memory allocation for Tape failed\n");
        return 1;
    }

    int headPos;

    //---------------------declarations above---------------------//

    printf("\t\t\t\t\t\tTuring Machine Resolver\n");
    printf("\t\t\t\t\t\t_______________________\n");
    //-----------------------------------------------------------------------------------------------//
    printf("1)Enter the number of states (K) : ");
    scanf("%d", &NumStates);
    getchar();
    StatesArray = (char *)malloc(NumStates * sizeof(char));
    for (int i = 0; i < NumStates; ++i)
    {
        StatesArray[i] = i +'0';
    }

    printf("\n2)Enter the Alphabets (Gamma) ---> No space bet characters : ");

    int i = 0;
    char alph = ' ';
    while (1)
    {
        alph = getchar();
        if (alph == '\n')
            break;
        alphabets[i] = alph;
        if (i == sizeOFalph)
            alphabets = (char *)realloc(alphabets, (++sizeOFalph) * sizeof(char));
        i++;
    }
    alphabets[i] = '\0';
    //-----------------------------------------------------------------------------------------------//
    printf("\n3)Enter the Initial State ---> given that zero refers to q0: ");
    scanf("%d", &initState);
    getchar();
    //-----------------------------------------------------------------------------------------------//
    printf("\n4)Enter the input Tape ---> No space bet characters : ");
    int j = 0;
    alph = ' ';
    while (1)
    {
        alph = getchar();
        if (alph == '\n')
            break;
        tape[j] = alph;
        if (j == sizeOftape - 1)
            tape = (char *)realloc(tape, (++sizeOftape) * sizeof(char));
        j++;
    }
    tape[j] = '\0';
    //-----------------------------------------------------------------------------------------------//
    printf("\n5)Enter the head position (S) ---> given that zero is the starting position : ");
    scanf("%d", &headPos);
    getchar();

    //-----------------------------------------------------------------------------------------------//
    int NumRows = NumStates * sizeOFalph;
    int NumCol = 5;
    char *TransEl = NULL;
    size_t len = 0;
    TransArray = (char **)malloc(sizeof(char *) * NumRows);
    for (i = 0; i < NumRows; ++i)
    {
        TransArray[i] = (char *)malloc(sizeof(char) * NumCol);
    }

    printf("\n6)Enter the Transitions (enter them comma separated) :\n");
    for (i = 0; i < NumRows; ++i)
    {
        printf("   row number %d: ", i + 1);
        getline(&TransEl, &len, stdin);

        TransEl[strcspn(TransEl, "\n")] = 0;

        char *token = strtok(TransEl, ",");
        j = 0;
        while (token != NULL && j < NumCol)
        {
            TransArray[i][j] = token[0];
            token = strtok(NULL, ",");
            j++;
        }

        while (j < NumCol)
        {
            TransArray[i][j] = '\0';
            j++;
        }
    }
    flag = resolve(sizeOftape,NumRows,NumCol, headPos, initState);

    switch (flag)
    {
    case 1:
        printf("\n\n[ Header is out of Tape ]\n");
        break;
    case 2:
        printf("\n\n[ Your provided input tape is correct ]\n");
        break;
    case 3:
        printf("\n\n[ Your provided input tape is incorrect ]\n");
        break;
    }
    binary(sizeOFalph,NumStates,NumRows,NumCol);
    for (i = 0; i < NumRows; ++i)
    {
        free(TransArray[i]);
    }
    free(StatesArray);
    free(alphabets);
    free(tape);
    free(TransArray);
    return 0;
}
