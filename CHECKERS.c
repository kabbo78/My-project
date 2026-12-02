#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <string.h>
#include <time.h>

#define SIZE 8

// MINIMAX SEARCH DEPTH
#define AI_DEPTH 5

// EVALUATION VALUES
#define MAN_VALUE 100
#define KING_VALUE 180
#define WIN_VALUE 10000

// STACK SIZE
#define STACK_SIZE 16

char board[SIZE][SIZE];

HANDLE console;

int row1, col1, row2, col2;
int moveCount = 0;
int quit=0,k=0,m=0,z=0,count1=0,count2=0;

int gameMode;

// NEW VARIABLES FOR COMPUTER MODES
int blueComputer=0;
int whiteComputer=0;

int blueDifficulty=1;
int whiteDifficulty=1;


// ================================================
//              DATA STRUCTURES
// ================================================

// STRUCTURE FOR STORING MOVES
typedef struct
{
    int sr;
    int sc;
    int dr;
    int dc;
} AIMove;


// LINKED LIST NODE FOR AI MOVES
typedef struct MoveNode
{
    AIMove move;
    struct MoveNode *next;
} MoveNode;


// STACK FOR BOARD STATES
typedef struct
{
    char items[STACK_SIZE][SIZE][SIZE];
    int top;
} BoardStack;


// STACK INITIALIZATION
void initializeStack(BoardStack *stack)
{
    stack->top=-1;
}


// PUSH BOARD STATE INTO STACK
void pushBoard(BoardStack *stack)
{
    if(stack->top<STACK_SIZE-1)
    {
        stack->top++;

        memcpy(stack->items[stack->top],
               board,sizeof(board));
    }
}


// POP BOARD STATE FROM STACK
void popBoard(BoardStack *stack)
{
    if(stack->top>=0)
    {
        memcpy(board,
               stack->items[stack->top],
               sizeof(board));

        stack->top--;
    }
}


// COLOR FUNCTION
void color(int c)
{
    SetConsoleTextAttribute(console, c);
}


// Check BLUE piece
int isBlue(char p)
{
    return p=='B' || p=='b';
}


// Check WHITE piece
int isWhite(char p)
{
    return p=='W' || p=='w';
}


// CHECK KING
int isKing(char p)
{
    return p=='b' || p=='w';
}


// Initialize board
void initializeBoard()
{
    int row,col;

    for(row=0; row<SIZE; row++)
    {
        for(col=0; col<SIZE; col++)
        {
            board[row][col]=' ';

            if((row+col)%2!=0)
            {
                if(row<3)
                    board[row][col]='B';

                else if(row>=5)
                    board[row][col]='W';
            }
        }
    }
}


// KING FUNCTION
void King()
{
    int col;

    for(col=0; col<SIZE; col++)
    {
        if(board[SIZE-1][col]=='B')
        {
            board[SIZE-1][col]='b';
            printf("\nBLUE KING CREATED!\n");
        }
    }

    for(col=0; col<SIZE; col++)
    {
        if(board[0][col]=='W')
        {
            board[0][col]='w';
            printf("\nWHITE KING CREATED!\n");
        }
    }
}


// Check capture in ALL FOUR DIRECTIONS
int canCapture(char player,int r,int c)
{
    int dr,dc;

    for(dr=-1; dr<=1; dr+=2)
    {
        for(dc=-1; dc<=1; dc+=2)
        {
            if(r+2*dr>=0 && r+2*dr<SIZE &&
               c+2*dc>=0 && c+2*dc<SIZE)
            {
                if(player=='B' &&
                   isWhite(board[r+dr][c+dc]) &&
                   board[r+2*dr][c+2*dc]==' ')
                {
                    return 1;
                }

                if(player=='W' &&
                   isBlue(board[r+dr][c+dc]) &&
                   board[r+2*dr][c+2*dc]==' ')
                {
                    return 1;
                }
            }
        }
    }

    return 0;
}


// COMPUTER CAPTURE CHECK
int canCaptureComputer(char player,int r,int c)
{
    int dr,dc;

    for(dr=-1; dr<=1; dr+=2)
    {
        for(dc=-1; dc<=1; dc+=2)
        {
            if(r+2*dr>=0 && r+2*dr<SIZE &&
               c+2*dc>=0 && c+2*dc<SIZE)
            {
                if(player=='B' &&
                   isWhite(board[r+dr][c+dc]) &&
                   board[r+2*dr][c+2*dc]==' ')
                {
                    return 1;
                }

                if(player=='W' &&
                   isBlue(board[r+dr][c+dc]) &&
                   board[r+2*dr][c+2*dc]==' ')
                {
                    return 1;
                }
            }
        }
    }

    return 0;
}


// Check capture opportunity of ALL pieces
int anyCapture(char player)
{
    int i,j;

    for(i=0; i<SIZE; i++)
    {
        for(j=0; j<SIZE; j++)
        {
            if(player=='B' && isBlue(board[i][j]))
            {
                if(canCapture('B',i,j))
                    return 1;
            }

            if(player=='W' && isWhite(board[i][j]))
            {
                if(canCapture('W',i,j))
                    return 1;
            }
        }
    }

    return 0;
}


// COMPUTER CAPTURE OPPORTUNITY CHECK
int anyCaptureComputer(char player)
{
    int i,j;

    for(i=0; i<SIZE; i++)
    {
        for(j=0; j<SIZE; j++)
        {
            if(player=='B' && isBlue(board[i][j]))
            {
                if(canCaptureComputer('B',i,j))
                    return 1;
            }

            if(player=='W' && isWhite(board[i][j]))
            {
                if(canCaptureComputer('W',i,j))
                    return 1;
            }
        }
    }

    return 0;
}


