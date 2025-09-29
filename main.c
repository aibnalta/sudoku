#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include "sudoku.h"

int show_title_screen();

void run_game() {
    int puzzle[9][9];
    int solution[9][9];
    int fixed[9][9];
    char message[32] = "";
    int row = 0;
    int col = 0;
    int ch;
    int i, j;
    int input;
    int start_y = 2;
    int start_x = 4;
    int cell_w = 4;
    int cell_h = 2;

    generate_puzzle(puzzle, solution);
    for (i = 0; i < 9; i++){
        for (j = 0; j < 9; j++){
            fixed[i][j] = (puzzle[i][j] != 0);
        }
    }
    
    /* Initialize colors */
    init_pair(1, COLOR_WHITE, COLOR_BLUE);  /* editable */
    init_pair(2, COLOR_WHITE, -1);          /* fixed    */
    
    
    while (1) {
        clear();
        mvprintw(24, 2, "[矢印キー : マス選択] [1-9 : 入力] [0/backspace : 消す]");
        mvprintw(23, 2, "[c : 結果][q : 終了]");

        /* draw grid lines */
        for (i = 0; i <= 9; i++) {
            if (i % 3 == 0)
                for (j = 0; j <= 9 * cell_w; j++)
                    mvaddch(start_y + i * cell_h, start_x + j, '-');
        }
        for (j = 0; j <= 9; j++) {
            if (j % 3 == 0)
                for (i = 0; i <= 9 * cell_h; i++)
                    mvaddch(start_y + i, start_x + j * cell_w, '|');
        }

        /* draw numbers */
        for (i = 0; i < 9; i++) {
            for (j = 0; j < 9; j++) {
                int y = start_y + i * cell_h + 1;
                int x = start_x + j * cell_w + cell_w/2;

                /* set color */
                if (fixed[i][j]) attron(COLOR_PAIR(2));
                else         attron(COLOR_PAIR(1));

                if (i == row && j == col) attron(A_REVERSE);

                if (puzzle[i][j] == 0) mvprintw(y, x, " ");
                else mvprintw(y, x, "%d", puzzle[i][j]);

                if (i == row && j == col) attroff(A_REVERSE);
                if (fixed[i][j]) attron(COLOR_PAIR(2));
                else             attroff(COLOR_PAIR(1));
            }
        }

        /* display message */
        mvprintw(0, 2, "%s", message);
        refresh();

        ch = getch();
        if (ch == 'q' || ch == 'Q') break;
        else if (ch == KEY_UP && row > 0) row--;
        else if (ch == KEY_DOWN && row < 8) row++;
        else if (ch == KEY_LEFT && col > 0) col--;
        else if (ch == KEY_RIGHT && col < 8) col++;
        else if (ch >= '1' && ch <= '9') {
            if (!fixed[row][col]) {
                input = ch - '0';
                puzzle[row][col] = input;
                /*if (input == solution[row][col]) {
                    puzzle[row][col] = input;
                    strcpy(message, "Correct!");
                } else {
                    
                    strcpy(message, "Wrong number!");
                }*/
            }
        } else if (ch == 'c' || ch == 'C') {
            if (check_solution(puzzle, solution)) {
                strcpy(message, "正解!!");
            } else {
                strcpy(message, "間違っている");
            }
        } else if (ch == KEY_BACKSPACE || ch == 127 || ch == '0') {
            if (!fixed[row][col]) {
                puzzle[row][col] = 0;
            }
        }
    }
}

int main() {
    FILE *fp;
    char buffer[128];
    size_t len;
    int row;
    
    int choice;
    setlocale(LC_ALL, ""); /*japanese*/
    initscr();
    start_color();
    use_default_colors();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    
    while (1) {
        choice = show_title_screen();
        if (choice == 0) {
            run_game();
        } else if (choice == 1) {
            row = 3;
            clear();
            if((fp = fopen("help.txt","r"))){
                while(fgets(buffer,sizeof(buffer),fp)){
                    len = strlen(buffer);
                    if(len && buffer[len-1] == '\n'){
                        buffer[len-1] = '\0';
                    }
                    mvprintw(row++,5,"%s",buffer);
                    if(row >= LINES - 2){
                        break;
                    }
                }
                fclose(fp);
            }else{
                mvprintw(row++,5,"help.txtを開けませんでした");
            }
            refresh();
            getch();
        } else {
            break;
        }
    }

    endwin();
    return 0;
}