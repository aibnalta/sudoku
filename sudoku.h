#ifndef SUDOKU_H
#define SUDOKU_H

void generate_puzzle(int puzzle[9][9], int solution[9][9]);
int is_valid(int board[9][9], int row, int col, int num);
int check_solution(int puzzle[9][9], int solution[9][9]);


#endif