// Check normal movement availability
int canMoveForward(char player,int r,int c)
{
    int dr,dc;
    int nextRow;

    // KING can move forward and backward
    if(isKing(board[r][c]))
    {
        for(dr=-1; dr<=1; dr+=2)
        {
            for(dc=-1; dc<=1; dc+=2)
            {
                nextRow=r+dr;

                if(nextRow>=0 && nextRow<SIZE &&
                   c+dc>=0 && c+dc<SIZE)
                {
                    if(board[nextRow][c+dc]==' ')
                        return 1;
                }
            }
        }

        return 0;
    }

    if(player=='B')
        nextRow=r+1;

    else
        nextRow=r-1;

    if(nextRow<0 || nextRow>=SIZE)
        return 0;

    for(dc=-1; dc<=1; dc+=2)
    {
        if(c+dc>=0 && c+dc<SIZE)
        {
            if(board[nextRow][c+dc]==' ')
                return 1;
        }
    }

    return 0;
}


// COMPUTER NORMAL MOVEMENT CHECK
int canMoveForwardComputer(char player,int r,int c)
{
    int dr,dc;
    int nextRow;

    // KING can move forward and backward
    if(isKing(board[r][c]))
    {
        for(dr=-1; dr<=1; dr+=2)
        {
            for(dc=-1; dc<=1; dc+=2)
            {
                nextRow=r+dr;

                if(nextRow>=0 && nextRow<SIZE &&
                   c+dc>=0 && c+dc<SIZE)
                {
                    if(board[nextRow][c+dc]==' ')
                        return 1;
                }
            }
        }

        return 0;
    }

    if(player=='B')
        nextRow=r+1;

    else
        nextRow=r-1;

    if(nextRow<0 || nextRow>=SIZE)
        return 0;

    for(dc=-1; dc<=1; dc+=2)
    {
        if(c+dc>=0 && c+dc<SIZE)
        {
            if(board[nextRow][c+dc]==' ')
                return 1;
        }
    }

    return 0;
}


// Display forced destination
void showForcedDestination(char player)
{
    int i,j,dr,dc;

    for(i=0; i<SIZE; i++)
    {
        for(j=0; j<SIZE; j++)
        {
            if((player=='B' && isBlue(board[i][j])) ||
               (player=='W' && isWhite(board[i][j])))
            {
                for(dr=-1; dr<=1; dr+=2)
                {
                    for(dc=-1; dc<=1; dc+=2)
                    {
                        if(i+2*dr>=0 && i+2*dr<SIZE &&
                           j+2*dc>=0 && j+2*dc<SIZE)
                        {
                            if(player=='B' &&
                               isWhite(board[i+dr][j+dc]) &&
                               board[i+2*dr][j+2*dc]==' ')
                            {
                                printf("(You must give %d %d as destination input)\n",
                                       i+2*dr+1,j+2*dc+1);
                                return;
                            }

                            if(player=='W' &&
                               isBlue(board[i+dr][j+dc]) &&
                               board[i+2*dr][j+2*dc]==' ')
                            {
                                printf("(You must give %d %d as destination input)\n",
                                       i+2*dr+1,j+2*dc+1);
                                return;
                            }
                        }
                    }
                }
            }
        }
    }
}


// COMPUTER FORCED DESTINATION CHECK
void showForcedDestinationComputer(char player)
{
    int i,j,dr,dc;

    for(i=0; i<SIZE; i++)
    {
        for(j=0; j<SIZE; j++)
        {
            if((player=='B' && isBlue(board[i][j])) ||
               (player=='W' && isWhite(board[i][j])))
            {
                for(dr=-1; dr<=1; dr+=2)
                {
                    for(dc=-1; dc<=1; dc+=2)
                    {
                        if(i+2*dr>=0 && i+2*dr<SIZE &&
                           j+2*dc>=0 && j+2*dc<SIZE)
                        {
                            if(player=='B' &&
                               isWhite(board[i+dr][j+dc]) &&
                               board[i+2*dr][j+2*dc]==' ')
                            {
                                return;
                            }

                            if(player=='W' &&
                               isBlue(board[i+dr][j+dc]) &&
                               board[i+2*dr][j+2*dc]==' ')
                            {
                                return;
                            }
                        }
                    }
                }
            }
        }
    }
}


// Print red border
void printBorder()
{
    int col;

    color(12);

    printf("       +");

    for(col=0; col<SIZE; col++)
        printf("-------+");

    printf("\n");
}


// Print column numbers
void printHeader()
{
    int col;

    color(12);

    printf("       ");

    for(col=1; col<=SIZE; col++)
        printf("   %d    ",col);

    printf("\n");

    color(7);
}


// Draw board
void drawBoard()
{
    int row,col;

    printHeader();
    printBorder();

    for(row=0; row<SIZE; row++)
    {
        color(12);

        printf("     %d |",row+1);

        for(col=0; col<SIZE; col++)
        {
            if(board[row][col]=='B')
            {
                color(9);
                printf("   ●   ");
            }

            else if(board[row][col]=='W')
            {
                color(15);
                printf("   ●   ");
            }

            else if(board[row][col]=='b')
            {
                color(9);
                printf("   K   ");
            }

            else if(board[row][col]=='w')
            {
                color(15);
                printf("   K   ");
            }

            else
            {
                color(0);
                printf("       ");
            }

            color(12);
            printf("|");
        }

        printf("\n");

        printBorder();
    }

    color(7);
}


// Display main title
void displayTitle()
{
    color(12);

    printf("\n");

    printf("                                                                                    ================================================\n");

    printf("                                                                                                    C H E C K E R S\n");

    printf("                                                                                    ================================================\n");

    color(7);
}


// Display BOARD title
void displayBoardTitle()
{
    color(14);

    printf("\n                                  B O A R D\n");

    color(7);
}


// Display player legend
void displayLegend()
{
    printf("\n");

    color(9);
    printf("             ●  BLUE PLAYER");

    color(7);
    printf("          ");

    color(15);
    printf("●  WHITE PLAYER\n");

    color(12);

    printf("\n       ================================================\n");

    color(7);
}


