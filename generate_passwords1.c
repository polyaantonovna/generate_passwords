#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <ncurses.h>

int main() {
	initscr();
	noecho();
	keypad(stdscr, TRUE);
	curs_set(0);
	
	const char *words[] = { "                        HI", 
				"U CAN USE THIS PROGRAM TO GENERATE YOUR UNIQUE PASSWORD", 
				"           PLEASE PRESS 'S' TO START"};
	for (int y = 0; y < 3; y++){ 
		mvprintw(LINES / 2 + y, COLS / 2 - 24, "%s", words[y]);
	}
	refresh();
	
	int ch = getch();
	int h = 0;

	do {	
		if (ch == 'S' || ch == 's') {
			clear();
			if (h == 0) attron(A_REVERSE);
			mvprintw(LINES / 2, COLS / 2 - 12, "generate a random passw");
			attroff(A_REVERSE);
			
			if (h == 1) attron(A_REVERSE);
			mvprintw(LINES / 2 + 1, COLS / 2 - 20, "generate a passw with your personal data");
			attroff(A_REVERSE);
			refresh();
		}
		
		ch = getch();
		if (ch == KEY_UP) { h = 0; ch = 's'; };
		if (ch == KEY_DOWN) { h = 1; ch = 's'; };

		if (ch == '\n') {
			if (h == 0) {
				clear();
				mvprintw(LINES / 2 + 1, COLS / 2 - 20, "random");
				refresh();
			}
			if (h == 1) {
				clear();
				char text[100];
				attron(A_BOLD);
				mvprintw(LINES / 2 + 2, COLS / 2 - 66, "(write words separated by spaces)");
				mvprintw(LINES / 2 + 1, COLS / 2 - 66, "please enter information what you want to use in passw: ");
				//mvprintw(LINES / 2 + 2, COLS / 2 - 66, "(write words separated by spaces)");
				attroff(A_BOLD);
				refresh();

				echo();
				curs_set(1);
				getnstr(text, 99);
				noecho();
				curs_set(0);
				//ch = 0;

				//getch();
				if (getch() == '\n') {
					endwin();
					return 0;
				}
			}
			
		}

	} while (ch != 'Q' && ch != 'q');
	
	if (ch == 'Q' || ch == 'q') {
                endwin();
                return 0;
        }
	endwin();
	return 0;
}
