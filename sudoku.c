#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "sudoku.h"

#define SIZE 9

static int find_empty(int board[9][9], int *row, int *col) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j] == 0) {
                *row = i;
                *col = j;
                return 1;
            }
        }
    }
    return 0;
}

int is_valid(int board[9][9], int row, int col, int num) {
    int i, j, box_start_row, box_start_col;
    
    for (i = 0; i < SIZE; i++) {
        if (board[row][i] == num || board[i][col] == num) {
            return 0;
        }
    }
    
    box_start_row = row - row % 3;
    box_start_col = col - col % 3;
    
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (board[box_start_row + i][box_start_col + j] == num) {
                return 0;
            }
        }
    }
    
    return 1;
}

static void shuffle(int *array, int n) {
    int i, j, temp;
    for (i = n - 1; i > 0; i--) {
        j = rand() % (i + 1);
        temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

static void count_solutions(int grid[9][9], int *count) {
    int row, col, num;
    
    if (*count > 1){
        return;
    }
    if (!find_empty(grid, &row, &col)) {
        (*count)++;
        return;
    }
    for (num = 1; num <= 9; num++) {
        if (is_valid(grid, row, col, num)) {
            grid[row][col] = num;
            count_solutions(grid, count);
            grid[row][col] = 0;
            if (*count > 1){
                return;
            }
        }
    }
}

static int fill_grid(int grid[9][9]) {
    int row, col, num, i;
    int nums[9];
    
    for (i = 0; i < 9; i++){
        nums[i] = i + 1;
    }
    
    for (row = 0; row < 9; row++) {
        for (col = 0; col < 9; col++) {
            if (grid[row][col] == 0) {
                shuffle(nums, 9);
                for (i = 0; i < 9; i++) {
                    num = nums[i];
                    if (is_valid(grid, row, col, num)) {
                        grid[row][col] = num;
                        if (fill_grid(grid)){
                            return 1;
                        }
                        grid[row][col] = 0;
                    }
                }
                return 0;
            }
        }
    }
    return 1;
}


void generate_puzzle(int puzzle[9][9], int solution[9][9]) {
    int full[9][9], test[9][9];
    int row, col, removed = 0, attempts = 5;
    int backup;
    int i,j,count;
    
    srand((unsigned) time(NULL));
    for (row = 0; row < SIZE; row++){
        for (col = 0; col < SIZE; col++){
            full[row][col] = 0;
        }
    }
    fill_grid(full);
    
    for (row = 0; row < SIZE; row++){
        for (col = 0; col < SIZE; col++) {
            puzzle[row][col]  = full[row][col];
            solution[row][col] = full[row][col];
        }
    }
    
    while (removed < 40 && attempts > 0) {
        row = rand() % SIZE;
        col = rand() % SIZE;
        if (puzzle[row][col] == 0){
            continue;
        }
        
        backup = puzzle[row][col];
        puzzle[row][col] = 0;
        
        /* copy current puzzle to test board */
        for (i = 0; i < SIZE; i++){
            for (j = 0; j < SIZE; j++){
                test[i][j] = puzzle[i][j];
            }
        }
        
        /* count solutions */
        count = 0;
        count_solutions(test, &count);
        
        if (count == 1) {
            removed++;
        } else {
            puzzle[row][col] = backup;
            attempts--;
        }
    }
}

int check_solution(int puzzle[9][9], int solution[9][9]) {
    int row, col;
    for (row = 0; row < 9; row++) {
        for (col = 0; col < 9; col++) {
            if (puzzle[row][col] != solution[row][col]) {
                return 0;
            }
        }
    }
    return 1;
}