// BLUE VALIDATION
void isvalidmoveblue()
{
    if(z==0)
    {
        if(row1<1 || row1>SIZE || col1<1 || col1>SIZE)
        {
            printf("Invalid position!\n");
            m++;
            return;
        }

        if(!isBlue(board[row1-1][col1-1]))
        {
            printf("\nInvalid move! Select a BLUE piece.\n");
            m++;
            return;
        }

        k=canCapture('B',row1-1,col1-1);
        count1=anyCapture('B');

        if(count1==1 && k==0)
        {
            printf("You must select a BLUE piece that can capture! ");
            showForcedDestination('B');
            m++;
            return;
        }

        if(count1==0 && k==0)
        {
            if(!canMoveForward('B',row1-1,col1-1))
            {
                printf("Invalid move! No available forward move.\n");
                m++;
                return;
            }
        }
    }

    else if(z==1)
    {
        if(row2<1 || row2>SIZE || col2<1 || col2>SIZE)
        {
            printf("Invalid destination!\n");
            m++;
            return;
        }

        if(board[row2-1][col2-1]!=' ')
        {
            printf("This box is already occupied, Invalid move\n");
            m++;
            return;
        }

        if(k==1)
        {
            if(abs(row2-row1)!=2 || abs(col2-col1)!=2)
            {
                printf("You must capture the WHITE piece!\n");
                m++;
                return;
            }

            if(!isWhite(board[(row1+row2)/2-1]
                              [(col1+col2)/2-1]))
            {
                printf("No WHITE piece to capture!\n");
                m++;
                return;
            }
        }

        else
        {
            if(isKing(board[row1-1][col1-1]))
            {
                if(abs(row2-row1)!=1 || abs(col2-col1)!=1)
                {
                    printf("Blue King move invalid!\n");
                    m++;
                    return;
                }
            }

            else
            {
                if(row2!=row1+1 || abs(col2-col1)!=1)
                {
                    printf("Blue move invalid!\n");
                    m++;
                    return;
                }
            }
        }
    }
}


// WHITE VALIDATION
void isvalidmovewhite()
{
    if(z==0)
    {
        if(row1<1 || row1>SIZE || col1<1 || col1>SIZE)
        {
            printf("Invalid position!\n");
            m++;
            return;
        }

        if(!isWhite(board[row1-1][col1-1]))
        {
            printf("\nInvalid move! Select a WHITE piece.\n");
            m++;
            return;
        }

        k=canCapture('W',row1-1,col1-1);
        count2=anyCapture('W');

        if(count2==1 && k==0)
        {
            printf("You must select a WHITE piece that can capture! ");
            showForcedDestination('W');
            m++;
            return;
        }

        if(count2==0 && k==0)
        {
            if(!canMoveForward('W',row1-1,col1-1))
            {
                printf("Invalid move! No available forward move.\n");
                m++;
                return;
            }
        }
    }

    else if(z==1)
    {
        if(row2<1 || row2>SIZE || col2<1 || col2>SIZE)
        {
            printf("Invalid destination!\n");
            m++;
            return;
        }

        if(board[row2-1][col2-1]!=' ')
        {
            printf("This box is already occupied, Invalid move\n");
            m++;
            return;
        }

        if(k==1)
        {
            if(abs(row2-row1)!=2 || abs(col2-col1)!=2)
            {
                printf("You must capture the BLUE piece!\n");
                m++;
                return;
            }

            if(!isBlue(board[(row1+row2)/2-1]
                             [(col1+col2)/2-1]))
            {
                printf("No BLUE piece to capture!\n");
                m++;
                return;
            }
        }

        else
        {
            if(isKing(board[row1-1][col1-1]))
            {
                if(abs(row2-row1)!=1 || abs(col2-col1)!=1)
                {
                    printf("White King move invalid!\n");
                    m++;
                    return;
                }
            }

            else
            {
                if(row2!=row1-1 || abs(col2-col1)!=1)
                {
                    printf("White move invalid!\n");
                    m++;
                    return;
                }
            }
        }
    }
}


// COMPUTER WHITE VALIDATION
void isvalidmovewhiteComputer()
{
    if(z==0)
    {
        if(row1<1 || row1>SIZE || col1<1 || col1>SIZE)
        {
            m++;
            return;
        }

        if(!isWhite(board[row1-1][col1-1]))
        {
            m++;
            return;
        }

        k=canCaptureComputer('W',row1-1,col1-1);
        count2=anyCaptureComputer('W');

        if(count2==1 && k==0)
        {
            showForcedDestinationComputer('W');
            m++;
            return;
        }

        if(count2==0 && k==0)
        {
            if(!canMoveForwardComputer('W',row1-1,col1-1))
            {
                m++;
                return;
            }
        }
    }

    else if(z==1)
    {
        if(row2<1 || row2>SIZE || col2<1 || col2>SIZE)
        {
            m++;
            return;
        }

        if(board[row2-1][col2-1]!=' ')
        {
            m++;
            return;
        }

        if(k==1)
        {
            if(abs(row2-row1)!=2 || abs(col2-col1)!=2)
            {
                m++;
                return;
            }

            if(!isBlue(board[(row1+row2)/2-1]
                             [(col1+col2)/2-1]))
            {
                m++;
                return;
            }
        }

        else
        {
            if(isKing(board[row1-1][col1-1]))
            {
                if(abs(row2-row1)!=1 || abs(col2-col1)!=1)
                {
                    m++;
                    return;
                }
            }

            else
            {
                if(row2!=row1-1 || abs(col2-col1)!=1)
                {
                    m++;
                    return;
                }
            }
        }
    }
}


// BLUE MOVE FUNCTION
void bluemove()
{
    while(1)
    {
        m=0;
        k=0;
        z=0;

        printf("\nBLUE PLAYER'S TURN\n");

        printf("\nEnter source row and column (0 0 to exit): ");
        scanf("%d %d",&row1,&col1);

        if(row1==0 && col1==0)
        {
            printf("Blue quit, White wins");
            quit++;
            return;
        }

        isvalidmoveblue();

        if(m==1)
            continue;

        printf("Enter destination row and column: ");
        scanf("%d %d",&row2,&col2);

        z=1;
        m=0;

        isvalidmoveblue();

        if(m==1)
            continue;

        break;
    }

    // MULTIPLE CAPTURE
    while(1)
    {
        if(k==1)
        {
            board[(row1+row2)/2-1]
                 [(col1+col2)/2-1]=' ';
        }

        row1--;
        col1--;
        row2--;
        col2--;

        board[row2][col2]=board[row1][col1];
        board[row1][col1]=' ';

        King();

        if(k==0 || !canCapture('B',row2,col2))
            break;

        row1=row2+1;
        col1=col2+1;

        k=1;
        z=1;

        printf("\nYou must continue capturing with the same BLUE piece!\n");

        do
        {
            m=0;

            printf("Enter destination row and column: ");
            scanf("%d %d",&row2,&col2);

            isvalidmoveblue();

        }while(m==1);
    }

    moveCount++;

    printf("\n========== MOVE %d ==========\n",moveCount);

    displayBoardTitle();
    drawBoard();
    displayLegend();

    m=0;
    k=0;
    z=0;
}


