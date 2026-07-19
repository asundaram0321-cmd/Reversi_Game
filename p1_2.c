/*This program is an implementation of the othello/reversi game that has an ai
 *that plays against the user. THis program reads the input file which allows it to read whose
 *turn it is, and also allowing it to setup the starting configuration of the board. My implementation
 *of the ai is that it scans each available spot then it counts how many opponent pieces are flipped and
 *then places it at the spot where the most opponent pieces ar flipped. This is accomplished by 2 functions
 *I created only for the ai. AiMove scans where there is an available spot for the ai to place a move
 *then evaluateAi tries each valid move and flips the pieces to check how many pieces are flipped, storing
 *the row and column where the most opponent pieces are flipped. If there are an equivalent amount flips
 *the function chooses the first move that flips the most pieces. THe flipper and flipped functions
 *are a vital part of the moves for the ai and user. They are important because flipped tries all possible
 *moves ensuring that they are flippable and then flipper actually flips the pieces.
*/

#include <stdio.h>
#include <stdlib.h>
#define dimension 8
char game[dimension][dimension]; //game board with the live pieces
char turn;  //turn
int aiCol;
int aiRow;


int columnElement(char column);


int rowElement(int row);


void display();

int checkDirection(int row, int col,int dir_x,int dir_y,int opp);


int checkMove(int row,int col);


void display_possible();


void flipper(int row, int col, int dir_x, int dir_y);


void flipped(int row, int col);


void display_move_result(char before[dimension][dimension], int row, int col, char player);


int possible(char user);



int evaluateAi(int row,int col) ;


int confirm(int row, int col, int k, char X);



void aiMove(FILE *outputfile, char ai);


void move(FILE *outputfile);




