//



#include <stdio.h>
#include <stdlib.h>
#define dimension 8
char game[dimension][dimension];
char turn;

int columnElement(char column) {
    return column-'A';      //converts the column letter into a number for the board array(0-7)
}

int rowElement(int row) {
    return row-1;           //makes the row number into an element in the board game array(0-7)
}


void display() {
    printf("01234567891123456789\n");   //prints numbers for spacing
    printf("  A B C D E F G H   \n");   //prints columns
    int i;
    for(i=0;i<dimension;i++) {
        printf("%d ",i+1);              //prints row number
        int j;
        for(j=0;j<dimension;j++) {
            printf("%c ",game[i][j]);   //loops through and prints each space in the board
        }
        printf("%d\n",i+1);             //prints row number again
    }
    printf("  A B C D E F G H   \n");   //prints column again
}

int checkDirection(int row, int col,int dir_x,int dir_y,int opp) {
    int x = row+dir_x, y = col+dir_y;
    if(x<0||x>=dimension||y<0||y>=dimension||game[x][y]==' ') {
        return 0;           //if the move is not within gameboard or on empty space returns 0 meaning invalid
    }
    if(game[x][y]==turn) {
        return opp;         //checks for opponents piece along the way, if opp==1 at least one
    }                       //opponent piece was found

    if(game[x][y]!=turn) {
        return checkDirection(x,y,dir_x,dir_y,1);   //continues checking in direction of opponent piece
    }
    return 0;
}

int checkMove(int row,int col) {
    if(game[row][col]!=' ') {
        return 0;               //if the entered input is not an empty space it is invalid
    }
    int posDirX[8]={0,1,0,-1,-1,-1,1,1};    //all the possible directions up, down, right, left, and the diagonals
    int posDirY[8]={1,0,-1,0,-1,1,-1,1};
    int i;
    for(i=0;i<8;i++) {  //checks all directions to see of there is a valid move
        if(checkDirection(row,col,posDirX[i],posDirY[i],0)) {
            return 1;   //uses check direction and returns 1 if it is valid
        }
    }
    return 0;
}

void move() {
    int k;      //input for row
    char X;     //input for column
    int tries;  //tracks number of tries
    for(tries=0;tries<3;tries++) {
        if(turn=='o') {                 //based on turn prints whose turn it is
            printf("Black (o)'s turn:\n");
        } else {
            printf("White (o)'s turn:\n");
        }
        scanf("%d %c",&k,&X);
        if ((k>=1 && k<=8)&&(X>='A' && X<='H')) {       //checks to see if row and column input within requirements
            break;
        }
        printf("Make sure row is between 1 and 8, and column is between A and H.\n");   //prints error message
        if(tries==2) {
            exit (0);
        }
    }

    int row=rowElement(k);      //keeps it within the board game array bounds(0-7)
    int col=columnElement(X);

    if(checkMove(row,col)) {        //checks if move is valid and prints validity message accordingly
        printf("Move (%d %c) is valid.",k,X);
    return;
    } else {
        printf("Move (%d %c)is invalid",k,X);
    }

}


int main(int argc, char *argv[]) {
    char line[10000];

    if (argc != 2) {        //if incorrect amount of arguments are inpputted are not correct
        printf("Please enter the correct amount of arguments.\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");       //opens file for reading
    if (file == NULL) {
        printf("File not found\n");                //error in opening file
        return 1;
    }

    if (fgets(line,sizeof(line),file)){
        sscanf(line,"%c",&turn);        //reads first character of file to see who's turn it is
    }

    int i,j;
    for (i = 0; i < dimension; i++) {
        for (j = 0; j < dimension; j++) {
            game[i][j] =' ';                    //empties the game board ensuring to start on a clean slate
        }
    }

    while (fgets(line,sizeof(line),file)) {     //reads the file till it is null
        char column,place;          //column and pawn variable
        int row;                    //variable for row
        sscanf(line,"%d %c %c",&row,&column,&place);    //scans the values for each pawn on the given game board
        game[rowElement(row)][columnElement(column)] = place;       //places the given pawns on to the game board

    }
    fclose(file);   //closes file for safety
    display();      //prints game board correctly
    move();         //gets input from user and checks validity
    return 0;
}