// WHITE MOVE FUNCTION - HUMAN PLAYER
void whitemove()
{
    while(1)
    {
        m=0;
        k=0;
        z=0;

        printf("\nWHITE PLAYER'S TURN\n");

        printf("\nEnter source row and column (0 0 to exit): ");
        scanf("%d %d",&row1,&col1);

        if(row1==0 && col1==0)
        {
            printf("White quits, Blue wins");
            quit++;
            return;
        }

        isvalidmovewhite();

        if(m==1)
            continue;

        printf("Enter destination row and column: ");
        scanf("%d %d",&row2,&col2);

        z=1;
        m=0;

        isvalidmovewhite();

        if(m==1)
            continue;

        break;
    }

    // MULTIPLE CAPTURE
    while(1)
    {
        if(k==1)
        {
            board[(row1+row2)/2-1]
                 [(col1+col2)/2-1]=' ';
        }

        row1--;
        col1--;
        row2--;
        col2--;

        board[row2][col2]=board[row1][col1];
        board[row1][col1]=' ';

        King();

        if(k==0 || !canCapture('W',row2,col2))
            break;

        row1=row2+1;
        col1=col2+1;

        k=1;
        z=1;

        printf("\nYou must continue capturing with the same WHITE piece!\n");

        do
        {
            m=0;

            printf("Enter destination row and column: ");
            scanf("%d %d",&row2,&col2);

            isvalidmovewhite();

        }while(m==1);
    }

    moveCount++;

    printf("\n========== MOVE %d ==========\n",moveCount);

    displayBoardTitle();
    drawBoard();
    displayLegend();

    m=0;
    k=0;
    z=0;
}


// CHECK WHETHER A COMPUTER MOVE IS VALID
int computerMoveValid(char player,int sr,int sc,int dr,int dc)
{
    int captureAvailable;
    int piece;

    if(sr<0 || sr>=SIZE || sc<0 || sc>=SIZE ||
       dr<0 || dr>=SIZE || dc<0 || dc>=SIZE)
        return 0;

    piece=board[sr][sc];

    if(player=='B' && !isBlue(piece))
        return 0;

    if(player=='W' && !isWhite(piece))
        return 0;

    if(board[dr][dc]!=' ')
        return 0;

    captureAvailable=anyCaptureComputer(player);

    if(abs(dr-sr)==2 && abs(dc-sc)==2)
    {
        if(player=='B' && !isWhite(board[(sr+dr)/2][(sc+dc)/2]))
            return 0;

        if(player=='W' && !isBlue(board[(sr+dr)/2][(sc+dc)/2]))
            return 0;

        if(!captureAvailable)
            return 0;

        return 1;
    }

    if(captureAvailable)
        return 0;

    if(abs(dr-sr)!=1 || abs(dc-sc)!=1)
        return 0;

    if(isKing(piece))
        return 1;

    if(player=='B' && dr==sr+1)
        return 1;

    if(player=='W' && dr==sr-1)
        return 1;

    return 0;
}


// CHECK WHETHER A PIECE IS CAPTURABLE AFTER A MOVE
int computerPieceIsUnsafe(char player,int r,int c)
{
    char opponent;

    if(player=='B')
        opponent='W';
    else
        opponent='B';

    return canCaptureComputer(opponent,r,c);
}


// CHECK SAFETY OF A PARTICULAR MOVE
int computerMoveIsSafe(char player,int sr,int sc,int dr,int dc)
{
    char movingPiece;
    char capturedPiece=' ';
    int cr,cc;
    int capture;

    movingPiece=board[sr][sc];

    capture=(abs(dr-sr)==2);

    if(capture)
    {
        cr=(sr+dr)/2;
        cc=(sc+dc)/2;

        capturedPiece=board[cr][cc];
        board[cr][cc]=' ';
    }

    board[dr][dc]=movingPiece;
    board[sr][sc]=' ';

    if(player=='B' && dr==SIZE-1 && board[dr][dc]=='B')
        board[dr][dc]='b';

    if(player=='W' && dr==0 && board[dr][dc]=='W')
        board[dr][dc]='w';

    {
        int unsafe=computerPieceIsUnsafe(player,dr,dc);

        board[sr][sc]=movingPiece;
        board[dr][dc]=' ';

        if(capture)
            board[cr][cc]=capturedPiece;

        return !unsafe;
    }
}

// ================================================
//             MINIMAX AI SYSTEM
// ================================================


// GET OPPONENT
char getOpponent(char player)
{
    if(player=='B')
        return 'W';

    return 'B';
}


// EVALUATE BOARD POSITION
int evaluateBoard(char aiPlayer)
{
    int score=0;
    int i,j;
    char p;

    for(i=0; i<SIZE; i++)
    {
        for(j=0; j<SIZE; j++)
        {
            p=board[i][j];

            if(isBlue(p))
            {
                if(isKing(p))
                    score+=(aiPlayer=='B') ? KING_VALUE : -KING_VALUE;

                else
                {
                    score+=(aiPlayer=='B') ? MAN_VALUE : -MAN_VALUE;

                    // BLUE PIECE ADVANCEMENT
                    score+=(aiPlayer=='B') ? i*5 : -i*5;
                }

                // CENTER CONTROL
                if(j>=2 && j<=5)
                    score+=(aiPlayer=='B') ? 5 : -5;
            }

            else if(isWhite(p))
            {
                if(isKing(p))
                    score+=(aiPlayer=='W') ? KING_VALUE : -KING_VALUE;

                else
                {
                    score+=(aiPlayer=='W') ? MAN_VALUE : -MAN_VALUE;

                    // WHITE PIECE ADVANCEMENT
                    score+=(aiPlayer=='W') ? (SIZE-1-i)*5 :
                                             -(SIZE-1-i)*5;
                }

                // CENTER CONTROL
                if(j>=2 && j<=5)
                    score+=(aiPlayer=='W') ? 5 : -5;
            }
        }
    }

    return score;
}