int main(int argc, char *argv[]) {
    char line[10000];

    if (argc != 3) {        //if incorrect amount of arguments are inpputted are not correct
        printf("Please enter the correct amount of arguments.\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");       //opens file for reading
    if (file == NULL) {
        printf("File not found\n");                //error in opening file
        return 1;
    }

    FILE *outputfile=fopen(argv[2], "w");  //opens output file to store moves
    if (outputfile == NULL) {
        printf("File not found\n");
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
    display();

    char user=turn;  //tracks what if the user is black or white
    char ai;       //tracks if ai black or white
    if (user=='o') {    //checks what the ai is
        ai='x';
    }
    else {
        ai='o';
    }

    while(possible('o')||possible('x')) {            //calls possible function to see if black and white has possible moves
        if(possible(turn)) {                                    //if there is a possible move for the current turn (user or ai)
            if(turn==user) {                               //if its the user's turn
                display_possible();                    //displays the board and the possible moves board
                move(outputfile);                         //calls move function and stores it to outputfile
                turn=ai;                                 //switches the turn to ai
            }else {
                display_possible();             //displays current gameboard and possible moves for ai
                aiMove(outputfile,ai);           //ai moves and stores the move to the outputfile
                printf("\n");

                turn=user;             //switches turn back to user
            }
        }else{
            printf("No valid move for %c.\n",turn);
            fprintf(outputfile, "%c no valid move.\n",turn);
            if(turn==user) {
                turn=ai;
            }else {
                turn=user;
            }
        }
    }


    int o_counter=0;    //counts x and o pieces on the gameboard when game is finished
    int x_counter=0;

    for(i=0;i<dimension;i++) {          //scans through board to look for game pieces
        for(j=0;j<dimension;j++) {
            if(game[i][j]=='o') {
                o_counter++;            //increments o count if one is found
            }else if(game[i][j]=='x') {
                x_counter++;            //increments x count if one is found
            }
        }
    }


    if(o_counter>x_counter) {       //if more o pieces are found then x
        printf("%d:%d Black (o) wins!",o_counter,x_counter);                //prints black wins and stores it to outputfile
        fprintf(outputfile,"%d:%d Black (o) wins!",o_counter,x_counter);
    }else if(x_counter>o_counter) {     //if more x pieces are found then o
        printf(" %d:%d White (x) wins!\n",x_counter,o_counter);             //prints white wins and stores it to outputfile
        fprintf(outputfile," %d:%d White (x) wins!\n",x_counter,o_counter);
    }else {
        printf("%d:%d Game ended in a tie!\n",x_counter,o_counter);                 //if nether are greater than each other then its a tie
        fprintf(outputfile,"%d:%d Game ended in a tie!\n",x_counter,o_counter);
    }
fclose(outputfile);         //closes output file
    return 0;
}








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
    int x = row+dir_x, y = col+dir_y;       //starting spot for x and y
    int found=opp;                          //tracker to see if enemy is found
    char opposition;                    //the other players piece

    if(turn=='x') {             //check to set the opposition piece
        opposition='o';
    }
    else {
        opposition='x';
    }

    while(x>=0 && y>=0 && x<dimension && y<dimension) {     //while x and y are within the dimensions
        if(game[x][y]==' ') {           //stops if it finds an empty spot
            return 0;
        }
        if(game[x][y]==opposition) {        //enmey piece found sets it to 1
            found=1;
        }
        else if(game[x][y]==turn) {     //found our piece meaning we have trapped enemy
            return found;
        }
        else {
            return 0;
        }
        y=y+dir_y;              //moves x and y
        x=x+dir_x;
    }
    return 0;
}




int checkMove(int row,int col) {
    if(game[row][col]!=' '||row<0||col<0||row>=dimension||col>=dimension) {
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



void display_possible() {
    char board[dimension][dimension];   //board that will show possible moves
    int i,j;

    for (i = 0; i < dimension; i++) {       //iterates through board
        for (j = 0; j < dimension; j++) {
            board[i][j] = game[i][j];
            if (checkMove(i, j)) {      //check if there is a valid move
                board[i][j] = '?';             //places ? if there is
            }
        }
    }

    printf("Current Board         Valid Moves for %c\n", turn);     //prints headers for the boards side by side
    printf("01234567891123456789  01234567891123456789\n");
    printf("  A B C D E F G H      A B C D E F G H   \n");
    for(i=0;i<dimension;i++) {      //prints the live game board first
        printf("%d ",i+1);
        for(j=0;j<dimension;j++) {
            printf("%c ",game[i][j]);
        }
        printf("%d  ",i+1);
        printf("%d ", i + 1);
        for (j = 0; j < dimension; j++) {       //prints the gameboard showing possible moves
            printf("%c ", board[i][j]);
        }
        printf("%d\n", i + 1);
    }
    printf("  A B C D E F G H      A B C D E F G H   \n");
}


void flipper(int row, int col, int dir_x, int dir_y) {          //function flips opposing pieces based on move
    int x=row+dir_x;    //sets the starting x and y positions
    int y=col+dir_y;
    char opp;               //sets the opponent piece based on whose turn it is
    if (turn=='o') {
        opp='x';
    }
    else {
        opp='o';
    }


    while(game[x][y]==opp) {       //while it is an opponents piece keeps flipping them till
        game[x][y]=turn;           //user piece is ran into
        x=x+dir_x;
        y=y+dir_y;
    }
}



void flipped(int row, int col) {
    int posDirX[8]={0,1,0,-1,-1,-1,1,1};    //all the possible directions up, down, right, left, and the diagonals
    int posDirY[8]={1,0,-1,0,-1,1,-1,1};
    game[row][col]=turn;                    //sets whoever turn's it is piece
    int i=0;
    while(i<8) {        //iterates through all directions
        if(checkDirection(row,col,posDirX[i],posDirY[i],0)){     //checks if it is possible to flip there
            flipper(row,col,posDirX[i],posDirY[i]);             //flips the pieces
        }
        i++;

    }
}



void display_move_result(char before[dimension][dimension], int row, int col, char player) {
    char board[dimension][dimension];
    int i, j;
    int posDirX[8] = {0, 1, 0, -1, -1, -1, 1, 1};   //again these are the possible directions to move from the piece
    int posDirY[8] = {1, 0, -1, 0, -1, 1, -1, 1};
    char opp;           //sets opponent to x or o depending on players turn
    if(player=='o') {
        opp='x';
    }else {
        opp='o';
    }


    for (i = 0; i < dimension; i++) {
        for (j = 0; j < dimension; j++) {
            board[i][j] = before[i][j];
        }
    }


    board[row][col] = '?';      //prints ? where the current user's move is placed
    i=0;
    for (i = 0; i < 8; i++) {       //scans through each direction
        int x = row + posDirX[i];     //again increments through each x and y direction
        int y = col + posDirY[i];
        int found_opp = 0;          //tracker to see if opponent is found
        while (x >= 0 && x < dimension && y >= 0 && y < dimension && board[x][y] == opp) {  //keeps assigning opposing pieces to ! while within bounds and is opponent piece
            board[x][y] = '!';      //replaces opponent piece with !
            found_opp = 1;          //sets found opp to 1
            x += posDirX[i];        //again increments the directions
            y += posDirY[i];
        }

        if (!(x >= 0 && x < dimension && y >= 0 && y < dimension && board[x][y] == player)) { //if the piece we have is not at the end

            x = row + posDirX[i];      //sets it back
            y = col + posDirY[i];
            while (x >= 0 && x < dimension && y >= 0 && y < dimension && board[x][y] == '!') {  //undo if it is not
                board[x][y] = opp;
                x += posDirX[i];
                y += posDirY[i];
            }
        }
    }


    // Display both boards side by side
    printf("Current Board         After Move\n");               //headers for the board, the live board and the place move board
    printf("01234567891123456789  01234567891123456789\n");
    printf("  A B C D E F G H      A B C D E F G H   \n");
    for (i = 0; i < dimension; i++) {       //loop prints the board before the move
        printf("%d ", i + 1);
        for (j = 0; j < dimension; j++) {
            printf("%c ", before[i][j]);
        }
        printf("%d  ", i + 1);
        printf("%d ", i + 1);
        for (j = 0; j < dimension; j++) {       //prints after move with ? and !
            printf("%c ", board[i][j]);
        }
        printf("%d\n", i + 1);
    }
    printf("  A B C D E F G H      A B C D E F G H   \n");
}



int possible(char user) {
    char temp=turn;         //temporarily saves the turn right now
    turn=user;             // turn is current x or o
    int row,col;
    for(row=0;row<dimension;row++) {
        for(col=0;col<dimension;col++) {    //scans through board
            if(checkMove(row,col)) {
                turn=temp;      //if there is a valid move returns 1 and puts move back
                return 1;
            }
        }
    }
    turn=temp;
    return 0;
}


int evaluateAi(int row,int col) {
    int counted=0;          //counter to keep track
    char temp[dimension][dimension];    //temporary board
    int i;
    int j;
    for(i=0;i<dimension;i++) {

        for(j=0;j<dimension;j++) {
            temp[i][j]=game[i][j];  //copies the gameboard to temp
        }
    }

    char actualTurn=turn;     //to save the actual turn

    if(turn=='o') {     //swaps to ai turn
        turn='x';
    }
    else {
        turn='o';
    }


    flipped(row,col); //I call the main function to see is it flips

    for(i=0;i<dimension;i++) {
        for(j=0;j<dimension;j++) {
            if(temp[i][j]!=game[i][j]) {    //if it flips it counts the amount flipped
                counted++;
            }
        }
    }
    for(i=0;i<dimension;i++) {
        for(j=0;j<dimension;j++) {
            game[i][j]=temp[i][j];  //resets the board back to the actual board
        }
    }
    turn=actualTurn;    //sets the turn back to what it was

    return counted;     //counts how many pieces were flipped

}

void aiMove(FILE *outputfile, char ai) {
    int highestRow=-1;      //stores the ideal row and column to place ai move
    int highestCol=-1;
    int counter=-1;         //this keeps track of the highest flipped so far
    char actualTurn=turn;
    turn=ai;

    int i=0;
    while(i<dimension) {        //iterates through the live game board
        int j=0;
        while(j<dimension) {
            if(checkMove(i,j)) {    //checks if the move is valid
                int score=evaluateAi(i,j);      //sets score to how many pieces were flipped
                if(score>counter) {     //checks if last score counted is greater than highest so far
                    counter=score;     //if it is sets it to highest score
                    highestCol=j;
                    highestRow=i;   //these are the row and column where the most pieces are flipped

                }
            }
            j++;
        }
        i++;
    }
    if(highestRow!=-1&&highestCol!=-1) {    //if there was a move actually found
        char temp[dimension][dimension];
        int i;
        for(i=0;i<dimension;i++) {
            int j;
            for(j=0;j<dimension;j++) {
                temp[i][j]=game[i][j];
            }
        }

        flipped(highestRow,highestCol);   //actually initializes flipped and flips the pieces
        char colPosition='A'+highestCol;    //gets the column letter using ASCII
        printf("AI moved to %d %c\n",highestRow+1,colPosition);   //where the ai moved
        printf("\n");
        fprintf(outputfile, "%d %c %c\n", highestRow + 1, colPosition, turn);
        display_move_result(temp,highestRow,highestCol,turn);

    } else {
        printf("No valid moves for AI.");
        fprintf(outputfile, "%c no valid move.\n", turn);
    }

    turn=actualTurn;
}



int confirm(int row, int col, int k, char X) {
    int tries=0;
    char check;
    while(tries<3) {
        char temp[dimension][dimension];    //temp variable for board
        int i;
        for(i=0;i<dimension;i++) {
            int j;
            for(j=0;j<dimension;j++) {
                temp[i][j]=game[i][j];  //sets the live game to the temp board
            }
        }

        flipped(row,col);   //places the move and flips the pieces
        printf("Game Board\n");
        display_move_result(temp,row,col,turn);     //shows the placed move with ? and !


        printf("Is %d %c your next move(y/n)?\n",k,X);  //asks user if they want this move
        scanf(" %c",&check);

        if(check=='y') {    //if yes returns 1
            return 1;
        } else {   //if no increment tries goes through loop again

            int t;
            for(t=0;t<dimension;t++) {
                int u;
                for(u=0;u<dimension;u++) {
                    game[t][u]=temp[t][u];  //puts the board back to what it originally was
                }
            }
            return 0;
        }
    }
}





void move(FILE *outputfile) {   //store user moves to output file
    int k;      //input for row
    char X;     //input for column
    int tries;  //tracks number of tries

    for(tries=0;tries<3;tries++) {
        if(turn=='o') {                 //based on turn prints whose turn it is
            printf("Black (o)'s turn:\n");
        } else {
            printf("White (x)'s turn:\n");
        }
        scanf("%d %c",&k,&X);



        int row=rowElement(k);      //keeps it within the board game array bounds(0-7)
        int col=columnElement(X);

        if(checkMove(row,col)) {        //checks if move is valid and prints validity message accordingly
            printf("Move (%d %c) is valid.\n",k,X);
            if(confirm(row,col,k,X)) {
                printf("Move was confirmed.\n");        //if user confirms the move
                fprintf(outputfile,"%d %c %c\n",k,X,turn);      //prints turn to the outputfile
                return;
            }
            else {
                printf("Move was not confirmed.\n");        //if move is not confirmed
            }

        } else {
            printf("Move (%d %c)is invalid\n",k,X);
        }

        if(tries==2) {                          //last attempt
            printf("Too many tries.\n");
            fprintf(outputfile,"%c no valid move.\n",turn);
            return;

        }
    }

}
