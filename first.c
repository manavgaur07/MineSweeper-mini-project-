#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 8
#define MINES 10

char board[SIZE][SIZE];
char visible[SIZE][SIZE];

void initialiseboard(){
for(int i=0; i < SIZE; i++){
    for(int j = 0; j < SIZE; j++){
        board[i][j] =  '0';
        visible[i][j] = '*';
    }
}
}
void PlaceMines(){
    int count = 0;
    while(count < MINES){
    int x = rand() % SIZE;
    int y = rand() % SIZE;
    if(board[x][y] != 'M'){
        board[x][y] = 'M';
        count++;
    }

}

}
void printBoard() {
    printf("\n");
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            printf("%c ", visible[i][j]);
        }
        printf("\n");
    }
}
void hint(){  //this will count how many mines are there near opened for giving hint to player
    for(int i= 0; i < SIZE; i++){
        for(int j = 0; j < SIZE; j++){
            if(board[i][j]== 'M'){
                continue;
            }
            int count = 0;
        for(int x = -1; x <=1; x++){
            for(int y = -1; y<= 1; y++){
                int ni = i + x;
                int nj = j + y;
                if(ni >= 0 && ni < SIZE && nj >= 0 && nj < SIZE){ //boundary check so that the loop remain inside the board 
                 if(board[ni][nj] == 'M'){
                    count++;
                  } 
                }
             }
          }
        board[i][j] = count + '0';
        }
      }
}
void reveal(int x, int y){
    if(x < 0 || y < 0 || x>= SIZE || y>=SIZE)
    return;
    if(visible[x][y] != '*')
    return;
    visible[x][y]= board[x][y];
    if(board[x][y] != '0')
    return;
    for(int i = -1; i<=1; i++){
        for(int j = -1; j <= 1; j++){
            reveal(x + i, y + j);
        }
    }
}
int checkWin() {
    int revealed = 0;

    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            if(visible[i][j] != '*') {
                revealed++;
            }
        }
    }

    if(revealed == (SIZE * SIZE - MINES))
        return 1;

    return 0;
}
void input(){
    while(1){
        int x, y;
        printBoard();

        printf("Enter row and col: ");
        scanf("%d %d", &x, &y);

        if(x < 0 || x >= SIZE || y < 0 || y >= SIZE){
            printf("Invalid Input\n");
            continue;
        }

        if(visible[x][y] != '*'){
            printf("Already revealed\n");
            continue;
        }

        if(board[x][y] == 'M') {
            printf("Game Over!\n");
            break;
        }

        reveal(x, y);

        if(checkWin()){
            printf("You Win!\n");
            break;
        }
    }
}


int main(){
    srand(time(0));

    initialiseboard();
    PlaceMines();
    hint();

    input();

    return 0;
}