// ================================================
//       LINKED LIST HELPER FUNCTIONS
// ================================================


// INSERT MOVE INTO LINKED LIST
void insertMove(MoveNode **head,AIMove move)
{
    MoveNode *newNode;
    MoveNode *temp;

    newNode=(MoveNode*)malloc(sizeof(MoveNode));

    if(newNode==NULL)
        return;

    newNode->move=move;
    newNode->next=NULL;

    if(*head==NULL)
    {
        *head=newNode;
        return;
    }

    temp=*head;

    while(temp->next!=NULL)
    {
        temp=temp->next;
    }

    temp->next=newNode;
}


// FREE LINKED LIST
void freeMoveList(MoveNode *head)
{
    MoveNode *temp;

    while(head!=NULL)
    {
        temp=head;
        head=head->next;

        free(temp);
    }
}


// ================================================
//           GENERATE ALL LEGAL MOVES
// ================================================

// forcedR and forcedC are used for multiple captures.
// If no forced piece exists, use -1,-1.

int generateAIMoves(char player,AIMove moves[],
                    int forcedR,int forcedC)
{
    int i,j,dr,dc;
    int nr,nc;
    int count=0;
    int captureRequired;

    AIMove newMove;

    MoveNode *head=NULL;
    MoveNode *temp;

    if(forcedR>=0 && forcedC>=0)
        captureRequired=canCaptureComputer(player,forcedR,forcedC);

    else
        captureRequired=anyCaptureComputer(player);

    for(i=0; i<SIZE; i++)
    {
        for(j=0; j<SIZE; j++)
        {
            if(forcedR>=0 && forcedC>=0)
            {
                if(i!=forcedR || j!=forcedC)
                    continue;
            }

            if(player=='B' && !isBlue(board[i][j]))
                continue;

            if(player=='W' && !isWhite(board[i][j]))
                continue;

            if(captureRequired)
            {
                // CAPTURE IN ALL FOUR DIRECTIONS
                for(dr=-1; dr<=1; dr+=2)
                {
                    for(dc=-1; dc<=1; dc+=2)
                    {
                        nr=i+2*dr;
                        nc=j+2*dc;

                        if(nr>=0 && nr<SIZE &&
                           nc>=0 && nc<SIZE &&
                           board[nr][nc]==' ')
                        {
                            if(player=='B' &&
                               isWhite(board[i+dr][j+dc]))
                            {
                                newMove.sr=i;
                                newMove.sc=j;
                                newMove.dr=nr;
                                newMove.dc=nc;

                                insertMove(&head,newMove);
                            }

                            else if(player=='W' &&
                                    isBlue(board[i+dr][j+dc]))
                            {
                                newMove.sr=i;
                                newMove.sc=j;
                                newMove.dr=nr;
                                newMove.dc=nc;

                                insertMove(&head,newMove);
                            }
                        }
                    }
                }
            }

            else
            {
                // KING CAN MOVE IN ALL DIRECTIONS
                if(isKing(board[i][j]))
                {
                    for(dr=-1; dr<=1; dr+=2)
                    {
                        for(dc=-1; dc<=1; dc+=2)
                        {
                            nr=i+dr;
                            nc=j+dc;

                            if(nr>=0 && nr<SIZE &&
                               nc>=0 && nc<SIZE &&
                               board[nr][nc]==' ')
                            {
                                newMove.sr=i;
                                newMove.sc=j;
                                newMove.dr=nr;
                                newMove.dc=nc;

                                insertMove(&head,newMove);
                            }
                        }
                    }
                }

                else
                {
                    // NORMAL BLUE AND WHITE MOVEMENT
                    dr=(player=='B') ? 1 : -1;

                    for(dc=-1; dc<=1; dc+=2)
                    {
                        nr=i+dr;
                        nc=j+dc;

                        if(nr>=0 && nr<SIZE &&
                           nc>=0 && nc<SIZE &&
                           board[nr][nc]==' ')
                        {
                            newMove.sr=i;
                            newMove.sc=j;
                            newMove.dr=nr;
                            newMove.dc=nc;

                            insertMove(&head,newMove);
                        }
                    }
                }
            }
        }
    }

    // COPY LINKED LIST MOVES INTO ORIGINAL ARRAY
    temp=head;

    while(temp!=NULL && count<256)
    {
        moves[count]=temp->move;

        count++;

        temp=temp->next;
    }

    // FREE LINKED LIST MEMORY
    freeMoveList(head);

    return count;
}


// EXECUTE A MOVE ON THE SEARCH BOARD
void applyAIMove(AIMove move)
{
    int sr=move.sr;
    int sc=move.sc;
    int dr=move.dr;
    int dc=move.dc;

    // REMOVE CAPTURED PIECE
    if(abs(dr-sr)==2)
    {
        board[(sr+dr)/2][(sc+dc)/2]=' ';
    }

    // MOVE PIECE
    board[dr][dc]=board[sr][sc];
    board[sr][sc]=' ';

    // KING PROMOTION
    if(dr==SIZE-1 && board[dr][dc]=='B')
        board[dr][dc]='b';

    if(dr==0 && board[dr][dc]=='W')
        board[dr][dc]='w';
}


// ================================================
//             MINIMAX ALGORITHM
// ================================================

