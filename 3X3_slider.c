#include <stdio.h>
#include <ctype.h>
#include<stdlib.h>
#include<time.h>


#define SIZE 3
#define MAX_MOVES 100

//Directions the player can move
int dir_row[]={-1, 0, 1, 0};
int dir_column[]={0, -1, 0, 1};
char dir_keys[]={'W', 'A', 'S', 'D'};

//Structure to store the row and column
typedef struct
{
    int row;
    int column;
}
position;

//Standard board where 0 will be the position of the player
int board [3][3]=
{
    {1, 2, 3},
    {4, 5, 6},
    {7, 8, 0},
};

//Initialize the playing board with values 1-8 (The 0 will be the player)
void intialize_Board(int board[SIZE][SIZE], int row, int column)
{
    int counter=1;

    for (int i=0; i<SIZE; i++)
    {
        for (int j=0; j<SIZE; j++)
        {
            if(i==row-1 && j==column-1)
            {
                board[i][j]=0;
            }
            else
            {
                board[i][j]=counter;
                counter++;
            }

        }
    }
}

//This will print out the current board
void print_board(int board[SIZE][SIZE])
{

    for (int i=0; i<SIZE; i++)
    {
        for (int j=0; j<SIZE; j++)
        {
            if (board[i][j]==0)
            {
                printf(" _");
            }
            else
            {
                printf("%2d", board[i][j]);
            }

        }
        printf("\n");
    }
}

//Move the blank tile based on the input (WASD)
//Returns 1 if it is successful and 0 if it is not
int move_blank(int board[SIZE][SIZE], position *blank, char move)
{

    int move_index=-1;
    int new_row;
    int new_column;

    int dir_row[]={-1, 0, 1, 0};
    int dir_column[]={0, -1, 0, 1};
    char dir_keys[]={'W', 'A', 'S', 'D'};

    //Fine the direction index
    for(int i=0; i<4; i++)
    {
        if (move==dir_keys[i])
        {
            move_index=i;
            break;
        }
    }

    if (move_index == -1) 
    {
        return 0; //Invalid Key
    }

    //This will calculate the new position
    int row_change=dir_row[move_index];
    int column_change=dir_column[move_index];

    new_row=blank->row+row_change;
    new_column=blank->column+column_change;

    
    if(move_index==-1)
    {
        return 0;
    }

    //This will check if the move is in bounds
    if (new_row >=0 && new_row<SIZE && new_column>=0 && new_column<SIZE)
    {
        //swap tiles
        int temp=board[blank->row][blank->column];
        board[blank->row][blank->column]=board[new_row][new_column];
        board[new_row][new_column]=temp;

        //This will update the blank position
        blank->row=new_row;
        blank->column=new_column;

        return 1;
    }

    return 0;
}

//This will shuffle the board into any solvable puzzle by using reversible moves
//Records the shuffle moves so the "AI" will use them for later

void Shuffle(int board[SIZE][SIZE], position *blank, char moves[], int *move_count)
{
    
    int dir_row[]={-1, 0, 1, 0};
    int dir_column[]={0, -1, 0, 1};

    
    srand(time(NULL));

    int shuffle_count=0;

    for(int i=0; i<MAX_MOVES; i++)
    {
        int rand_index=rand() %4;
        int new_row=blank->row+dir_row[rand_index];
        int new_column=blank->column+dir_column[rand_index];

        //If this is within the bounds, than this can make the move
        if (new_row>=0 && new_row<SIZE && new_column>=0 && new_column<SIZE)
        {
            int temp=board[blank->row][blank->column];
            board[blank->row][blank->column]=board[new_row][new_column];
            board[new_row][new_column]=temp;

            blank->row=new_row;
            blank->column=new_column;

            //Keep track of the moves so the AI function can use it
            moves[(*move_count)++] = dir_keys[rand_index];
        }

    }


}

//Checks if the current board is solved
int solved(int board[SIZE][SIZE])
{
    int counter=1;

    for (int i=0; i<SIZE; i++)
    {
        for (int j=0; j<SIZE; j++)
        {
            if (i==SIZE-1 && j==SIZE-1)
            {
                if (board[i][j]!=0)
                {
                    return 0;
                }
            }
            else if (board[i][j] != counter++)
            {
                return 0;
            }
            

        }
    }

    return 1;
}

//This will use the shuffle moves in reverse to solve the puzzle
int AI_Solved(int board[SIZE][SIZE], position *blank, char moves[], int move_counter)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);

    printf("Are you sure you want the AI to solve the puzzle? (Y/N): ");
    char confirm;
    scanf(" %c", &confirm);
    confirm = toupper(confirm);

    if (confirm != 'Y') return 0;

    for (int i = move_counter - 1; i >= 0; i--) 
    {
        char move = moves[i];
        char reverse;

        switch (move) {
            case 'W': reverse = 'S'; break;
            case 'A': reverse = 'D'; break;
            case 'S': reverse = 'W'; break;
            case 'D': reverse = 'A'; break;
            default: continue;
        }

        move_blank(board, blank, reverse);
        print_board(board);
        printf("Press ENTER to continue...");
        while ((ch = getchar()) != '\n' && ch != EOF); // wait for enter
    }

    return solved(board);

}

int main()
{
    int board[SIZE][SIZE];
    position blank = {SIZE - 1, SIZE - 1}; 
    
    char Player_moves[MAX_MOVES];
    int player_count = 0;

    char shuffle_moves[MAX_MOVES];
    int shuffle_count=0;

    //Setup intial board and shuffle
   intialize_Board(board, SIZE, SIZE);
    Shuffle(board, &blank, shuffle_moves, &shuffle_count);

    printf("Welcome to my 3X3 Slider Puzzle!\n\n");
    printf("Controls: W (up), A (left), S (down), and D (right). \n\n");
    printf("R = AI Solve | Q = Quit\n");
    printf("Your goal is to organize the puzzle in the correct order (from 1 to 8). \n\n");
    printf("Good luck! \n\n");

    while(1)
    {
        if (solved(board)) 
        {
            print_board(board);
            printf("Congratulations! You solved the puzzle in %d moves!\n", player_count);
            break;
        }

        print_board(board);
        printf("\n Move #%d \n", player_count);
        printf("Enter Move: ");

        char input;
        scanf(" %c", &input);
        input=toupper(input);

        if(input=='Q')
        {
            printf("Game Exited\n");
            break;
        }

        if(input=='R')
        {
            if(AI_Solved(board, &blank, shuffle_moves, shuffle_count))
            {
                printf("\nPuzzle solved by AI.\n");
            }
            else
            {
                printf("\nAI solve canceled or failed.\n");
            }
            break;
        }

        //This will record the move if valid
        if(move_blank(board, &blank, input))
        {
            if(player_count<MAX_MOVES)
            {
                Player_moves[player_count++]=input;
            }
        }
        else
        {
            printf("Invalid Move. Please try again. \n");
        }
    }

    return 0;
}
