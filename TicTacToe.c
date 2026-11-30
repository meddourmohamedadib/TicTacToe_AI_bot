#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "Library/libllc.h"
#include <windows.h>
#include <time.h>

void loadingAnimation() {
    printf("Loading");
    for (int i = 0; i < 5; i++) {
        printf(".");
        fflush(stdout); // force print immediately
        Sleep(500);
    }
    printf("\n\n");
}

void titleAnimation() {
    char *title = "TIC TAC TOE";
    
    for (int i = 0; title[i] != '\0'; i++) {
        printf("%c", title[i]);
        fflush(stdout);
        Sleep(200);
    }
    printf("\n");
}

bool XwinState(int mat[3][3], int *count) {
    int i, j;
    int maxcount = 0;
    for (i = 0 ; i < 3 ; i++) {
        *count = 0;
        for (j = 0 ; j < 3 ; j++) {
            *count = *count + mat[i][j];
        }
        if (*count == 3) {
            return true;
        }
        if (*count > maxcount) {
            maxcount = *count;
        }
    }
    for (i = 0 ; i < 3 ; i++) {
        *count = 0;
        for (j = 0 ; j < 3 ; j++) {
            *count = *count + mat[j][i];
        }
        if (*count == 3) {
            return true;
        }
        if (*count > maxcount) {
            maxcount = *count;
        }
    }
    *count = (mat [0][2] + mat[1][1] + mat[2][0]);
    if (*count == 3) {
        return true;
    }
    if (*count > maxcount) {
            maxcount = *count;
        }
    *count = (mat [0][0] + mat[1][1] + mat[2][2]);
    if (*count == 3) {
        return true;
    }
    if (*count > maxcount) {
            maxcount = *count;
        }
    *count = maxcount;
    return false;
}

bool OwinState(int mat[3][3], int *count) {
    int i, j;
    int mincount = 0;
    for (i = 0 ; i < 3 ; i++) {
        *count = 0;
        for (j = 0 ; j < 3 ; j++) {
            *count = *count + mat[i][j];
        }
        if (*count == -3) {
            return true;
        }
        if (*count < mincount) {
            mincount = *count;
        }
    }
    for (i = 0 ; i < 3 ; i++) {
        *count = 0;
        for (j = 0 ; j < 3 ; j++) {
            *count = *count + mat[j][i];
        }
        if (*count == -3) {
            return true;
        }
        if (*count < mincount) {
            mincount = *count;
        }
    }
    *count = (mat [0][2] + mat[1][1] + mat[2][0]);
    if (*count == -3) {
        return true;
    }
    if (*count < mincount) {
            mincount = *count;
        }
    *count = (mat [0][0] + mat[1][1] + mat[2][2]);
    if (*count == -3) {
        return true;
    }
    if (*count < mincount) {
            mincount = *count;
        }
    *count = mincount;
    return false;
}

void print_mat(int mat[3][3], int lines, int colmns) {
    int i,j;
    printf("-------------\n");
    for (i = 0 ; i < lines ; i++) {
        printf("|");
        for (j = 0 ; j < colmns ; j++) {
            if (mat[i][j] == 0 ) {
                printf("   |");
            }
            else {
                if (mat[i][j] == 1) {
                    printf(" X |");
                }
                else {
                    printf(" O |");
                }
            }
        }
        printf("\n-------------\n");
    }
}

void CopyMat(int mat[3][3], int matC[3][3]) {
    int i,j;
    for (i = 0;i < 3; i++) {
        for (j = 0; j < 3; j++) {
            matC[i][j] = mat[i][j];
        }
    }
}

void delete_inarr(int **arr, int *size, int pos){
    int *p;
    for (p = (*arr)+pos+1 ; p < (*arr)+(*size) ; p++) {
        *(p-1) = *p;
    }
    *arr = realloc(*arr,sizeof(int)*((*size)-1));
    (*size)--;
}

void PossibleMoves(int mat[3][3], Node **Qhead, Node **Qtail) {
    int i,j,Arrsize = 0;
    // Filling all possible moves in a Queue
    //--> putting possible moves in an Array :
    int *ArrOfPoss = malloc(sizeof(int));
    for (i = 0; i < 3 ; i++) {
        for (j = 0 ; j < 3; j++) {
            if (mat[i][j] == 0) {
                ArrOfPoss = realloc(ArrOfPoss, (Arrsize + 1)*sizeof(int));
                ArrOfPoss[Arrsize] = 3*i + (j + 1);
                Arrsize++;
            }
        }
    }
    //-->starting filling the Q randomly from the array:
    while (Arrsize > 0 ) {
        i = rand() % Arrsize;
        Enqueue(Qhead, Qtail,ArrOfPoss[i]);
        delete_inarr(&ArrOfPoss,&Arrsize,i);
    }
    // Queue Done !
}