int minimax(int depth,int alpha,int beta,
            char currentPlayer,char aiPlayer,
            int forcedR,int forcedC)
{
    AIMove moves[256];

    int total;
    int i;
    int score;
    int bestScore;

    char opponent=getOpponent(currentPlayer);

    // GENERATE LEGAL MOVES
    total=generateAIMoves(currentPlayer,moves,
                          forcedR,forcedC);

    // NO AVAILABLE MOVE = LOSS
    if(total==0)
    {
        if(currentPlayer==aiPlayer)
            return -WIN_VALUE-depth;

        return WIN_VALUE+depth;
    }

    // DEPTH LIMIT
    if(depth<=0 && forcedR<0)
        return evaluateBoard(aiPlayer);

    // MAXIMIZING PLAYER
    if(currentPlayer==aiPlayer)
    {
        bestScore=-WIN_VALUE*2;

        for(i=0; i<total; i++)
        {
            BoardStack savedBoard;

            int nextDepth=depth;
            int nextR=-1;
            int nextC=-1;

            // SAVE BOARD USING STACK
            initializeStack(&savedBoard);
            pushBoard(&savedBoard);

            applyAIMove(moves[i]);

            // CHECK MULTIPLE CAPTURE
            if(abs(moves[i].dr-moves[i].sr)==2 &&
               canCaptureComputer(currentPlayer,
                                  moves[i].dr,moves[i].dc))
            {
                // SAME PLAYER MUST CONTINUE CAPTURING
                nextR=moves[i].dr;
                nextC=moves[i].dc;
            }

            else
            {
                nextDepth=depth-1;
            }

            score=minimax(nextDepth,alpha,beta,
                          nextR>=0 ? currentPlayer : opponent,
                          aiPlayer,nextR,nextC);

            // RESTORE BOARD USING STACK
            popBoard(&savedBoard);

            if(score>bestScore)
                bestScore=score;

            if(bestScore>alpha)
                alpha=bestScore;

            // ALPHA-BETA PRUNING
            if(beta<=alpha)
                break;
        }

        return bestScore;
    }

    // MINIMIZING PLAYER
    else
    {
        bestScore=WIN_VALUE*2;

        for(i=0; i<total; i++)
        {
            BoardStack savedBoard;

            int nextDepth=depth;
            int nextR=-1;
            int nextC=-1;

            // SAVE BOARD USING STACK
            initializeStack(&savedBoard);
            pushBoard(&savedBoard);

            applyAIMove(moves[i]);

            // CHECK MULTIPLE CAPTURE
            if(abs(moves[i].dr-moves[i].sr)==2 &&
               canCaptureComputer(currentPlayer,
                                  moves[i].dr,moves[i].dc))
            {
                nextR=moves[i].dr;
                nextC=moves[i].dc;
            }

            else
            {
                nextDepth=depth-1;
            }

            score=minimax(nextDepth,alpha,beta,
                          nextR>=0 ? currentPlayer : opponent,
                          aiPlayer,nextR,nextC);

            // RESTORE BOARD USING STACK
            popBoard(&savedBoard);

            if(score<bestScore)
                bestScore=score;

            if(bestScore<beta)
                beta=bestScore;

            // ALPHA-BETA PRUNING
            if(beta<=alpha)
                break;
        }

        return bestScore;
    }
}


// ================================================
//          HARD MODE: MINIMAX COMPUTER
// ================================================

int criticalthinkingcomputer(char player)
{
    AIMove moves[256];

    int total;
    int i;
    int score;
    int bestScore=-WIN_VALUE*2;

    int bestIndex=-1;

    char opponent=getOpponent(player);

    total=generateAIMoves(player,moves,-1,-1);

    if(total==0)
        return 0;

    for(i=0; i<total; i++)
    {
        BoardStack savedBoard;

        int nextDepth=AI_DEPTH;
        int nextR=-1;
        int nextC=-1;

        // SAVE BOARD USING STACK
        initializeStack(&savedBoard);
        pushBoard(&savedBoard);

        // TRY EACH POSSIBLE MOVE
        applyAIMove(moves[i]);

        // CHECK WHETHER MULTIPLE CAPTURE IS POSSIBLE
        if(abs(moves[i].dr-moves[i].sr)==2 &&
           canCaptureComputer(player,
                              moves[i].dr,moves[i].dc))
        {
            nextR=moves[i].dr;
            nextC=moves[i].dc;
        }

        else
        {
            nextDepth=AI_DEPTH-1;
        }

        // SEARCH FUTURE MOVES
        score=minimax(nextDepth,
                      -WIN_VALUE*2,
                      WIN_VALUE*2,
                      nextR>=0 ? player : opponent,
                      player,nextR,nextC);

        // RESTORE ORIGINAL BOARD USING STACK
        popBoard(&savedBoard);

        if(score>bestScore)
        {
            bestScore=score;
            bestIndex=i;
        }
    }

    if(bestIndex<0)
        return 0;

    // STORE BEST MOVE
    row1=moves[bestIndex].sr+1;
    col1=moves[bestIndex].sc+1;

    row2=moves[bestIndex].dr+1;
    col2=moves[bestIndex].dc+1;

    return 1;
}


// ================================================
//             EASY MODE: RANDOM MOVE
// ================================================

int easyComputerMove(char player)
{
    AIMove moves[256];

    int total;
    int index;

    total=generateAIMoves(player,moves,-1,-1);

    if(total==0)
        return 0;

    index=rand()%total;

    row1=moves[index].sr+1;
    col1=moves[index].sc+1;

    row2=moves[index].dr+1;
    col2=moves[index].dc+1;

    return 1;
}


// CHOOSE A COMPUTER MOVE
int computerChooseMove(char player,int difficulty)
{
    if(difficulty==2)
        return criticalthinkingcomputer(player);

    return easyComputerMove(player);
}


