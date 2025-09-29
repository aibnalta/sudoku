#include <ncurses.h>
#include <string.h>
#define MAX_CHAR 64

int show_title_screen() {
    const char *options[] = {"Start", "Help", "Exit"};
    int selected = 0;
    int ch;
    int i;
    
    while (1) {
        clear();
        mvprintw(3, 10, "==== Sudoku Game ====");
        mvprintw(13,10, "==== 操作 ====");
        mvprintw(14, 10, "↑↓\t: 選択");
        mvprintw(15, 10, "ENTER\t: 決定");

        for (i = 0; i < 3; i++) {
            if (i == selected){
                attron(A_REVERSE);
            }
            mvprintw(6 + i * 2, 12, options[i]);
            if (i == selected){
                attroff(A_REVERSE);
            }
        }

        refresh();
        ch = getch();

        if (ch == KEY_UP && selected > 0) {
            selected--;
        } else if (ch == KEY_DOWN && selected < 2) {
            selected++;
        } else if (ch == '\n') {
            return selected;
        }
    }
}