void Move(int mat[3][3]   /*state*/) {
    // temporary variables : 
    int DQRes, tmp;
    struct temppos{
        int MCount;
        int Position;
    };
    struct temppos BestPos;
    // Filling all possible moves in a Queue
    // -->Creating the queue :
    Node *Qhead,*Qtail;
    CreateQueue(&Qhead, &Qtail);
    // -->Filling the Q with the possible moves
    PossibleMoves(mat, &Qhead, &Qtail);
    //Done with the Q !
    // Testing O stats with the queue :
    int cpmat[3][3];
    //--> Having the first state
    CopyMat(mat, cpmat);
    Dequeue(&Qhead, &Qtail, &DQRes);
    cpmat[(DQRes-1) / 3][(DQRes-1) % 3] = -1;
    //--> escaping the loop in case a close win & initializing MCount
    if (OwinState(cpmat,&(BestPos.MCount))) {
            mat[(DQRes-1) / 3][(DQRes-1) % 3] = -1;
            return;
        }
    //returning back to the initial state
    cpmat[(DQRes-1) / 3][(DQRes-1) % 3] = 0;
    //-->intitalizing BestPos
    BestPos.Position = DQRes;
    //--> Bringing the MinCount and its position (the closest position to win)
    while (!EmptyQueue(Qhead, Qtail)) {
        Dequeue(&Qhead, &Qtail, &DQRes);
        cpmat[(DQRes-1) / 3][(DQRes-1) % 3] = -1;
        if (OwinState(cpmat,&tmp)) {
            mat[(DQRes-1) / 3][(DQRes-1) % 3] = -1;
            return;
        }
        if (tmp < BestPos.MCount) {
            BestPos.MCount = tmp;
            BestPos.Position = DQRes;
        }
        //returning back to the initial state
        cpmat[(DQRes-1) / 3][(DQRes-1) % 3] = 0;
    }
    /*In case there is no Win state for O
    then Testing X states if it could win with the state of BestPos.Position */
    cpmat[(BestPos.Position-1) / 3][(BestPos.Position-1) % 3] = -1;
    // Filling the possible moves for X in a Queue
    PossibleMoves(cpmat, &Qhead, &Qtail);
    // Verifing whether there will be a winning state for X or no without getting MaxCount (the best position for X to win)
    while (!EmptyQueue(Qhead, Qtail)) {
        Dequeue(&Qhead, &Qtail, &DQRes);
        cpmat[(DQRes-1) / 3][(DQRes-1) % 3] = 1;
        if (XwinState(cpmat, &tmp)) {
            mat[(DQRes-1) / 3][(DQRes-1) % 3] = -1;
            return;
        }
        cpmat[(DQRes-1) / 3][(DQRes-1) % 3] = 0;
    }
    // giving-up to the best pos without a win or a lose
    mat[(BestPos.Position-1) / 3][(BestPos.Position-1) % 3] = -1;
}

int main() {
    //Just fixing the randomize function
    srand(time(NULL));
    // just some temporary vars :
    int i, DrawState = 0, count;
    // the main variables :
    int gametable[3][3] = {0};
    int position;
    //----------------------------------
    //some animation:
    system("cls");
    loadingAnimation();
    Sleep(500);
    titleAnimation();
    Sleep(500);
    printf("\nPress Enter to Start...");
    getchar();
    //enough animations
    //----------------------------------
    print_mat(gametable, 3, 3);
    //the start of the work :
    while ((DrawState < 9)) {
        system("cls");
        // User turn
        do {
            print_mat(gametable, 3, 3);
            scanf("%d", &position);
        } while (position > 9 & position < 1);
        if ( gametable[(position-1) / 3][(position-1) % 3] == 0) {
            gametable[(position-1) / 3][(position-1) % 3] = 1;
            DrawState ++;
            // if X is the winner then...
            if (XwinState(gametable, &count)) {
                system("cls");
                printf("\033[32m");
                print_mat(gametable, 3, 3);
                printf("\nX is the winner !\n");
                printf("\033[0m");
                Sleep(5000);
                return 0; 
            }
            //User turn is done
            // Bot turn
            // just animating the thinking process
            system("cls");
            print_mat(gametable,3,3);
            Sleep(500);
            //taking action
            Move(gametable);
            DrawState ++;
            // if O is the winner then...
            if (OwinState(gametable, &count)) {
                system("cls");
                printf("\033[31m");
                print_mat(gametable, 3, 3);
                printf("\nO is the winner !\n");
                printf("\033[0m");
                Sleep(5000);
                return 0;
            }
            // Bot turn is done
        }
    }
    //in case of a tie
    system("cls");
    print_mat(gametable, 3, 3);
    printf("\nIt was a tie\n");
    //End of work.
    Sleep(5000);
    return 0;
}