// COMPUTER MOVE FUNCTION FOR BLUE AND WHITE
void computerMove(char player,int difficulty)
{
    int available;
    int sr,sc,dr,dc;
    int capture;

    available=computerChooseMove(player,difficulty);

    if(!available)
    {
        if(player=='B')
            printf("\nBLUE COMPUTER HAS NO AVAILABLE MOVE!\n");
        else
            printf("\nWHITE COMPUTER HAS NO AVAILABLE MOVE!\n");

        if(player=='B')
            printf("\nWHITE WINS!\n");
        else
            printf("\nBLUE WINS!\n");

        quit++;
        return;
    }

    printf("\n");

    if(player=='B')
        printf("BLUE COMPUTER'S TURN\n");
    else
        printf("WHITE COMPUTER'S TURN\n");

    printf("\nComputer selected source: %d %d\n",row1,col1);
    printf("Computer selected destination: %d %d\n",row2,col2);

    // CONVERT TO ARRAY INDEX
    sr=row1-1;
    sc=col1-1;
    dr=row2-1;
    dc=col2-1;

    capture=(abs(dr-sr)==2);

    // EXECUTE FIRST MOVE
    if(capture)
        board[(sr+dr)/2][(sc+dc)/2]=' ';

    board[dr][dc]=board[sr][sc];
    board[sr][sc]=' ';

    King();

    // MULTIPLE CAPTURE
    while(capture && canCaptureComputer(player,dr,dc))
    {
        AIMove nextMoves[4];

        int total=0;
        int x,y,nr,nc;
        int index;

        // FIND NEXT CAPTURE MOVES
        for(x=-1; x<=1; x+=2)
        {
            for(y=-1; y<=1; y+=2)
            {
                nr=dr+2*x;
                nc=dc+2*y;

                if(nr>=0 && nr<SIZE &&
                   nc>=0 && nc<SIZE &&
                   computerMoveValid(player,dr,dc,nr,nc))
                {
                    nextMoves[total].sr=dr;
                    nextMoves[total].sc=dc;
                    nextMoves[total].dr=nr;
                    nextMoves[total].dc=nc;

                    total++;
                }
            }
        }

        if(total==0)
            break;

        // EASY MODE RANDOM CONTINUATION
        if(difficulty==1)
        {
            index=rand()%total;
        }

        // HARD MODE: MINIMAX CONTINUATION
        else
        {
            int i;
            int score;
            int bestScore=-WIN_VALUE*2;
            int bestIndex=0;

            char opponent=getOpponent(player);

            for(i=0; i<total; i++)
            {
                BoardStack savedBoard;

                int nextR=-1;
                int nextC=-1;
                int nextDepth=AI_DEPTH;

                // SAVE BOARD USING STACK
                initializeStack(&savedBoard);
                pushBoard(&savedBoard);

                applyAIMove(nextMoves[i]);

                if(canCaptureComputer(player,
                                      nextMoves[i].dr,
                                      nextMoves[i].dc))
                {
                    nextR=nextMoves[i].dr;
                    nextC=nextMoves[i].dc;
                }

                else
                {
                    nextDepth=AI_DEPTH-1;
                }

                score=minimax(nextDepth,
                              -WIN_VALUE*2,
                              WIN_VALUE*2,
                              nextR>=0 ? player : opponent,
                              player,nextR,nextC);

                // RESTORE BOARD USING STACK
                popBoard(&savedBoard);

                if(score>bestScore)
                {
                    bestScore=score;
                    bestIndex=i;
                }
            }

            index=bestIndex;
        }

        nr=nextMoves[index].dr;
        nc=nextMoves[index].dc;

        board[(dr+nr)/2][(dc+nc)/2]=' ';

        board[nr][nc]=board[dr][dc];
        board[dr][dc]=' ';

        dr=nr;
        dc=nc;

        King();

        printf("Computer continues capture: %d %d\n",dr+1,dc+1);

        capture=1;
    }

    moveCount++;

    printf("\n========== MOVE %d ==========\n",moveCount);

    displayBoardTitle();
    drawBoard();
    displayLegend();

    m=0;
    k=0;
    z=0;
}

void checkwin()
{
    count1=0;
    count2=0;

    for(int i=0; i<SIZE; i++)
    {
        for(int j=0; j<SIZE; j++)
        {
            if(isWhite(board[i][j]))
                count1++;
            else if(isBlue(board[i][j]))
                count2++;
        }
    }

    if(count1==0)
    {
        if(blueComputer)
            printf("\nBLUE COMPUTER WINS!\n");
        else
            printf("\nBLUE WINS!\n");

        quit++;
    }
    else if(count2==0)
    {
        if(whiteComputer)
            printf("\nWHITE COMPUTER WINS!\n");
        else
            printf("\nWHITE WINS!\n");

        quit++;
    }
}

int hasAvailableMove(char player)
{
    AIMove moves[256];

    return generateAIMoves(player,moves,-1,-1)>0;
}

char selectPiece()
{
    char choice[30];

    while(1)
    {
        scanf("%29s",choice);

        if(strcmp(choice,"blue")==0 ||
           strcmp(choice,"Blue")==0 ||
           strcmp(choice,"BLUE")==0 ||
           strcmp(choice,"b")==0 ||
           strcmp(choice,"B")==0)
        {
            return 'B';
        }
        else if(strcmp(choice,"white")==0 ||
                strcmp(choice,"White")==0 ||
                strcmp(choice,"WHITE")==0 ||
                strcmp(choice,"w")==0 ||
                strcmp(choice,"W")==0)
        {
            return 'W';
        }
        else
        {
            printf("\nInvalid choice! Please select Blue or White: ");
        }
    }
}

int selectDifficulty(int computerNumber)
{
    char choice[30];

    while(1)
    {
        printf("\nSelect Computer %d Difficulty (Easy or Hard): ",
               computerNumber);

        scanf("%29s",choice);

        if(strcmp(choice,"easy")==0 ||
           strcmp(choice,"Easy")==0 ||
           strcmp(choice,"EASY")==0)
        {
            printf("\nComputer %d Difficulty: EASY\n",
                   computerNumber);

            return 1;
        }
        else if(strcmp(choice,"hard")==0 ||
                strcmp(choice,"Hard")==0 ||
                strcmp(choice,"HARD")==0)
        {
            printf("\nComputer %d Difficulty: HARD\n",
                   computerNumber);

            return 2;
        }
        else
        {
            printf("\nInvalid choice! Please select Easy or Hard.\n");
        }
    }
}

int main()
{
    char name1[50]="yes";
    char name2[50];

    char player1Piece;
    char player2Piece;

    int ch;

    console=GetStdHandle(STD_OUTPUT_HANDLE);

    SetConsoleOutputCP(CP_UTF8);

    // RANDOM NUMBER GENERATOR
    srand(time(NULL));

    // FIRST BOARD DISPLAY
    initializeBoard();

    displayTitle();

    displayBoardTitle();

    drawBoard();

    displayLegend();

    // MAIN GAME LOOP
    while(1)
    {
        // RESET COMPUTER SETTINGS
        blueComputer=0;
        whiteComputer=0;

        blueDifficulty=1;
        whiteDifficulty=1;

        // GAME MODE SELECTION
        printf("\n====================================\n");
        printf("             GAME MODE\n");
        printf("====================================\n");

        printf("\n1. PLAYER VS PLAYER");
        printf("\n2. PLAYER VS COMPUTER");
        printf("\n3. COMPUTER VS COMPUTER");

        printf("\n\nChoose Game Mode: ");
        scanf("%d",&gameMode);

        while(gameMode<1 || gameMode>3)
        {
            printf("\nInvalid choice! Choose 1, 2 or 3: ");
            scanf("%d",&gameMode);
        }

        // PLAYER VS PLAYER
        if(gameMode==1)
        {
            printf("\nPLAYER VS PLAYER MODE SELECTED!\n");
            printf("\nSelect Player 1 piece (Blue or White): ");
            player1Piece=selectPiece();

            printf("\nPLAYER 1 SELECTED: %s\n",
                   player1Piece=='B' ? "BLUE" : "WHITE");

            printf("\nSelect Player 2 piece (Blue or White): ");

            while(1)
            {
                player2Piece=selectPiece();

                if(player2Piece==player1Piece)
                {
                    if(player1Piece=='B')
                        printf("\nBlue piece is already taken by player 1.\n");
                    else
                        printf("\nWhite piece is already taken by player 1.\n");

                    printf("\nSelect another piece for Player 2: ");
                }
                else
                    break;
            }

            printf("\nPLAYER 2 SELECTED: %s\n",
                   player2Piece=='B' ? "BLUE" : "WHITE");

            blueComputer=0;
            whiteComputer=0;
        }

        // PLAYER VS COMPUTER
        else if(gameMode==2)
        {
            printf("\nPLAYER VS COMPUTER MODE SELECTED!\n");

            printf("\n====================================\n");
            printf("       COMPUTER DIFFICULTY\n");
            printf("====================================\n");

            blueDifficulty=selectDifficulty(1);
            whiteDifficulty=blueDifficulty;

            printf("\nSelect Player 1 piece (Blue or White): ");
            player1Piece=selectPiece();

            if(player1Piece=='B')
            {
                blueComputer=0;
                whiteComputer=1;

                printf("\nPLAYER 1 SELECTED: BLUE\n");
                printf("COMPUTER AUTOMATICALLY SELECTED: WHITE\n");

                whiteDifficulty=blueDifficulty;
            }
            else
            {
                whiteComputer=0;
                blueComputer=1;

                printf("\nPLAYER 1 SELECTED: WHITE\n");
                printf("COMPUTER AUTOMATICALLY SELECTED: BLUE\n");

                blueDifficulty=whiteDifficulty;
            }
        }

        // COMPUTER VS COMPUTER
        else if(gameMode==3)
        {
            printf("\nCOMPUTER VS COMPUTER MODE SELECTED!\n");

            blueDifficulty=selectDifficulty(1);
            whiteDifficulty=selectDifficulty(2);

            blueComputer=1;
            whiteComputer=1;

            printf("\nSelect Computer 1 piece (Blue or White): ");
            player1Piece=selectPiece();

            if(player1Piece=='B')
            {
                blueDifficulty=blueDifficulty;
                whiteDifficulty=whiteDifficulty;

                printf("\nCOMPUTER 1 SELECTED: BLUE\n");
                printf("COMPUTER 2 AUTOMATICALLY SELECTED: WHITE\n");
            }
            else
            {
                printf("\nCOMPUTER 1 SELECTED: WHITE\n");
                printf("COMPUTER 2 AUTOMATICALLY SELECTED: BLUE\n");

                {
                    int temp=blueDifficulty;

                    blueDifficulty=whiteDifficulty;
                    whiteDifficulty=temp;
                }
            }
        }

        // START MATCH
        quit=0;

        // CLEAR INPUT BUFFER FOR COMPUTER VS COMPUTER
        if(gameMode==3)
        {
            while((ch=getchar())!='\n' && ch!=EOF);
        }

        while(quit==0)
        {
            // BLUE TURN
            if(blueComputer==1)
                computerMove('B',blueDifficulty);
            else
                bluemove();

            if(quit==1)
                break;

            checkwin();

            if(quit==1)
                break;

            if(gameMode==3)
            {
                printf("\nPress ENTER to see the next move...");
                fflush(stdout);
                getchar();
            }

            // WHITE TURN
            if(whiteComputer==1)
                computerMove('W',whiteDifficulty);
            else
                whitemove();

            if(quit==1)
                break;

            checkwin();

            if(quit==1)
                break;

            if(gameMode==3)
            {
                printf("\nPress ENTER to see the next move...");
                fflush(stdout);
                getchar();
            }
        }

        printf("\n====================================\n");
        printf("           MATCH FINISHED\n");
        printf("====================================\n");

        printf("\nDo you want to play again? (yes or no): ");

        getchar();

        fgets(name2,sizeof(name2),stdin);

        name2[strcspn(name2,"\n")]='\0';

        if(strcmp(name1,name2)!=0)
        {
            printf("\nThank you for playing!\n");
            break;
        }

        // RESET GAME
        initializeBoard();

        moveCount=0;

        quit=0;
        k=0;
        m=0;
        z=0;
        count1=0;
        count2=0;

        blueComputer=0;
        whiteComputer=0;

        blueDifficulty=1;
        whiteDifficulty=1;

        displayTitle();
        displayBoardTitle();
        drawBoard();
        displayLegend();
    }

    return 0;
}
